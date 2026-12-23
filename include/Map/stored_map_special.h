#pragma once

#include "types.h"

struct MapSpecialTimedState {
    /* 00 */ s32 mState;
    /* 04 */ s32 mTimer;
};

struct FlowKind {
    /* 00 */ s32 mSpeed;
    /* 04 */ s32 mMode;
    /* 08 */ u8 mLock;
    /* 09 */ u8 mCentering;
    /* 0a */ u8 pad_0a[2];
};

struct StoredMapSpecial {
    /* 00 */ u8 mPaused;
    /* 01 */ u8 mDisabled;
    /* 02 */ u8 mSunlightPaused;
    /* 03 */ u8 pad_03[0x1];
    /* 04 */ s32 mScriptFgmId;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mBaseFlowX;
    /* 10 */ s32 mBaseFlowY;
    /* 14 */ s32 mBaseFlowZ;
    /* 18 */ s32 mBaseFlowSpeed;
    /* 1c */ s32 mBaseFlowMode;
    /* 20 */ FlowKind mFlowKinds[4];
    union {
        struct {
            /* 50 */ s16 mKindValue;
            /* 52 */ u8 mKindSecondValue;
            /* 53 */ u8 pad_53[0x1];
            /* 54 */ MapSpecialTimedState mKindData[4];
        };
        /* 50 */ u8 mScrollingOrKiriZentaiOn;
        struct {
            /* 50 */ u16 mWindState;
            /* 52 */ u16 mWindDirectionIndex;
            /* 54 */ s32 mWindLevel;
            /* 58 */ u16 mWindStateFrames;
        };
        struct {
            /* 50 */ u16 mFireTimers[3];
            /* 56 */ u16 mFireStates[9];
        };
    };
};
