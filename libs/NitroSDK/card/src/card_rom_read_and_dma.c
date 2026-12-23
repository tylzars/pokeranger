#include "card_rom_read_and_dma.h"
#include "card_locks_init_and_backup_identify.h"
#include "card_request_thread_and_cache.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "card_removal_handling.h"
#include "thread_creation_and_scheduling.h"
#include "card_backup_requests_and_access_init.h"

// Waits for the card to be idle, then writes the 8 command bytes of a ROM operation, high byte first.
void CARDi_SetRomOp(u32 cmd1, u32 cmd2) {
    while (reg_MI_MCCNT1 & 0x80000000) {
    }
    reg_MI_MCCNT0_B1 = 0xc0;
    reg_MI_MCCMD0_B0 = cmd1 >> 24;
    reg_MI_MCCMD0_B1 = cmd1 >> 16;
    reg_MI_MCCMD0_B2 = cmd1 >> 8;
    reg_MI_MCCMD0_B3 = cmd1;
    reg_MI_MCCMD1_B0 = cmd2 >> 24;
    reg_MI_MCCMD1_B1 = cmd2 >> 16;
    reg_MI_MCCMD1_B2 = cmd2 >> 8;
    reg_MI_MCCMD1_B3 = cmd2;
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_StopDma(u32 dmaNo);
void *OS_GetDTCMAddress(void);
void IC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);
void MIi_CardDmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);

void SetCardDma(void) {
    CARDiCommon *const common = &gAccessState;
    u32 src;

    MIi_CardDmaCopy32(common->mDma, (void *) 0x04100010, common->mDst, ROM_READ_PAGE_SIZE);
    src = (u32) common->mSrc;
    CARDi_SetRomOp((src >> 8) | 0xb7000000, src << 24);
    reg_MI_MCCNT1 = gCardRomStat.mCtrl;
}

void OnReadCard(void) {
    CARDiCommon *common;
    void (*callback)(void *callback);
    void *callbackArg;
    u32 enabled;

    MI_StopDma(gAccessState.mDma);
    gAccessState.mSrc += ROM_READ_PAGE_SIZE;
    gAccessState.mDst += ROM_READ_PAGE_SIZE;
    gAccessState.mLen -= ROM_READ_PAGE_SIZE;
    if (gAccessState.mLen == 0) {
        CARDiCommon *const access = &gAccessState;

        OS_DisableIrqMask(CARD_IRQ_MASK);
        OS_ResetRequestIrqMask(CARD_IRQ_MASK);
        common = access;
        common->mCmd->mResult = 0;
        callback = common->mCallback;
        callbackArg = common->mCallbackArg;
        enabled = OS_DisableInterrupts();
        common->mFlag = common->mFlag & ~(ACCESS_FLAG_BUSY | ACCESS_FLAG_TASK_PENDING);
        WakeupThread(&common->mBusyQ);
        if (common->mFlag & ACCESS_FLAG_WAKE_WORKER) {
            OS_WakeupThreadDirect(&common->mThread);
        }
        OS_RestoreInterrupts(enabled);
        if (callback != NULL) {
            callback(callbackArg);
        }
    } else {
        SetCardDma();
    }
}

u32 TryReadCardDma(RomStat *romStat) {
    CARDiCommon *common = &gAccessState;
    u32 dst = (u32) common->mDst;
    u32 len = common->mLen;
    u32 useDma = 0;
    u32 isAligned = 0;
    u32 isBufferUsable = 0;
    u32 dtcm;
    u32 hitsTcm;
    u32 scratch;

    if ((dst & 3) == 0 && common->mDma <= ROM_CARD_LAST_DMA_CHANNEL) {
        dtcm = (u32) OS_GetDTCMAddress();
        hitsTcm = 1;
        scratch = useDma;
        if (dst + len > 0x01ff8000) {
            if (dst < 0x2000000) {
                scratch = 1;
            }
        }
        if (scratch == 0) {
            if (dtcm >= dst + len || dtcm + 0x4000 <= dst) {
                hitsTcm = 0;
            }
        }
        if (hitsTcm == 0) {
            isBufferUsable = 1;
        }
    }
    if (isBufferUsable != 0) {
        if ((((u32) common->mSrc | len) & 0x1ff) == 0) {
            isAligned = 1;
        }
    }
    if (isAligned != 0 && len != 0) {
        useDma = 1;
    }
    romStat->mCtrl = (*(u32 *) 0x027ffe60 & ~0x7000000) | 0xa1000000;
    if (useDma != 0) {
        scratch = OS_DisableInterrupts();
        IC_InvalidateRange((void *) dst, len);
        if ((dst & 0x1f) != 0) {
            dst -= dst & 0x1f;
            DC_StoreRange((void *) dst, 0x20);
            DC_StoreRange((void *) (dst + len), 0x20);
            len += 0x20;
        }
        DC_InvalidateRange((void *) dst, len);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(CARD_IRQ_MASK, (void (*)(u32)) OnReadCard);
        OS_ResetRequestIrqMask(CARD_IRQ_MASK);
        OS_EnableIrqMask(CARD_IRQ_MASK);
        OS_RestoreInterrupts(scratch);
        SetCardDma();
    }
    return useDma;
}

