#include "code_020cd50c.h"

extern TouchPanelSamplingState gTouchPanelState;
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

void func_020cd50c(u32 a, u32 b) {
    u32 c;
    s32 d;

    c = OS_DisableInterrupts();
    d = PXI_SendWordByFifo(6, b | 0x03000300, 0) >= 0 ? 1 : 0;
    if (d == 0) {
        OS_RestoreInterrupts(c);
        gTouchPanelState.mUnk_34 |= 8;
        if (gTouchPanelState.mUnk_00 != 0) {
            gTouchPanelState.mUnk_00(3, 4, 0);
        }
    } else {
        gTouchPanelState.mUnk_36 |= 8;
        gTouchPanelState.mUnk_34 &= ~8;
        OS_RestoreInterrupts(c);
    }
}
