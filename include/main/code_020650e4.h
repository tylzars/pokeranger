#pragma once

#include "types.h"

struct CollisionShape;

s32 IsOverlappingWithHeightSlack(CollisionShape *shape, CollisionShape *other, s32 heightSlack);
s32 IsOverlappingFlat(CollisionShape *shape, CollisionShape *other);
