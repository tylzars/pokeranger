#include "wireless_state_connection_and_data_requests.h"
#include "wireless_library_init_and_messaging.h"
#include "cache_flush_and_invalidate.h"
#include "interrupt_and_copy_declarations.h"
#include "processor_copy_and_fill_loops.h"

void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 MeasureChannel(WirelessMessageCallback callback, u16 b, u16 c, u16 channel, u16 e) {
    WMArm9Buf *work;
    u16 *request;
    s32 result;

    work = GetSystemWork();
    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(30, (void (*)(void *)) callback);
    request = (u16 *) work->mRequestArea;
    request[0] = 30;
    request[1] = b;
    request[2] = c;
    request[3] = channel;
    request[4] = e;
    result = SendWirelessCommand(30, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 StartMPEx(WirelessMessageCallback callback, void *recvBuffer, s32 recvSize, void *sendBuffer, u16 sendSize,
              u16 csOff, u16 g, u32 h, u32 i, u32 j, u32 k) {
    WMArm9Buf *work;
    s32 result;

    work = GetSystemWork();
    result = WMi_CheckStateEx(2, 7, 8);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->mStatusArea->mUnk_184w, 2);
    DC_InvalidateRange(&work->mStatusArea->mUnk_c2, 2);
    if (work->mStatusArea->mUnk_184w != 0) {
        if (work->mStatusArea->mUnk_c2 != 1) {
            return 3;
        }
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    if (work->mStatusArea->mMpFlag == 1) {
        return 3;
    }
    if (recvSize < GetMPReceiveBufferSize()) {
        return 6;
    }
    if (recvSize & 0x3f) {
        return 6;
    }
    if (sendSize < GetMPSendBufferSize()) {
        return 6;
    }
    if ((sendSize & 0x1f) != 0) {
        return 6;
    }
    WMi_SetCallbackTable(14, (void (*)(void *)) callback);
    result =
        SendWirelessCommand(14, 10, recvBuffer, (u32) recvSize >> 1, sendBuffer, (u16) sendSize, csOff, g, h, i, j, k);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 SetMPDataToPortEx(WirelessMessageCallback callback, void *b, void *data, u16 size, u16 aidBits, u16 port, u16 g) {
    WMArm9Buf *work;
    s32 result;
    s32 v7;
    u16 v6;
    u16 v5;
    WMStatus *status;

    v5 = 1;
    work = GetSystemWork();
    status = work->mStatusArea;
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->mMpSendSize, 2);
    v6 = status->mMpSendSize;
    DC_InvalidateRange(&status->mUnk_184w, 2);
    v7 = status->mUnk_184w == 0;
    if (v7 == 1) {
        DC_InvalidateRange(&status->mUnk_17e, 2);
        v5 = status->mUnk_17e;
        DC_InvalidateRange(&status->mMpReadyBitmap, 2);
    }
    if (data == 0) {
        return 6;
    }
    if (v5 == 0) {
        return 7;
    }
    DC_InvalidateRange(&status->mUnk_50, 2);
    if ((u32) data == status->mUnk_50) {
        return 6;
    }
    if (size + (v7 != 0 ? 4 : 2) > v6) {
        return 6;
    }
    if (size == 0) {
        return 6;
    }
    DC_StoreRange(data, size);
    result = SendWirelessCommand(15, 7, data, size, aidBits, port, g, callback, b);
    if (result == 0) {
        return 2;
    }
    return result;
}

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

s32 StartConnectEx(WirelessMessageCallback callback, void *info, void *ssid, s32 powerSave, u16 authMode) {
    u16 *infoWords = info;
    WirelessConnectRequest *request;
    s32 result = WMi_CheckStateEx(1, WIRELESS_UNIT_PHASE_POWERED_ON);

    if (result != 0) {
        return result;
    }
    if (infoWords == NULL) {
        return 6;
    }
    DC_StoreRange(infoWords, *infoWords << 1);
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_ENTER_HOST, (void (*)(void *)) callback);
    request = GetSystemWork()->mRequestArea;
    request->mRequestId = WIRELESS_REQUEST_ID_ENTER_HOST;
    request->mInfo = infoWords;
    if (ssid != NULL) {
        MI_CpuCopy8(ssid, request->mSsid, 0x18);
    } else {
        MI_CpuFill8(request->mSsid, 0, 0x18);
    }
    request->mPowerSave = powerSave;
    request->mAuthMode = authMode;
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_ENTER_HOST, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 DisconnectWirelessChildren(WirelessMessageCallback callback, u16 aidBitmap) {
    WMArm9Buf *work = GetSystemWork();
    s32 result = WMi_CheckStateEx(2, WIRELESS_UNIT_PHASE_PARENT_STARTED, WIRELESS_UNIT_PHASE_PARENT_WITH_MP);

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->mStatusArea->mConnectedChildren, 2);
    if ((work->mStatusArea->mConnectedChildren & aidBitmap & 0xfffe) == 0) {
        return 7;
    }
    WMi_SetCallbackTable(WIRELESS_REQUEST_ID_LEAVE, (void (*)(void *)) callback);
    result = SendWirelessCommand(WIRELESS_REQUEST_ID_LEAVE, 1, aidBitmap);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 SetIndCallback(WirelessMessageCallback callback) {
    u32 enabled = OS_DisableInterrupts();
    s32 result = WMi_CheckInitialized();

    if (result != 0) {
        OS_RestoreInterrupts(enabled);
        return result;
    }
    GetSystemWork()->mIndicationCallback = (void (*)(void *)) callback;
    OS_RestoreInterrupts(enabled);
    return 0;
}

s32 SetPortCallback(u16 port, WirelessMessageCallback callback, void *arg) {
    u32 enabled = OS_DisableInterrupts();
    s32 result = WMi_CheckInitialized();
    WMArm9Buf *work;

    if (result != 0) {
        OS_RestoreInterrupts(enabled);
        return result;
    }
    work = GetSystemWork();
    work->mPortCallbacks[port] = (WirelessPortCallback) callback;
    work->mPortCallbackArgs[port] = arg;
    OS_RestoreInterrupts(enabled);
    return 0;
}

s32 GetMPSendBufferSize(void) {
    WMArm9Buf *work = GetSystemWork();

    if (WMi_CheckStateEx(2, WIRELESS_UNIT_PHASE_PARENT_STARTED, WIRELESS_UNIT_PHASE_CHILD_CONNECTED) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    if (work->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpSendSize, 4);
    return (work->mStatusArea->mMpSendSize + 0x1f) & ~0x1f;
}

s32 GetMPReceiveBufferSize(void) {
    WMArm9Buf *work = GetSystemWork();
    u32 isParent;
    u32 recvSize;

    if (WMi_CheckStateEx(2, WIRELESS_UNIT_PHASE_PARENT_STARTED, WIRELESS_UNIT_PHASE_CHILD_CONNECTED) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    if (work->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->mStatusArea->mOwnMemberIndex, 2);
    isParent = work->mStatusArea->mOwnMemberIndex == 0;
    DC_InvalidateRange(&work->mStatusArea->mMpRecvSize, 2);
    recvSize = work->mStatusArea->mMpRecvSize;
    if (isParent != 1) {
        return ((recvSize + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&work->mStatusArea->mMaxEntry, 2);
    return (((recvSize + 12) * work->mStatusArea->mMaxEntry + 0x29) & ~0x1f) << 1;
}
