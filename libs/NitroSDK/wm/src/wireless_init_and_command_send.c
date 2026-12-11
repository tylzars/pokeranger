#include "wireless_init_and_command_send.h"

extern u16 wmInitialized;
void WmClearFifoRecvFlag(void);
s32 WMi_CheckInitialized(void);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
extern WMArm9Buf *wm9buf;
s32 WMi_CheckStateEx(s32 paramNum, ...);

s32 WM_Finish(void) {
    s32 r;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    r = WMi_CheckStateEx(1, 0);
    if (r != 0) {
        return r;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(10, (void (*)(u32 a, u32 b))NULL);
    wm9buf = NULL;
    wmInitialized = 0;
    return 0;
}

void WMi_SetCallbackTable(u32 id, void (*callback)(void *)) {
    wm9buf->mCommandCallbacks[id] = callback;
}
