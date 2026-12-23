#include "Collision/coll_common.h"
#include "Collision/shape_init.h"
#include "Collision/flat_overlap_test.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Math/normalize_length_and_rotate.h"
#include "Collision/coll_common_dtor.h"
#include "Map/map.h"
#include "Character/character_destructors.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Math/vector_arithmetic.h"
#include "Math/vector_length_xz.h"
#include "types.h"
#include "Math/arc_cosine.h"
#include "Math/vector_normalize_planes.h"
#include "Player/player_hits_holds_map_change.h"

#pragma thumb off

void InitCollisionShape(CollisionShape *shape) {
    shape->mExtent = 0x1000;
    shape->mHoleExtent = 0;
    shape->mScale = 0x1000;
    shape->mScaledExtent = 0x1000;
    shape->mScaledHoleExtent = 0;
    shape->mPos.z = 0;
    shape->mPos.y = shape->mPos.z;
    shape->mPos.x = shape->mPos.y;
    shape->mVelocity.x = shape->mPos.x;
    shape->mVelocity.y = shape->mPos.y;
    shape->mVelocity.z = shape->mPos.z;
}

BOOL IsOverlappingFlat(CollisionShape *shape, CollisionShape *other) {
    Vec3 delta;
    s32 extentSum = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &delta, other, extentSum) == FALSE) {
        return FALSE;
    }
    delta.y = 0;
    return GetVecLengthSquared(&delta) < MUL_FIXED12_ROUNDED(extentSum, extentSum);
}

BOOL IsOverlappingWithHeightSlack(CollisionShape *shape, CollisionShape *other, s32 heightSlack) {
    Vec3 delta;
    s32 extentSum = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &delta, other, extentSum) == FALSE) {
        return FALSE;
    }
    if (delta.y < 0) {
        if (delta.y < -heightSlack) {
            delta.y = delta.y + heightSlack;
        } else {
            delta.y = 0;
        }
    } else {
        if (delta.y > heightSlack) {
            delta.y = delta.y - heightSlack;
        } else {
            delta.y = 0;
        }
    }
    return GetVecLengthSquared(&delta) < MUL_FIXED12_ROUNDED(extentSum, extentSum);
}

CollCommon::CollCommon(u8 kindBits, Character *owner) {
    mKindBits = kindBits;
    mTargetMask = 0xff;
    mHitKind = HIT_KIND_NONE;
    mFlags = (COLLISION_FLAG_ENABLED | COLLISION_FLAG_SOLID);
    InitCollisionShape(&mShape);
    mOwner = owner;
    CollCommon *head = gCollisionListPointer->mHead;
    if (head) {
        head->mPrev = this;
        mNext = head;
    } else {
        mNext = NULL;
    }
    gCollisionListPointer->mHead = this;
}

CollCommon::~CollCommon() {
    if (gCollisionListPointer->mHead == this) {
        gCollisionListPointer->mHead = mNext;
    } else {
        if (mPrev != NULL) {
            mPrev->mNext = mNext;
        }
        if (mNext != NULL) {
            mNext->mPrev = mPrev;
        }
    }
}

GlobalCollisionList *gCollisionListPointer;

void RefreshCollisionShape(CollCommon &object) {
    BOOL changed;
    s32 value;
    Vec3 *vector;
    if ((object.mFlags & COLLISION_FLAG_REFRESHED) != 0) {
        return;
    }
    vector = object.GetShapePosition();
    object.mShape.mPos.x = vector->x;
    object.mShape.mPos.y = vector->y;
    object.mShape.mPos.z = vector->z;
    vector = object.GetShapeVelocity();
    object.mShape.mVelocity.x = vector->x;
    object.mShape.mVelocity.y = vector->y;
    object.mShape.mVelocity.z = vector->z;
    changed = FALSE;
    value = object.GetShapeExtent();
    if (value != object.mShape.mExtent) {
        object.mShape.mExtent = value;
        changed = TRUE;
    }
    value = object.GetShapeScale();
    if (value != object.mShape.mScale) {
        changed = TRUE;
        object.mShape.mScale = value;
    }
    if (changed != 0) {
        object.mShape.mScaledExtent = MUL_FIXED12_ROUNDED(object.mShape.mScale, object.mShape.mExtent);
        object.mShape.mScaledHoleExtent = MUL_FIXED12_ROUNDED(object.mShape.mScale, object.mShape.mHoleExtent);
    }
    object.mFlags |= COLLISION_FLAG_REFRESHED;
}

