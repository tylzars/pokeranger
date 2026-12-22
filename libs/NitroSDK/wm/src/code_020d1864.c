#include "code_020d1864.h"

s32 SendWirelessCommand(u32 id, u16 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
s32 WMi_CheckStateEx(s32 paramNum, ...);

s32 WM_EndScan(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_SCANNING);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_STOP_SEARCH, (void (*)(void *))callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_STOP_SEARCH, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
