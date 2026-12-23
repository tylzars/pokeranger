#pragma once

#include "types.h"
#include "Map/map.h"
#include "Collision/hit_area_find.h"

void CollideHitAreaWithLater(HitArea *area, HitAreaPool *pool);
HitArea *GetNextHitArea(HitArea *area);
