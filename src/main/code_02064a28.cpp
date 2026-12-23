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

Unk020f4584 *gCollisionListPointer;

void RefreshCollisionShape(CollCommon *object) {
    s32 changed;
    s32 value;
    Vec3 *vector;
    if ((object->mFlags & 2) != 0) {
        return;
    }
    vector = object->vfunc_4();
    object->mShape.mPosX = vector->x;
    object->mShape.mPosY = vector->y;
    object->mShape.mPosZ = vector->z;
    vector = object->vfunc_5();
    object->mShape.mVelocityX = vector->x;
    object->mShape.mVelocityY = vector->y;
    object->mShape.mVelocityZ = vector->z;
    changed = 0;
    value = object->vfunc_6();
    if (value != object->mShape.mExtent) {
        object->mShape.mExtent = value;
        changed = 1;
    }
    value = object->vfunc_7();
    if (value != object->mShape.mScale) {
        changed = 1;
        object->mShape.mScale = value;
    }
    if (changed != 0) {
        object->mShape.mScaledExtent = MUL_FIXED12_ROUNDED(object->mShape.mScale, object->mShape.mExtent);
        object->mShape.mScaledHoleExtent = MUL_FIXED12_ROUNDED(object->mShape.mScale, object->mShape.mHoleExtent);
    }
    object->mFlags |= 2;
}

void CollideWithFollowing(CollCommon *object) {
    CollCommon *other;
    CollisionShape *shape;
    if ((object->mFlags & 1) == 0) {
        return;
    }
    shape = &object->mShape;
    for (other = object->mNext; other != NULL; other = other->mNext) {
        if ((other->mFlags & 1) == 0) {
            continue;
        }
        s32 typeBits = object->mKindBits | other->mKindBits;
        if (typeBits == 0x21) {
            if (IsOverlappingWithHeightSlack(shape, &other->mShape, 0x1400) == 0) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->func_v2(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->func_v2(object);
            }
        } else if (typeBits == 0x24) {
            if (IsOverlappingWithHeightSlack(shape, &other->mShape, 0x1400) == 0) {
                continue;
            }
            if ((other->mKindBits & object->mTargetMask) != 0) {
                object->func_v2(other);
            }
            if ((object->mKindBits & other->mTargetMask) != 0) {
                other->func_v2(object);
            }
        } else {
            if (DoShapesOverlap(shape, &other->mShape) == 0) {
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

s32 PushOutOfCharacters(CollCommon *object, Vec3 *newPosition, Vec3 *pushedPosition) {
    s32 pushX[2];
    s32 pushZ[2];
    s32 i;
    CollCommon *other;
    if ((object->mFlags & 1) == 0) {
        return FALSE;
    }
    if ((object->mFlags & 0x20) == 0) {
        return FALSE;
    }
    Vec3 savedPosition = *(Vec3 *) &object->mShape;
    i = 0;
    *(Vec3 *) &object->mShape = *newPosition;
    for (other = gCollisionListPointer->mHead; other != NULL; other = other->mNext) {
        UnkStruct_020346f0 *owner;
        s32 distance;
        if (other == object) {
            continue;
        }
        if ((other->mFlags & 1) == 0) {
            continue;
        }
        if ((other->mFlags & 0x20) == 0) {
            continue;
        }
        owner = (UnkStruct_020346f0 *) other->mOwner;
        if (owner == NULL) {
            continue;
        }
        if ((owner->mUnk_418 & 0xe000) != 0) {
            continue;
        }
        if (owner->vfunc_53() != 0) {
            continue;
        }
        if (other->mKindBits != 2) {
            if (other->mKindBits != 0x20) {
                continue;
            }
            if ((owner->mUnk_418 & 0x80000) == 0) {
                continue;
            }
            if (owner->mUnk_474 == 0 && owner->mUnk_468 == 0) {
                continue;
            }
        }
        Vec3 ownerPosition = *owner->vfunc_76();
        Vec3 ownerPrevPosition = *(Vec3 *) &owner->mUnk_390;
        Vec3 toNew;
        Vec3 otherPosition;
        if (ownerPosition.x - ownerPrevPosition.x != 0) {
            continue;
        }
        if (ownerPosition.z - ownerPrevPosition.z != 0) {
            continue;
        }
        if (IsOverlappingFlat(&object->mShape, &other->mShape) == 0) {
            continue;
        }
        toNew = *newPosition;
        Vec3 *otherShapePosition = (Vec3 *) &other->mShape;
        otherPosition = *otherShapePosition;
        SubtractFromVec(&toNew, &otherPosition);
        toNew.y = 0;
        distance = GetVecLengthXZ(&toNew);
        if (distance <= 0) {
            continue;
        }
        NormalizeVecXZ(&toNew);
        distance = object->mShape.mScaledExtent + other->mShape.mScaledExtent - distance;
        pushX[i] = toNew.x * distance >> 12;
        pushZ[i] = toNew.z * distance >> 12;
        i++;
        if (i == 2) {
            break;
        }
    }
    *(Vec3 *) &object->mShape = savedPosition;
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
