#pragma once

#include "types.h"
#define HIT_AREA_COUNT 56
#include "main/code_02003260.h"
#include "main/code_020651f8.h"

// HitArea::mFlags
#define HIT_AREA_FLAG_ENABLED 1
#define HIT_AREA_FLAG_REMOVAL_REQUESTED 4
// A placed ring-shaped area that characters, the capture line and other areas test against.
typedef struct HitArea : CollisionShape {
    HitArea();

    /* 2c */ CharacterHandle mOwner;
    /* 34 */ class EffectControl *mEffect;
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
    HitAreaList() : mHead(NULL) {}

    /* 00 */ HitArea *mHead;
} HitAreaList;

HitArea *FindHitArea(HitAreaList *list, s32 areaId);
void UnlinkHitArea(HitArea *area, HitAreaList *list);
void LinkHitArea(HitArea *area, HitAreaList *list);
