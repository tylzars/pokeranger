#include "code_020d2858.h"
#include "code_020d27bc.h"
#include "code_020d281c.h"
#include "code_020c833c.h"
#include "code_020c5c00.h"
#include "code_020ca19c.h"
#include "cpu_copy_fill.h"
#include "code_020d23c4.h"
#include "cartridge_slot_access.h"
#include "code_020c6fb0.h"
#include "code_020c9fb8.h"

void DC_FlushAll(void);
void WaitByLoop(s32 a);

static s32 gCartridgeInfoLoaded;
s32 (*gCartridgePulledOutCallback)(void);
static s32 gCartridgeInitialized;
static CartridgeHeaderBuffer gCartridgeHeaderBuffer __attribute__((aligned(32)));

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
