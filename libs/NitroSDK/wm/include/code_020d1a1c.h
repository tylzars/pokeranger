#pragma once

#include "types.h"
#include "code_020d0d28.h"
#include "code_020d1864.h"

#define GAME_INFO_LENGTH_LIMIT 0x70

#define BEACON_PERIOD_MIN 10

#define BEACON_PERIOD_MAX 0x3e8

#define CHANNEL_NUMBER_LIMIT 0xe

// Parent parameters of WM_SetParentParameter.
typedef struct ParentParameter {
    /* 00 */ struct UserGameInfo *mUserGameInfo;
    /* 04 */ u16 mUserGameInfoLength;
    /* 06 */ u8 mUnk_06[2];
    /* 08 */ u32 mGgid;
    /* 0c */ u16 mTgid;
    /* 0e */ u16 mEntryFlag;
    /* 10 */ u16 mMaxEntry;
    /* 12 */ u16 mMultiBootFlag;
    /* 14 */ u16 mKsFlag;
    /* 16 */ u16 mCsFlag;
    /* 18 */ u16 mBeaconPeriod;
    /* 1a */ u8 mUnk_1a[0x18];
    /* 32 */ u16 mChannel;
    /* 34 */ u16 mParentMaxSize;
    /* 36 */ u16 mChildMaxSize;
} ParentParameter;

#ifdef __cplusplus
extern "C" {
#endif

u32 WmCheckParentParameter(const ParentParameter *param);
s32 WM_SetParentParameter(WirelessMessageCallback callback, ParentParameter *pparaBuf);
s32 WM_End(WirelessMessageCallback callback);
s32 WM_Reset(WirelessMessageCallback callback);
s32 WM_Initialize(void *wmSysBuf, WirelessMessageCallback callback, u16 dmaNo);

#ifdef __cplusplus
}
#endif
