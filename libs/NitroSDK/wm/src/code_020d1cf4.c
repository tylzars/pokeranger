#include "code_020d1cf4.h"

s32 func_020d0e58(u32 id, u16 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
WMArm9Buf *func_020d0e48(void);
s32 WMi_CheckStateEx(s32 paramNum, ...);

// Enables the wireless hardware (command 3). Needs state 0.
s32 WM_Enable(WirelessMessageCallback callback) {
    WMArm9Buf *work;
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_DISABLED);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_ACTIVATE, (void (*)(void *))callback);
    work = func_020d0e48();
    result = func_020d0e58(WIRELESS_REQUEST_ID_ACTIVATE, 3, work->mWM7, work->mStatusArea, work->mMessageArea);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Disables the wireless hardware (command 4). Needs state 1.
s32 WM_Disable(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_ENABLED);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_DEACTIVATE, (void (*)(void *))callback);
    result = func_020d0e58(WIRELESS_REQUEST_ID_DEACTIVATE, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
