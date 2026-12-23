#pragma once

#include "types.h"
#define HIT_AREA_COUNT 56
#include "Character/character_mgr.h"
#include "Collision/coll_common.h"

// HitArea::mFlags
#define HIT_AREA_FLAG_ENABLED 1
#define HIT_AREA_FLAG_REMOVAL_REQUESTED 4
// HitArea::mTargetMask, the things a hit area is tested against
#define HIT_AREA_TARGET_CAPTURE_LINE 1
#define HIT_AREA_TARGET_OWNER 2
#define HIT_AREA_TARGET_OTHER_POKEMON 4
#define HIT_AREA_TARGET_YAKUMONO 8
#define HIT_AREA_TARGET_PLAYER 0x10
#define HIT_AREA_TARGET_NPC 0x20
#define HIT_AREA_TARGET_HIT_AREA 0x40
// HitArea::mKindBits
#define HIT_AREA_KIND_HOP 0x2
#define HIT_AREA_KIND_FLOAT 0x4
#define HIT_AREA_KIND_PAUSE 0x20
#define HIT_AREA_KIND_CONDITION8 0x80
#define HIT_AREA_KIND_KNOCKBACK 0x200
#define HIT_AREA_KIND_HELD 0x400
#define HIT_AREA_KIND_ORBIT 0x2000
#define HIT_AREA_KIND_PLAYER_PUSH_BACK 0x80000
#define HIT_AREA_KIND_PLAYER_KNOCKBACK 0x100000
#define HIT_AREA_KIND_CONDITION4 0x400000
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
