#pragma once

#include "types.h"
#include "Map/map.h"
#include "Collision/hit_area_find.h"

void UpdateHitAreas(HitAreaPool *pool);
void SetHitAreaEnabled(HitAreaList *list, s32 areaId, BOOL enabled);
void RequestHitAreaRemoval(HitAreaList *list, HitArea *area);
