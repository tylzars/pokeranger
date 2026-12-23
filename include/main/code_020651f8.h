#pragma once

#include "types.h"

// Position, velocity and a ring-shaped extent; the full overlap test skips a shape wholly inside the hole.
typedef struct CollisionShape {
    /* 00 */ s32 mPosX;
    /* 04 */ s32 mPosY;
    /* 08 */ s32 mPosZ;
    /* 0c */ s32 mVelocityX;
    /* 10 */ s32 mVelocityY;
    /* 14 */ s32 mVelocityZ;
    /* 18 */ s32 mExtent;
    /* 1c */ s32 mHoleExtent;
    /* 20 */ s32 mScale;
    /* 24 */ s32 mScaledExtent;
    /* 28 */ s32 mScaledHoleExtent;
} CollisionShape;

void InitCollisionShape(CollisionShape *shape);
