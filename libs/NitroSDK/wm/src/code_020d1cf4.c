#include "code_020d1cf4.h"
#include "code_020d0988.h"

// Enables the wireless hardware (command 3). Needs state 0.
s32 WM_Enable(WirelessMessageCallback callback) {
    WMArm9Buf *work;
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_DISABLED);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_ACTIVATE, (void (*)(void *))callback);
    work = GetSystemWork();
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_ACTIVATE, 3, work->mWM7, work->mStatusArea, work->mMessageArea);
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
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_DEACTIVATE, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
