#include "main/code_02064a28.h"
#include "main/code_020346f0.h"
#include "main/code_020b132c.h"
#include "main/code_020b126c.h"
#include "types.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "main/code_020650e4.h"
#include "main/code_020651f8.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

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
                object->func_v2(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->func_v2(object);
            }
        } else if (typeBits == 0x24) {
            if (IsOverlappingWithHeightSlack(shape, &other->mShape, COLLISION_HEIGHT_SLACK) == FALSE) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->func_v2(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->func_v2(object);
            }
        } else {
            if (DoShapesOverlap(shape, &other->mShape) == FALSE) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->func_v2(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->func_v2(object);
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
        Vec3 otherPosition;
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
        otherPosition = *otherShapePosition;
        SubtractFromVec(&toNew, otherPosition);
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
