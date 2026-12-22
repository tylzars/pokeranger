#include "code_020d0824.h"
#include "code_020c80ec.h"
#include "code_020ce480.h"
#include "arm_fifo_messaging.h"

void WaitByLoop(s32 a);

void CARD_TerminateForPulledOut(void) {
    if (((s32) (*HW_BUTTON_XY_BUF & PAD_DETECT_FOLD_MASK)) >> 15 != 0) {
        PM_ForceToPowerOff();
    }
    CARDi_SendtoPxi(1, 1);
    OS_Terminate();
}

void CARDi_SendtoPxi(u32 data, u32 wait) {
    if (PXI_SendWordByFifo(14, data, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(wait);
    } while (PXI_SendWordByFifo(14, data, 0) != 0);
}
