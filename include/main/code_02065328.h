#pragma once

#include "types.h"

struct HitAreaList;

class UnkStruct_020346f0;

s32 AddHitArea(HitAreaList *list, void *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale, s32 strength);

extern s32 gLastHitAreaId;
