#include "code_020d0824.h"

void func_020c80ec(void);
u32 PM_ForceToPowerOff(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
void WaitByLoop(s32 a);

void CARD_TerminateForPulledOut(void) {
    if (((s32) (*HW_BUTTON_XY_BUF & PAD_DETECT_FOLD_MASK)) >> 15 != 0) {
        PM_ForceToPowerOff();
    }
    CARDi_SendtoPxi(1, 1);
    func_020c80ec();
}

void CARDi_SendtoPxi(u32 data, u32 wait) {
    if (PXI_SendWordByFifo(14, data, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(wait);
    } while (PXI_SendWordByFifo(14, data, 0) != 0);
}