void ReadCard(RomStat *romStat) {
    CARDiCommon *common = &gAccessState;
    u32 *buffer;
    u32 *cacheBuf = romStat->mCacheBuf;
    u32 pageMask;
    u32 value;
    u32 pageOrData;
    u32 wordIndex;
    u32 nextSrc;
    u32 nextDst;
    u32 nextLen;

    pageMask = -512;
    while (1) {
        value = (u32) common->mSrc;
        pageOrData = value & pageMask;
        if (pageOrData != value || (((u32) (buffer = (u32 *) common->mDst)) & 3) != 0 ||
            common->mLen < ROM_READ_PAGE_SIZE) {
            buffer = cacheBuf;
            romStat->mCachePage = pageOrData;
        }
        CARDi_SetRomOp((pageOrData >> 8) | 0xb7000000, pageOrData << 24);
        reg_MI_MCCNT1 = romStat->mCtrl;
        wordIndex = 0;
        do {
            value = reg_MI_MCCNT1;
            if (value & 0x800000) {
                pageOrData = reg_MI_MCD1;
                if (wordIndex < 0x200) {
                    buffer[wordIndex] = pageOrData;
                    wordIndex++;
                }
            }
        } while (value & 0x80000000);
        if (buffer == (u32 *) gAccessState.mDst) {
            nextSrc = (u32) common->mSrc + ROM_READ_PAGE_SIZE;
            nextSrc = (u32) nextSrc;
            nextDst = (u32) common->mDst + ROM_READ_PAGE_SIZE;
            nextLen = common->mLen - ROM_READ_PAGE_SIZE;
            gAccessState.mSrc = (u8 *) nextSrc;
            gAccessState.mDst = (u8 *) nextDst;
            gAccessState.mLen = nextLen;
            if (nextLen == 0) {
                return;
            }
        } else if (ReadFromCache(romStat) == 0) {
            return;
        }
    }
}

void ReadRomSyncCore(void *taskCommon) {
    RomStat *romStat = &gCardRomStat;
    CARDiCommon *common;
    void (*callback)(void *taskCommon);
    void *callbackArg;
    u32 enabled;

    if (ReadFromCache(romStat) != 0) {
        ((void (*)(RomStat *)) romStat->mReadFunc)(romStat);
    }
    {
        CARDiCommon *const access = &gAccessState;

        common = access;
        common->mCmd->mResult = 0;
        callback = common->mCallback;
        callbackArg = common->mCallbackArg;
        enabled = OS_DisableInterrupts();
        common->mFlag = common->mFlag & ~(ACCESS_FLAG_BUSY | ACCESS_FLAG_TASK_PENDING);
        WakeupThread(&common->mBusyQ);
        if (common->mFlag & ACCESS_FLAG_WAKE_WORKER) {
            OS_WakeupThreadDirect(&common->mThread);
        }
        OS_RestoreInterrupts(enabled);
        if (callback != NULL) {
            callback(callbackArg);
        }
    }
}

void ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *dma), void *callbackArg, s32 isAsync) {
    CARDiCommon *const common = &gAccessState;
    RomStat *romStat = &gCardRomStat;
    u32 enabled;

    CARD_CheckEnabled();
    enabled = OS_DisableInterrupts();
    while (common->mFlag & ACCESS_FLAG_BUSY) {
        SleepThread(&common->mBusyQ);
    }
    common->mFlag |= ACCESS_FLAG_BUSY;
    common->mCallback = callback;
    common->mCallbackArg = callbackArg;
    OS_RestoreInterrupts(enabled);
    common->mDma = dma;
    common->mSrc = (u8 *) (src + gCardRomBase);
    common->mDst = dst;
    common->mLen = len;
    if (dma <= ROM_CARD_LAST_DMA_CHANNEL) {
        MI_StopDma(dma);
    }
    if (TryReadCardDma(romStat) != 0) {
        if (isAsync == 0) {
            WaitRomCardAsync();
        }
        return;
    }
    if (isAsync != 0) {
        StartCardTask(ReadRomSyncCore);
        return;
    }
    common->mCurTh = gThreadSystem.mCurrent;
    ReadRomSyncCore(common);
}
