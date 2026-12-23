#include "cartridge_init_and_removal_handling.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "arm_fifo_messaging.h"
#include "cpu_copy_fill.h"
#include "cartridge_access_and_detection.h"
#include "cache_flush_and_invalidate.h"
#include "processor_fifo_link_init.h"
#include "terminate_by_endless_halt.h"

void DC_FlushAll(void);
void WaitByLoop(s32 a);

static s32 gCartridgeInfoLoaded;
u16 CTRDGi_Work[2];
static CartridgeHeaderBuffer gCartridgeHeaderBuffer __attribute__((aligned(32)));
static s32 gCartridgeInitialized;

void InitCartridge(void) {
    if (gCartridgeInitialized != 0) {
        return;
    }
    gCartridgeInitialized = 1;
    CTRDGi_InitCommon();
    InitFifoLink();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    InitModuleInfo();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, PulledOutCallback);
    gCartridgePulledOutCallback = 0;
}

void InitModuleInfo(void) {
    CTRDGLockByProc lock;
    CTRDGLockByProc savedCycle;
    u32 irq;
    s32 x;
    u16 ime;
    s32 i;
    CTRDGModuleInfo *moduleInfo;
    CartridgeHeaderBuffer *headerBuffer;

    if (gCartridgeInfoLoaded != 0) {
        return;
    }
    gCartridgeInfoLoaded = 1;
    if ((*(vu16 *) 0x04000300 & 1) == 0) {
        return;
    }
    irq = OS_SetIrqMask(0x40000);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    x = (reg_MI_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x8000;
    DC_InvalidateRange((u8 *) &gCartridgeHeaderBuffer + 0x80, 0x40);
    MI_DmaCopy16(1, (void *) 0x08000080, (u8 *) &gCartridgeHeaderBuffer + 0x80, 0x40);
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    headerBuffer = &gCartridgeHeaderBuffer;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    moduleInfo->mIdHalfword = headerBuffer->mIdHalfword;
    for (i = 0; i < 3; i++) {
        moduleInfo->mExLsiId[i] = headerBuffer->mExLsiId[i];
    }
    moduleInfo->mMakerCode = headerBuffer->mMakerCode;
    moduleInfo->mIdWord = headerBuffer->mIdWord;
    MIi_CpuCopy32((void *) 0xffff0020, gCartridgeHeaderBuffer.mUnk_04, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32) &gCartridgeHeaderBuffer - 0x02000000) >> 5 << 6) | 1);
    while (CTRDGi_Work[0] != 1) {
        WaitByLoop(1);
    }
    reg_OS_IME;
    reg_OS_IME = ime;
    OS_SetIrqMask(irq);
}

void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data) {
    if ((data & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    OS_Terminate();
}

void PulledOutCallback(u32 tag, u32 data) {
    s32 shouldTerminate;

    if ((data & 0x3f) == 17) {
        shouldTerminate = 0;
        if (gCartridgePulledOutCallback != 0) {
            shouldTerminate = gCartridgePulledOutCallback();
        }
        if (shouldTerminate != 0) {
            CTRDG_TerminateForPulledOut();
        }
    } else {
        OS_Terminate();
    }
}

s32 OS_GetLockID(void);
void CpuSet(void *a, void *b, u32 c);

s32 (*gCartridgePulledOutCallback)(void);

void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}

void CTRDGi_InitCommon(void) {
    u32 z;

    z = 0;
    CpuSet(&z, CTRDGi_Work, 0x05000001);
    CTRDGi_Work[1] = OS_GetLockID();
}
