#include "code_020d18ac.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));

s32 StartParentEx(WirelessMessageCallback callback, s32 powerSave) {
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_OPEN_HOST, (void (*)(void *)) callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_OPEN_HOST, 1, powerSave);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 StartParent(WirelessMessageCallback callback) {
    return StartParentEx(callback, TRUE);
}

s32 StartScan(WirelessMessageCallback callback, void *param) {
    ScanParam *scanParam = param;
    WirelessScanRequest *request;
    s32 result = WMi_CheckStateEx(3, WIRELESS_UNIT_PHASE_POWERED_ON, WIRELESS_UNIT_PHASE_SCAN_START_EXTRA,
                                  WIRELESS_UNIT_PHASE_SCANNING);

    if (result != 0) {
        return result;
    }
    if (scanParam == NULL) {
        return 6;
    }
    if (scanParam->mScanBuf == NULL) {
        return 6;
    }
    if (scanParam->mChannel < 1 || scanParam->mChannel > 14) {
        return 6;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_BEGIN_SEARCH, (void (*)(void *)) callback);
    request = GetSystemWork()->mRequestArea;
    request->mRequestId = WIRELESS_REQUEST_ID_BEGIN_SEARCH;
    request->mChannel = scanParam->mChannel;
    request->mScanBuf = scanParam->mScanBuf;
    request->mMaxChannelTime = scanParam->mMaxChannelTime;
    request->mBssid[0] = scanParam->mBssid[0];
    request->mBssid[1] = scanParam->mBssid[1];
    request->mBssid[2] = scanParam->mBssid[2];
    request->mBssid[3] = scanParam->mBssid[3];
    request->mBssid[4] = scanParam->mBssid[4];
    request->mBssid[5] = scanParam->mBssid[5];
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_BEGIN_SEARCH, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}
