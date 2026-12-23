#pragma once

#include "types.h"

typedef struct LineScrollLayer {
    /* 00 */ s32 mKind;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mAffine;
    /* 0c */ s32 mOffset;
    /* 10 */ s32 mAmplitude;
    /* 14 */ s32 mSpeed;
    /* 18 */ s32 mShiftOrRemaining;
    /* 1c */ s32 mAmplitudeMaxOrFrameCount;
    /* 20 */ s32 mOffsetLimit;
} LineScrollLayer;

extern LineScrollLayer gLineScrollLayers[];

s32 func_0206672c(s32 p);
void func_02066744(s32 p, s32 q);
s32 func_0206675c(s32 p);
