#include "code_020cd50c.h"
#include "code_020cd8d0.h"

u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

void SendTouchCommand3(u32 a, u32 b) {
    u32 c;
    s32 d;

    c = OS_DisableInterrupts();
    d = PXI_SendWordByFifo(6, b | 0x03000300, 0) >= 0 ? 1 : 0;
    if (d == 0) {
        OS_RestoreInterrupts(c);
        gTouchPanelState.mErrorFlags |= 8;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(3, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 8;
        gTouchPanelState.mErrorFlags &= ~8;
        OS_RestoreInterrupts(c);
    }
}
