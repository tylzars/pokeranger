#include "code_020c8100.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void func_020c9fb8(void);
extern u16 OSi_IsInitReset;
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
extern vu16 OSi_IsResetOccurred;
void func_020c80ec(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
void CARD_LockRom(u16 lockId);
void MI_StopDma(u32 dmaNo);
s32 OS_GetLockID(void);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
void WaitForResetThenReadCardAndBoot(void);

// Copies the 6-byte MAC address from the fixed system block into macAddress.
void OS_GetMacAddress(void *macAddress) {
    MI_CpuCopy8(SYSTEM_WORK_PTR->mNvramUserInfo.mMacAddress, macAddress, 6);
}

void OS_InitReset(void) {
    if (OSi_IsInitReset != 0) {
        return;
    }
    OSi_IsInitReset = 1;
    func_020c9fb8();
    while (PXI_IsCallbackReady(12, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(12, OSi_CommonCallback);
}

void OSi_CommonCallback(u32 tag, u32 data) {
    if (((data & 0x7f00) << 8 >> 16) == 16) {
        OSi_IsResetOccurred = 1;
        return;
    }
    func_020c80ec();
}

void SendPxiWordUntilResultZero(u32 a) {
    while (PXI_SendWordByFifo(12, a << 8, 0) != 0) {
    }
}

void StopDmaSendPxiThenWaitForReset(u32 a) {
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
        func_020c80ec();
    }
    CARD_LockRom(OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    SYSTEM_WORK_PTR->mUnk_020 = a;
    SendPxiWordUntilResultZero(16);
    WaitForResetThenReadCardAndBoot();
}
