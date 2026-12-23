#pragma once

#include "types.h"
#include "Collision/hit_area_class.h"
#include "Effect/emitter_release.h"

class HitAreaPool {
public:
    HitAreaPool();

    /* 0000 */ HitAreaList mActiveList;
    /* 0004 */ HitAreaList mFreeList;
    /* 0008 */ HitArea mAreas[HIT_AREA_COUNT];
};

HitArea *FindHitArea(HitAreaList *list, s32 areaId);
void UnlinkHitArea(HitArea *area, HitAreaList *list);
void LinkHitArea(HitArea *area, HitAreaList *list);
BOOL IsHitEffectKept(HitArea *area);
u32 GetHitEffectBonus(HitArea *area);
void UpdateHitAreas(HitAreaPool *pool);
void SetHitAreaEnabled(HitAreaList *list, s32 areaId, BOOL enabled);
void RequestHitAreaRemoval(HitAreaList *list, HitArea *area);

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaId);

class EffectMgr;
class EffectControl;
struct HitAreaList;

class Character;

s32 AddHitArea(HitAreaList *list, Character *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale,
               s32 strength);

extern s32 gLastHitAreaId;

void CollideHitAreaWithLater(HitArea *area, HitAreaPool *pool);
HitArea *GetNextHitArea(HitArea *area);

void CallOwnerOnHit(HitArea *area, Character *target);

u16 GetHitEffectId(HitArea *area);

u16 GetHitEffectAliveFrames(HitArea *area);

void RequestHitEffectFinish(HitArea *area);

void StopHitEffect(HitArea *area);
