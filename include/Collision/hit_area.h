#pragma once

#include "types.h"
#include "Map/map.h"
#include "Collision/hit_area_find.h"
#include "Player/player_states_and_movement.h"
#include "Collision/hit_area_effect_bonus.h"

void UpdateHitAreas(HitAreaPool *pool);
void SetHitAreaEnabled(HitAreaList *list, s32 areaId, BOOL enabled);
void RequestHitAreaRemoval(HitAreaList *list, HitArea *area);

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaId);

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
