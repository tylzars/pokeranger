#include "code_020d1c64.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));

s32 WM_PowerOn(WirelessMessageCallback callback) {
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_ENABLED);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RADIO_ON, (void (*)(void *)) callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_RADIO_ON, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 WM_PowerOff(WirelessMessageCallback callback) {
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RADIO_OFF, (void (*)(void *)) callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_RADIO_OFF, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
