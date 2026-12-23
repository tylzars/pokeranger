#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Collision/coll_common.h"

#define HIT_AREA_COUNT 56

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

class HitAreaPool {
public:
    HitAreaPool();

    /* 0000 */ HitAreaList mActiveList;
    /* 0004 */ HitAreaList mFreeList;
    /* 0008 */ HitArea mAreas[HIT_AREA_COUNT];
};

HitArea *FindHitArea(HitAreaList *list, s32 areaSerial);
void UnlinkHitArea(HitArea *area, HitAreaList *list);
void LinkHitArea(HitArea *area, HitAreaList *list);
BOOL IsHitEffectKept(HitArea *area);
u32 GetHitEffectBonus(HitArea *area);
void UpdateHitAreas(HitAreaPool *pool);
void SetHitAreaEnabled(HitAreaList *list, s32 areaSerial, BOOL enabled);
void RequestHitAreaRemoval(HitAreaList *list, HitArea *area);

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaSerial);

class Character;

s32 AddHitArea(HitAreaList *list, Character *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale,
               s32 strength);

extern s32 gLastHitAreaSerial;

void CollideHitAreaWithLater(HitArea *area, HitAreaPool *pool);
HitArea *GetNextHitArea(HitArea *area);

void CallOwnerOnHit(HitArea *area, Character *target);

u16 GetHitEffectId(HitArea *area);

u16 GetHitEffectAliveFrames(HitArea *area);

void RequestHitEffectFinish(HitArea *area);

void StopHitEffect(HitArea *area);
