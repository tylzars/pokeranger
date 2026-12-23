#pragma once

#include "types.h"
#define HIT_AREA_COUNT 56
#include "main/code_02003260.h"

// A placed ring-shaped area that characters, the capture line and other areas test against.
typedef struct HitArea {
    /* 00 */ s32 mPosX;
    /* 04 */ s32 mPosY;
    /* 08 */ s32 mPosZ;
    /* 0c */ s32 mVelocityX;
    /* 10 */ s32 mVelocityY;
    /* 14 */ s32 mVelocityZ;
    /* 18 */ s32 mExtent;
    /* 1c */ s32 mHoleExtent;
    /* 20 */ s32 mScale;
    /* 24 */ s32 mScaledExtent;
    /* 28 */ s32 mScaledHoleExtent;
    /* 2c */ CharacterHandle mOwner;
    /* 34 */ void *mEffect;
    /* 38 */ struct HitArea *mPrev;
    /* 3c */ struct HitArea *mNext;
    /* 40 */ void (*mHitCallback)(struct HitArea *, struct HitArea *);
    /* 44 */ u8 mFlags;
    /* 45 */ u8 mTargetMask;
    /* 46 */ u8 mStrength;
    /* 47 */ u8 pad_47;
    /* 48 */ s32 mKindBits;
    /* 4c */ s32 mSerial;
} HitArea;

typedef struct HitAreaList {
    /* 00 */ HitArea *mHead;
} HitAreaList;

HitArea *FindHitArea(HitAreaList *list, s32 areaId);
void UnlinkHitArea(HitArea *area, HitAreaList *list);
void LinkHitArea(HitArea *area, HitAreaList *list);
