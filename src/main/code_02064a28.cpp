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

Unk020f4584 *data_020f4584;

void func_02064e58(CollCommon *object) {
    s32 changed;
    s32 value;
    Vec3 *vector;
    if ((object->mUnk_07 & 2) != 0) {
        return;
    }
    vector = object->vfunc_4();
    object->mUnk_08.mPosX = vector->x;
    object->mUnk_08.mPosY = vector->y;
    object->mUnk_08.mPosZ = vector->z;
    vector = object->vfunc_5();
    object->mUnk_08.mVelocityX = vector->x;
    object->mUnk_08.mVelocityY = vector->y;
    object->mUnk_08.mVelocityZ = vector->z;
    changed = 0;
    value = object->vfunc_6();
    if (value != object->mUnk_08.mExtent) {
        object->mUnk_08.mExtent = value;
        changed = 1;
    }
    value = object->vfunc_7();
    if (value != object->mUnk_08.mScale) {
        changed = 1;
        object->mUnk_08.mScale = value;
    }
    if (changed != 0) {
        object->mUnk_08.mScaledExtent = MUL_FIXED12_ROUNDED(object->mUnk_08.mScale, object->mUnk_08.mExtent);
        object->mUnk_08.mScaledHoleExtent = MUL_FIXED12_ROUNDED(object->mUnk_08.mScale, object->mUnk_08.mHoleExtent);
    }
    object->mUnk_07 |= 2;
}

void CollideWithFollowing(CollCommon *object) {
    CollCommon *other;
    Unk020651f8 *shape;
    if ((object->mUnk_07 & 1) == 0) {
        return;
    }
    shape = &object->mUnk_08;
    for (other = object->mUnk_3c; other != NULL; other = other->mUnk_3c) {
        if ((other->mUnk_07 & 1) == 0) {
            continue;
        }
        s32 typeBits = object->mUnk_04 | other->mUnk_04;
        if (typeBits == 0x21) {
            if (IsOverlappingWithHeightSlack(shape, &other->mUnk_08, 0x1400) == 0) {
                continue;
            }
            if ((other->mUnk_04 & object->mUnk_05) != 0) {
                object->func_v2(other);
            }
            if ((object->mUnk_04 & other->mUnk_05) != 0) {
                other->func_v2(object);
            }
        } else if (typeBits == 0x24) {
            if (IsOverlappingWithHeightSlack(shape, &other->mUnk_08, 0x1400) == 0) {
                continue;
            }
            if ((other->mUnk_04 & object->mUnk_05) != 0) {
                object->func_v2(other);
            }
            if ((object->mUnk_04 & other->mUnk_05) != 0) {
                other->func_v2(object);
            }
        } else {
            if (func_01ffea60(shape, &other->mUnk_08) == 0) {
                continue;
            }
            if ((other->mUnk_04 & object->mUnk_05) != 0) {
                object->func_v2(other);
            }
            if ((object->mUnk_04 & other->mUnk_05) != 0) {
                other->func_v2(object);
            }
        }
    }
}

s32 func_02064a28(CollCommon *object, Vec3 *newPosition, Vec3 *pushedPosition) {
    s32 pushX[2];
    s32 pushZ[2];
    s32 i;
    CollCommon *other;
    if ((object->mUnk_07 & 1) == 0) {
        return 0;
    }
    if ((object->mUnk_07 & 0x20) == 0) {
        return 0;
    }
    Vec3 savedPosition = *(Vec3 *) &object->mUnk_08;
    i = 0;
    *(Vec3 *) &object->mUnk_08 = *newPosition;
    for (other = data_020f4584->mUnk_00; other != NULL; other = other->mUnk_3c) {
        UnkStruct_020346f0 *owner;
        s32 distance;
        if (other == object) {
            continue;
        }
        if ((other->mUnk_07 & 1) == 0) {
            continue;
        }
        if ((other->mUnk_07 & 0x20) == 0) {
            continue;
        }
        owner = (UnkStruct_020346f0 *) other->mUnk_34;
        if (owner == NULL) {
            continue;
        }
        if ((owner->mUnk_418 & 0xe000) != 0) {
            continue;
        }
        if (owner->vfunc_53() != 0) {
            continue;
        }
        if (other->mUnk_04 != 2) {
            if (other->mUnk_04 != 0x20) {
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
        if (IsOverlappingFlat(&object->mUnk_08, &other->mUnk_08) == 0) {
            continue;
        }
        toNew = *newPosition;
        Vec3 *otherShapePosition = (Vec3 *) &other->mUnk_08;
        otherPosition = *otherShapePosition;
        func_020b141c(&toNew, &otherPosition);
        toNew.y = 0;
        distance = func_020b126c(&toNew);
        if (distance <= 0) {
            continue;
        }
        func_020b12cc(&toNew);
        distance = object->mUnk_08.mScaledExtent + other->mUnk_08.mScaledExtent - distance;
        pushX[i] = toNew.x * distance >> 12;
        pushZ[i] = toNew.z * distance >> 12;
        i++;
        if (i == 2) {
            break;
        }
    }
    *(Vec3 *) &object->mUnk_08 = savedPosition;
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
