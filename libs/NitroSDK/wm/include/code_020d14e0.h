#pragma once

#include "types.h"
#include "code_020d0988.h"
#include "code_020d1864.h"

typedef struct WirelessConnectRequest {
    /* 00 */ u16 mRequestId;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u16 *mInfo;
    /* 08 */ u8 mSsid[0x18];
    /* 20 */ u32 mPowerSave;
    /* 24 */ u8 mUnk_24[2];
    /* 26 */ u16 mAuthMode;
} WirelessConnectRequest;

#ifdef __cplusplus
extern "C" {
#endif

s32 GetMPReceiveBufferSize(void);
s32 GetMPSendBufferSize(void);
s32 SetPortCallback(u16 port, WirelessMessageCallback callback, void *arg);
s32 SetIndCallback(WirelessMessageCallback callback);
s32 DisconnectWirelessChildren(WirelessMessageCallback callback, u16 aidBitmap);
s32 StartConnectEx(WirelessMessageCallback callback, void *info, void *infoWords, s32 ssid, u16 powerSave);

#ifdef __cplusplus
}
#endif
