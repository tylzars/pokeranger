#pragma once

#include "types.h"
#include "code_020d0988.h"
#include "code_020d1864.h"

typedef struct ScanParam {
    /* 00 */ void *mScanBuf;
    /* 04 */ u16 mChannel;
    /* 06 */ u16 mMaxChannelTime;
    /* 08 */ u8 mBssid[6];
} ScanParam;

typedef struct WirelessScanRequest {
    /* 00 */ u16 mRequestId;
    /* 02 */ u16 mChannel;
    /* 04 */ void *mScanBuf;
    /* 08 */ u16 mMaxChannelTime;
    /* 0a */ u8 mBssid[6];
} WirelessScanRequest;

#ifdef __cplusplus
extern "C" {
#endif

s32 StartScan(WirelessMessageCallback callback, void *param);
s32 StartParent(WirelessMessageCallback callback);
s32 StartParentEx(WirelessMessageCallback callback, s32 powerSave);

#ifdef __cplusplus
}
#endif
