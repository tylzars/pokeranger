#pragma once

#include "types.h"
#include "Collision/coll_common.h"

class Character;

Character *DestructCharacter(Character *a);


// CollCommon::mFlags bit: takes part in collisions.
#define COLLISION_FLAG_ENABLED 1
// CollCommon::mFlags bit: the shape was refreshed in this pass.
#define COLLISION_FLAG_REFRESHED 2
// CollCommon::mFlags bit: pushes characters and is pushed by them.
#define COLLISION_FLAG_SOLID 0x20
// Height slack used for the two kind pairs tested with it.
#define COLLISION_HEIGHT_SLACK 0x1400
class Character;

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
