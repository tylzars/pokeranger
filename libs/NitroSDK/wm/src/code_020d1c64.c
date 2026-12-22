#include "code_020d1c64.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));

s32 func_020d1cac(WirelessMessageCallback a) {
    s32 b = WMi_CheckStateEx(1, 1);

    if (b != 0) {
        return b;
    }
    WMi_SetCallbackTable(5, (void (*)(void *)) a);
    b = SendWirelessCommand(5, 0);
    if (b == 0) {
        return 2;
    }
    return b;
}

s32 func_020d1c64(WirelessMessageCallback a) {
    s32 b = WMi_CheckStateEx(1, 2);

    if (b != 0) {
        return b;
    }
    WMi_SetCallbackTable(6, (void (*)(void *)) a);
    b = SendWirelessCommand(6, 0);
    if (b == 0) {
        return 2;
    }
    return b;
}
