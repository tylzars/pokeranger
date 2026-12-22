#include "code_020d1a1c.h"

s32 SendWirelessCommand(u32 id, u16 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
WMArm9Buf *GetSystemWork(void);
s32 WM_Init(void *wmSysBuf, u16 dmaNo);
s32 WMi_CheckIdle(void);
s32 WMi_CheckStateEx(s32 paramNum, ...);
void DC_StoreRange(const void *startAddr, u32 nBytes);

// Sets up the system buffer with WM_Init, then starts the wireless hardware (command 0).
s32 WM_Initialize(void *wmSysBuf, WirelessMessageCallback callback, u16 dmaNo) {
    WMArm9Buf *work;
    s32 result;

    result = WM_Init(wmSysBuf, dmaNo);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_POWER_UP_STACK, (void (*)(void *))callback);
    work = GetSystemWork();
    result =
        SendWirelessCommand(WIRELESS_REQUEST_ID_POWER_UP_STACK, 3, work->mWM7, work->mStatusArea, work->mMessageArea);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Resets the wireless state back to idle (command 1). Needs state 2 or later.
s32 WM_Reset(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_RESTART, (void (*)(void *))callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_RESTART, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Shuts the wireless hardware down (command 2). Needs state 2.
s32 WM_End(WirelessMessageCallback callback) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_CLOSE_STACK, (void (*)(void *))callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_CLOSE_STACK, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

// Sets the parent parameters (command 7). Needs state 2; game info and beacon data sizes are limited to 0x200 bytes.
s32 WM_SetParentParameter(WirelessMessageCallback callback, ParentParameter *pparaBuf) {
    s32 result;

    result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);
    if (result != 0) {
        return result;
    }
    if (pparaBuf == 0) {
        return 6;
    }
    if (pparaBuf->mUserGameInfoLength != 0) {
        if (pparaBuf->mUserGameInfo == 0) {
            return 6;
        }
    }
    if (pparaBuf->mParentMaxSize + (pparaBuf->mKsFlag != 0 ? 0x2a : 0) > 0x200 ||
        pparaBuf->mChildMaxSize + (pparaBuf->mKsFlag != 0 ? 6 : 0) > 0x200) {
        return 6;
    }
    WmCheckParentParameter(pparaBuf);
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_CONFIGURE_HOST, (void (*)(void *))callback);
    DC_StoreRange(pparaBuf, 0x40);
    if (pparaBuf->mUserGameInfoLength != 0) {
        DC_StoreRange(pparaBuf->mUserGameInfo, pparaBuf->mUserGameInfoLength);
    }
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_CONFIGURE_HOST, 1, pparaBuf);
    if (result == 0) {
        return 2;
    }
    return result;
}

u32 WmCheckParentParameter(const ParentParameter *param) {
    if (param->mUserGameInfoLength > GAME_INFO_LENGTH_LIMIT) {
        return 0;
    }
    if (param->mBeaconPeriod < BEACON_PERIOD_MIN || param->mBeaconPeriod > BEACON_PERIOD_MAX) {
        return 0;
    }
    if (param->mChannel < 1 || param->mChannel > CHANNEL_NUMBER_LIMIT) {
        return 0;
    }
    return 1;
}