// Tests an object against each one after it in the list and tells whichever side reacts.
void CollideWithFollowing(CollCommon *object) {
    CollCommon *other;
    CollisionShape *shape;
    if ((object->mFlags & COLLISION_FLAG_ENABLED) == 0) {
        return;
    }
    shape = &object->mShape;
    for (other = object->mNext; other != NULL; other = other->mNext) {
        if ((other->mFlags & COLLISION_FLAG_ENABLED) == 0) {
            continue;
        }
        s32 typeBits = object->mKindBits | other->mKindBits;
        // Two pairs of object kinds allow some slack in height.
        if (typeBits == 0x21) {
            if (IsOverlappingWithHeightSlack(shape, &other->mShape, COLLISION_HEIGHT_SLACK) == FALSE) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->OnCollide(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->OnCollide(object);
            }
        } else if (typeBits == 0x24) {
            if (IsOverlappingWithHeightSlack(shape, &other->mShape, COLLISION_HEIGHT_SLACK) == FALSE) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->OnCollide(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->OnCollide(object);
            }
        } else {
            if (DoShapesOverlap(shape, &other->mShape) == FALSE) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->OnCollide(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->OnCollide(object);
            }
        }
    }
}

// Where a solid object ends up when pushed out of at most two characters it runs into.
BOOL PushOutOfCharacters(CollCommon &object, Vec3 *newPosition, Vec3 *pushedPosition) {
    s32 pushX[2];
    s32 pushZ[2];
    s32 i;
    CollCommon *other;
    if ((object.mFlags & COLLISION_FLAG_ENABLED) == 0) {
        return FALSE;
    }
    if ((object.mFlags & COLLISION_FLAG_SOLID) == 0) {
        return FALSE;
    }
    Vec3 savedPosition = object.mShape.mPos;
    i = 0;
    object.mShape.mPos = *newPosition;
    for (other = gCollisionListPointer->mHead; other != NULL; other = other->mNext) {
        Character *owner;
        s32 distance;
        if (other == &object) {
            continue;
        }
        if ((other->mFlags & COLLISION_FLAG_ENABLED) == 0) {
            continue;
        }
        if ((other->mFlags & COLLISION_FLAG_SOLID) == 0) {
            continue;
        }
        owner = other->mOwner;
        if (owner == NULL) {
            continue;
        }
        if ((owner->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
            continue;
        }
        if (owner->IsHiddenOutOfPlay() != FALSE) {
            continue;
        }
        if (other->mKindBits != 2) {
            if (other->mKindBits != 0x20) {
                continue;
            }
            if ((owner->mCharacterFlags & 0x80000) == 0) {
                continue;
            }
            if (owner->mScriptThread == NULL && owner->mScriptControl == NULL) {
                continue;
            }
        }
        Vec3 ownerPosition = *owner->GetPosition();
        Vec3 ownerPrevPosition = owner->mPrevPos;
        Vec3 toNew;
        // A character that moved this frame does not push.
        if (ownerPosition.x - ownerPrevPosition.x != 0) {
            continue;
        }
        if (ownerPosition.z - ownerPrevPosition.z != 0) {
            continue;
        }
        if (IsOverlappingFlat(&object.mShape, &other->mShape) == FALSE) {
            continue;
        }
        toNew = *newPosition;
        Vec3 *otherShapePosition = &other->mShape.mPos;
        SubtractVecCopy(&toNew, *otherShapePosition);
        toNew.y = 0;
        distance = GetVecLengthXZ(&toNew);
        if (distance <= 0) {
            continue;
        }
        NormalizeVecXZ(&toNew);
        distance = object.mShape.mScaledExtent + other->mShape.mScaledExtent - distance;
        pushX[i] = toNew.x * distance >> 12;
        pushZ[i] = toNew.z * distance >> 12;
        i++;
        if (i == 2) {
            break;
        }
    }
    object.mShape.mPos = savedPosition;
    if (i == 1) {
        pushedPosition->x = newPosition->x + pushX[0];
        pushedPosition->y = newPosition->y;
        pushedPosition->z = newPosition->z + pushZ[0];
    } else if (i == 2) {
        pushedPosition->x = pushX[1] + (newPosition->x + pushX[0]);
        pushedPosition->y = newPosition->y;
        pushedPosition->z = pushZ[1] + (newPosition->z + pushZ[0]);
    }
    return i > 0;
}

void UpdateCollisions(CollisionList *list) {
    CollCommon *object;
    for (object = list->mHead; object != NULL; object = object->mNext) {
        if ((object->mFlags & COLLISION_FLAG_ENABLED) != 0) {
            RefreshCollisionShape(*object);
        }
    }
    for (object = list->mHead; object != NULL; object = object->mNext) {
        CollideWithFollowing(object);
        object->mFlags &= ~COLLISION_FLAG_REFRESHED;
    }
}

s32 GetDefaultCollisionExtent() {
    return 0x1000;
}

void NopCollCommon() {}

#pragma thumb on
