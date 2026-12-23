#pragma once

#include "types.h"

class CollCommon;

struct CollisionList {
    /* 00 */ CollCommon *mHead;
};

void NopCollCommon();
s32 GetDefaultCollisionExtent();
void UpdateCollisions(CollisionList *list);

BOOL PushOutOfCharacters(CollCommon &object, Vec3 *newPosition, Vec3 *pushedPosition);
void CollideWithFollowing(CollCommon *object);
void RefreshCollisionShape(CollCommon &object);

struct CollisionShape;

BOOL IsOverlappingWithHeightSlack(CollisionShape *shape, CollisionShape *other, s32 heightSlack);
BOOL IsOverlappingFlat(CollisionShape *shape, CollisionShape *other);

// Position, velocity and a ring-shaped extent; the full overlap test skips a shape wholly inside the hole.
typedef struct CollisionShape {
    /* 00 */ Vec3 mPos;
    /* 0c */ Vec3 mVelocity;
    /* 18 */ s32 mExtent;
    /* 1c */ s32 mHoleExtent;
    /* 20 */ s32 mScale;
    /* 24 */ s32 mScaledExtent;
    /* 28 */ s32 mScaledHoleExtent;
} CollisionShape;

void InitCollisionShape(CollisionShape *shape);
