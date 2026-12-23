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

class Character;


// CollCommon::mFlags bit: takes part in collisions.
#define COLLISION_FLAG_ENABLED 1
// CollCommon::mFlags bit: the shape was refreshed in this pass.
#define COLLISION_FLAG_REFRESHED 2
// CollCommon::mFlags bit: pushes characters and is pushed by them.
#define COLLISION_FLAG_SOLID 0x20
// Height slack used for the two kind pairs tested with it.
#define COLLISION_HEIGHT_SLACK 0x1400

// CollCommon::mKindBits values, also the bits of a character's mTargetMask
#define COLLISION_KIND_PLAYER 1
#define COLLISION_KIND_NPC 2
#define COLLISION_KIND_PARTY_NPC 4
#define COLLISION_KIND_CAPTURE_POKEMON 16
#define COLLISION_KIND_FIELD_POKEMON 32
// Followers and assist Pokemon
#define COLLISION_KIND_FOLLOWER_POKEMON 64
// CollCommon::mHitKind: the kind of hit the shape gives
#define HIT_KIND_NONE 0
#define HIT_KIND_CAPTURE 1
#define HIT_KIND_KNOCKBACK 2
#define HIT_KIND_FORCED_CAPTURE 3
#define HIT_KIND_PLAYER_LAUNCH 4
class CollCommon {
public:
    CollCommon();
    CollCommon(u8 kindBits, Character *owner);
    virtual ~CollCommon();
    virtual void OnCollide(CollCommon *a);
    virtual BOOL CanCollideWithPlayer() {
        return TRUE;
    }
    virtual Vec3 *GetShapePosition() = 0;
    virtual Vec3 *GetShapeVelocity() = 0;
    virtual s32 GetShapeExtent();
    virtual s32 GetShapeScale() {
        return 0x1000;
    }

    /* 04 */ u8 mKindBits;
    /* 05 */ u8 mTargetMask;
    /* 06 */ u8 mHitKind;
    /* 07 */ u8 mFlags;
    /* 08 */ CollisionShape mShape;
    /* 34 */ Character *mOwner;
    /* 38 */ CollCommon *mPrev;
    /* 3c */ CollCommon *mNext;
};
