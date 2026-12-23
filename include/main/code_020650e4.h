#pragma once

#include "types.h"

struct CollisionShape;

BOOL IsOverlappingWithHeightSlack(CollisionShape *shape, CollisionShape *other, s32 heightSlack);
BOOL IsOverlappingFlat(CollisionShape *shape, CollisionShape *other);
