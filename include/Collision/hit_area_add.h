#pragma once

#include "types.h"

struct HitAreaList;

class Character;

s32 AddHitArea(HitAreaList *list, Character *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale,
               s32 strength);

extern s32 gLastHitAreaId;
