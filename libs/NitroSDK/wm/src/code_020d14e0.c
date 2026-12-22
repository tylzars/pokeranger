#include "code_020d14e0.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
s32 WMi_CheckInitialized(void);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MI_CpuFill8(void *dstp, u32 b, u32 c);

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
