#pragma once

#include "types.h"

struct MapTerrainOverride;

struct FourWords {
    /* 0x00 */ u32 mWords[4];
};

struct MapTerrainParams {
    /* 0x00 */ u16 mCaptureMapId;
    /* 0x02 */ u16 mFirstStepEffectId;
    /* 0x04 */ u16 mSecondStepEffectId;
    /* 0x06 */ u16 mStepFgmId;
    /* 0x08 */ FourWords mSurfaceEffectIds;
};

struct MapTerrainOverride {
    /* 0x00 */ u32 mTerrainBit;
    /* 0x04 */ MapTerrainParams mParams;
};

struct MapTerrainRecord {
    /* 0x00 */ u32 mTerrainBit;
    /* 0x04 */ s16 mHeight;
    /* 0x06 */ u16 mSpeedScale;
    /* 0x08 */ u16 mAccelScale;
    /* 0x0a */ u16 mDecelScale;
    /* 0x0c */ MapTerrainParams mParams;
};

struct MapFlowKindParams {
    /* 0x00 */ s32 mSpeed;
    /* 0x04 */ u8 mMode;
    /* 0x05 */ u8 mLock;
    /* 0x06 */ u8 mCentering;
    /* 0x07 */ u8 pad_07;
};

struct MapParams {
    /* 0x00 */ const char *mFileName;
    /* 0x04 */ u16 mNameTextIndex;
    /* 0x06 */ u16 mSecondTextIndex;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0c */ u8 mUseMapCgx;
    /* 0x0d */ u8 mExtrasDisabled;
    /* 0x0e */ u8 mUseBmpData;
    /* 0x0f */ u8 pad_0f;
    /* 0x10 */ u8 mPlayerActionsDisabled;
    /* 0x11 */ u8 pad_11[0x2];
    /* 0x13 */ u8 mUseIrisFade;
    /* 0x14 */ u8 mIrisFadeGroup;
    /* 0x15 */ u8 mUseSideFollowPoints;
    /* 0x16 */ u8 mUseRide4;
    /* 0x17 */ u8 mSecondBgKind;
    /* 0x18 */ u16 mSecondBgWidthTiles;
    /* 0x1a */ u16 mSecondBgHeightTiles;
    /* 0x1c */ u8 mStatIndex;
    /* 0x1d */ u8 pad_1d;
    /* 0x1e */ u8 mMapGroup;
    /* 0x1f */ u8 pad_1f;
    /* 0x20 */ struct MapTerrainOverride *mTerrainOverrides;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mSoundGroup;
    /* 0x2c */ s32 mSoundSeqId;
    /* 0x30 */ s32 mBaseFlowDegrees;
    /* 0x34 */ s32 mBaseFlowSpeed;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ MapFlowKindParams mFlowKinds[4];
};
