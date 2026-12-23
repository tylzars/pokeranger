#pragma once

#include "types.h"
#include "Collision/coll_common.h"

extern "C" {
BOOL ComputeCornerHitTime(s32 pointX, s32 pointZ, s32 radius, s32 startX, s32 startZ, s32 endX, s32 endZ, s32 *time);
BOOL DoShapesOverlap(CollisionShape *shape, CollisionShape *other);
BOOL TryGetShapeOffset(CollisionShape *first, Vec3 *offset, CollisionShape *second, s32 range);
void ApplyLineScrollsAtHBlank(u32 unused);
void ApplySplitLineScroll(s32 line, s32 layer);
}
