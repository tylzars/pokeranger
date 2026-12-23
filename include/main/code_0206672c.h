#pragma once

#include "types.h"

#define LINE_SCROLL_LAYER_COUNT 8
#define LINE_SCROLL_TYPE_NONE 0
#define LINE_SCROLL_TYPE_WAVE 1
#define LINE_SCROLL_TYPE_SPLIT 2
typedef struct LineScrollLayer {
    /* 00 */ s32 mKind;
    /* 04 */ s32 mUnk_04;
    /* 08 */ BOOL mAffine;
    /* 0c */ s32 mOffset;
    /* 10 */ s32 mAmplitude;
    /* 14 */ s32 mSpeed;
    /* 18 */ s32 mShiftOrRemaining;
    /* 1c */ s32 mAmplitudeMaxOrFrameCount;
    /* 20 */ s32 mOffsetLimit;
} LineScrollLayer;

extern LineScrollLayer gLineScrollLayers[];

s32 GetLineScrollLayerType(s32 layer);
void SetLineScrollLayerState(s32 layer, s32 state);
s32 GetLineScrollLayerState(s32 layer);
