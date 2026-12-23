#include "cartridge_access_and_detection.h"
#include "cartridge_init_and_removal_handling.h"
#include "interrupt_and_copy_declarations.h"
#include "lock_word_and_bus_ownership.h"
#include "arm_fifo_messaging.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "cpu_copy_fill.h"
#include "cache_flush_and_invalidate.h"

s32 IsAgbCartridgeExisting(void) {
    if (CTRDG_IsExisting() != 0) {
        if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL CTRDGi_IsAgbCartridgeAtInit(void) {
    CTRDGModuleInfo *moduleInfo;

    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    return moduleInfo->mIsAgbCartridge;
}

u32 GetAgbIdWord(void) {
    u32 idWord;

    idWord = 0;
    if (CTRDG_IsExisting() != 0) {
        idWord = ReadAgbIdWord();
    }
    return idWord;
}

u32 ReadAgbIdWord(void) {
    u32 idWord;
    CTRDGModuleInfo *moduleInfo;

    idWord = 0;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        idWord = moduleInfo->mIdWord;
    }
    return idWord;
}

u16 GetAgbMakerCode(void) {
    u16 makerCode;

    makerCode = 0;
    if (CTRDG_IsExisting() != 0) {
        makerCode = ReadAgbMakerCode();
    }
    return makerCode;
}

u16 ReadAgbMakerCode(void) {
    u16 makerCode;
    CTRDGModuleInfo *moduleInfo;

    makerCode = 0;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        makerCode = moduleInfo->mMakerCode;
    }
    return makerCode;
}

void WaitByLoop(s32 a);
s32 OS_UnLockCartridge(u16 a);

s32 CTRDG_IsExisting(void) {
    CTRDGLockByProc lock;
    CTRDGLockByProc savedCycle;
    s32 result;
    u8 *cartridge;
    CTRDGModuleInfo *moduleInfo;

    result = 1;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (moduleInfo->mIdHalfword == 0xffff) {
        return 0;
    }
    if (moduleInfo->mDetectPullOut == 1) {
        return 0;
    }
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    cartridge = (u8 *) 0x08000000;
    if (cartridge[0xb2] == 0x96 && moduleInfo->mIdHalfword != *(u16 *) (cartridge + 0xbe)) {
        goto bad;
    }
    if (cartridge[0xb2] != 0x96 && moduleInfo->mIdHalfword != *(u16 *) 0x0801fffe) {
        goto bad;
    }
    if (moduleInfo->mIdWord != *(u32 *) (cartridge + 0xac) && moduleInfo->mIsAgbCartridge != 0) {
    bad:
        result = 0;
        moduleInfo->mDetectPullOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    return result;
}

void CTRDGi_ChangeLatestAccessCycle(CTRDGLockByProc *savedCycle) {
    savedCycle->mUnk_00 = (reg_MI_EXMEMCNT & 12) >> 2;
    savedCycle->mUnk_04 = (reg_MI_EXMEMCNT & 16) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~12) | 12;
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~16;
}

void CTRDGi_RestoreAccessCycle(CTRDGLockByProc *savedCycle) {
    reg_MI_EXMEMCNT = (savedCycle->mUnk_00 << 2) | (reg_MI_EXMEMCNT & ~12);
    reg_MI_EXMEMCNT = (savedCycle->mUnk_04 << 4) | (reg_MI_EXMEMCNT & ~16);
}

void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    while (1) {
        info->mUnk_04 = OS_DisableInterrupts();
        info->mUnk_00 = OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40;
        if (info->mUnk_00 != 0) {
            return;
        }
        if (TryLockCartridge(lockID) == 0) {
            return;
        }
        OS_RestoreInterrupts(info->mUnk_04);
        WaitByLoop(1);
    }
}

void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    if (info->mUnk_00 == 0) {
        OS_UnLockCartridge(lockID);
    }
    OS_RestoreInterrupts(info->mUnk_04);
}

void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(13, data, 0) != 0) {
        WaitByLoop(1);
    }
}

s32 CopyCartridge16(u32 src, void *dst, u32 size) {
    return CopyCartridge(0, (void *) src, dst, size, 0x11);
}

s32 CopyCartridge(u32 dmaNo, void *src, void *dst, u32 size, u32 mode) {
    u8 *srcByte;
    u8 *dstByte;
    u32 i;

    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    if ((mode & 1) == 0) {
        MI_StopDma(dmaNo);
        DC_FlushRange(dst, size);
    }
    switch (mode) {
        case 0x10:
            MI_DmaCopy16(dmaNo, src, dst, size);
            break;
        case 0x20:
            MI_DmaCopy32(dmaNo, src, dst, size);
            break;
        case 0x11:
            MIi_CpuCopy16(src, dst, size);
            break;
        case 0x21:
            MIi_CpuCopy32(src, dst, size);
            break;
        case 1:
            srcByte = (u8 *) src;
            dstByte = (u8 *) dst;
            for (i = 0; i < size; i++) {
                *dstByte++ = *srcByte++;
            }
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}

s32 ReadCartridge32(u32 address, void *dst) {
    return AccessCartridge(address, 0, dst, 0x41);
}

s32 AccessCartridge(u32 address, u32 value, void *dst, u32 mode) {
    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    switch (mode) {
        case 0x11:
            if (dst != 0) {
                *(u8 *) dst = *(u8 *) address;
            }
            break;
        case 0x21:
            if (dst != 0) {
                *(u16 *) dst = *(u16 *) address;
            }
            break;
        case 0x41:
            if (dst != 0) {
                *(u32 *) dst = *(u32 *) address;
            }
            break;
        case 0x10:
            *(u8 *) address = value;
            break;
        case 0x20:
            *(u16 *) address = value;
            break;
        case 0x40:
            *(u32 *) address = value;
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}
