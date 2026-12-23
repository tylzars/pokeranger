#include "code_020cd50c.h"
#include "code_020cd8d0.h"
#include "callees_020ca000.h"
#include "arm_fifo_messaging.h"

void SendTouchCommand3(u32 a, u32 data) {
    u32 enabled;
    s32 isSent;

    enabled = OS_DisableInterrupts();
    isSent = PXI_SendWordByFifo(6, data | 0x03000300, 0) >= 0 ? 1 : 0;
    if (isSent == 0) {
        OS_RestoreInterrupts(enabled);
        gTouchPanelState.mErrorFlags |= 8;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(3, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 8;
        gTouchPanelState.mErrorFlags &= ~8;
        OS_RestoreInterrupts(enabled);
    }
}
