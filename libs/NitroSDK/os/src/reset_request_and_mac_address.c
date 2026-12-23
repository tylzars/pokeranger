#include "reset_request_and_mac_address.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "arm_fifo_messaging.h"
#include "processor_fifo_link_init.h"
#include "terminate_by_endless_halt.h"
#include "card_locks_init_and_backup_identify.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "dma_transfer_start_and_card_reboot.h"
#include "processor_copy_and_fill_loops.h"
#include "lock_id_and_cartridge_unlock.h"

vu16 OSi_IsResetOccurred;
static u16 OSi_IsInitReset;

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
