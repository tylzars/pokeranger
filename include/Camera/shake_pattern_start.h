#pragma once

#include "types.h"

typedef struct ScreenShake {
    /* 00 */ u8 mRandomShakeEnabled;
    /* 01 */ u8 mLoopPattern;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ s32 mRandomShakeTimer;
    /* 08 */ s32 mRandomExtent;
    /* 0c */ s32 mExtentPerFrame;
    /* 10 */ Vec3 mRandomOffset;
    /* 1c */ Vec3 mPrevRandomOffset;
    /* 28 */ s32 mPatternId;
    /* 2c */ u8 mPatternIndex;
    /* 2d */ u8 pad_2d;
    /* 2e */ s16 mPatternOffsetX;
    /* 30 */ s16 mPatternOffsetZ;
} ScreenShake;

void StartShakePattern(ScreenShake *shake, s32 patternId);
