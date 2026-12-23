#include "main/code_0206a944.h"
#include "main/code_0206e34c.h"
#include "main/code_02066774.h"
#include "main/code_02047210.h"
#include "code_020c1b28.h"
#include "fixed_vector_math.h"

#pragma thumb off

// Heading of the horizontal part of a vector.
s16 GetVectorHeading(Vec3 *vector) {
    return FX_Atan2(-vector->x, -vector->z);
}

u8 GetHeadingQuadrant(s32 heading) {
    if (heading < (s32) 0xffffe6de) {
        return 3;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading < 0x1922) {
        return 1;
    }
    return 0;
}

// Unit vector on the ground plane for a heading quadrant.
void GetQuadrantDirection(Vec3 *direction, s32 quadrant) {
    direction->y = 0;
    switch (quadrant) {
        case 0:
            direction->x = 0xfffff225;
            direction->z = 0x800;
            break;
        case 1:
            direction->x = 0xfffff225;
            direction->z = -0x800;
            break;
        case 2:
            direction->x = 0xddb;
            direction->z = -0x800;
            break;
        case 3:
            direction->x = 0xddb;
            direction->z = 0x800;
            break;
    }
}

// Turns the emitter velocity to the point at the same speed; new effects live until they reach it.
void AimEmitterAtPoint(EffectEmitter *emitter, Vec3 *point) {
    Vec3 offset;
    s32 speed;
    if (emitter != NULL) {
        offset.x = point->x - emitter->mPos.x;
        offset.y = 0;
        offset.z = point->z - emitter->mPos.z;
        if (offset.x != 0 || offset.z != 0) {
            offset.y = point->y - emitter->mPos.y;
            speed = VEC_Mag(&emitter->mVelocity);
            if (speed != 0) {
                emitter->mLifeFrameCount = FX_DivS32(VEC_Mag(&offset), speed);
                VEC_Normalize(&offset, &offset);
                offset.x = MUL_FIXED12_ROUNDED(offset.x, speed);
                offset.y = MUL_FIXED12_ROUNDED(offset.y, speed);
                offset.z = MUL_FIXED12_ROUNDED(offset.z, speed);
                emitter->mVelocity.x = offset.x;
                emitter->mVelocity.y = offset.y;
                emitter->mVelocity.z = offset.z;
                emitter->mAngle = GetVectorHeading(&offset);
                emitter->mUseAngle = 1;
            } else {
                emitter->mLifeFrameCount = 0;
                emitter->mUseAngle = 0;
            }
        }
    }
}

HitAreaView *GetEffectHitArea(EffectControl *effect) {
    if (effect->mUnk_364->mHitAreas == NULL) {
        return NULL;
    }
    return (HitAreaView *) FindHitArea(effect->mUnk_364->mHitAreas, effect->mUnk_304);
}

void AddEffectToList(EffectControl *effect, EffectControl **head) {
    if (*head != NULL) {
        (*head)->mUnk_35c = effect;
        effect->mUnk_360 = *head;
    } else {
        effect->mUnk_360 = NULL;
    }
    effect->mUnk_35c = NULL;
    *head = effect;
}

void RemoveEffectFromList(EffectControl *effect, EffectControl **head) {
    if (effect->mUnk_360 != NULL) {
        effect->mUnk_360->mUnk_35c = effect->mUnk_35c;
    }
    if (effect->mUnk_35c != NULL) {
        effect->mUnk_35c->mUnk_360 = effect->mUnk_360;
        return;
    }
    if (*head == effect) {
        *head = effect->mUnk_360;
    }
}

EffectControl::EffectControl(Unk020519ccH *system) {
    mUnk_2b6 = 0;
    mUnk_2b8 = 0;
    mUnk_339_0 = EFFECT_STATE_FREE;
    mUnk_34c = 0;
    mUnk_354 = 0;
    mUnk_358 = NULL;
    mUnk_35c = NULL;
    AddEffectToList(this, &system->mUnk_0008);
}
