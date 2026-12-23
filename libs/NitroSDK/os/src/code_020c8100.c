#include "code_020c8100.h"
#include "code_020c5c00.h"
#include "code_020ca19c.h"
#include "code_020c5b4c.h"
#include "code_020c9fb8.h"
#include "code_020c80ec.h"
#include "arm_fifo_messaging.h"
#include "card_enable_and_lock.h"
#include "code_020c833c.h"
#include "code_01fff3e0.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
vu16 OSi_IsResetOccurred;
static u16 OSi_IsInitReset;
s32 OS_GetLockID(void);

// Copies the 6-byte MAC address from the fixed system block into macAddress.
void OS_GetMacAddress(void *macAddress) {
    MI_CpuCopy8(SYSTEM_WORK_PTR->mNvramUserInfo.mMacAddress, macAddress, 6);
}

void OS_InitReset(void) {
    if (OSi_IsInitReset != 0) {
        return;
    }
    OSi_IsInitReset = 1;
    InitFifoLink();
    while (PXI_IsCallbackReady(12, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(12, OSi_CommonCallback);
}

void OSi_CommonCallback(u32 tag, u32 data) {
    if (((data & 0x7f00) << 8 >> 16) == 16) {
        OSi_IsResetOccurred = 1;
        return;
    }
    OS_Terminate();
}

void SendPxiWordUntilResultZero(u32 command) {
    while (PXI_SendWordByFifo(12, command << 8, 0) != 0) {
    }
}

void StopDmaSendPxiThenWaitForReset(u32 resetParameter) {
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
        OS_Terminate();
    }
    CARD_LockRom(OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    SYSTEM_WORK_PTR->mUnk_020 = resetParameter;
    SendPxiWordUntilResultZero(16);
    WaitForResetThenReadCardAndBoot();
}
