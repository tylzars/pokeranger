#include "main/code_0202df28.h"
#include "main/code_0203ea1c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020426a4.h"
#include "main/code_02065658.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0202c42c.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_020b1218.h"
#include "main/code_0202cb30.h"
#include "main/code_020346f0.h"
#include "main/code_0206549c.h"
#include "main/code_0202e1d0.h"

#pragma thumb on

s32 Pokemon::func_02003e88(s32 a) {
    if (Character::func_02003e88(a) != 0) {
        return 1;
    }
    switch (mUnk_4a0) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            switch (mUnk_618) {
                case 100:
                case 109:
                case 110:
                case 111:
                case 112:
                case 113:
                    break;
                case 101:
                case 102:
                case 103:
                case 104:
                case 105:
                case 106:
                case 107:
                case 108:
                default:
                    if (data_020f18c8->vfunc_76(a, (UnkStruct_020346f0 *) this) != 0) {
                        return 1;
                    }
                    break;
            }
            break;
    }
    return 0;
}

void Pokemon::func_v2(CollCommon *other) {
    Vec3 push;
    Vec3 difference;
    Vec3 position;
    switch (other->mKindBits) {
        case 1:
        case 16:
        case 32:
        case 64:
            push = *other->vfunc_4();
            position = *vfunc_4();
            difference = *SubtractFromVec(&position, &push);
            CopyVec(&push, &difference);
            if (IsZeroVec(&push) == 0) {
                NormalizeVec(&push);
                ScaleVec(&push, 0x800);
                mUnk_370 = push.x;
                mUnk_374 = push.y;
                mUnk_378 = push.z;
            }
            break;
    }
}

s32 CollidePokemonWithHitAreas(UnkStruct_020346f0 *pokemon) {
    s32 count;
    HitArea *area;
    s32 isOwner;
    UnkStruct_020346f0 *noOwner;
    s32 notOwner;
    u8 targetMask;
    if ((pokemon->mUnk_2bf & 1) == 0) {
        return 0;
    }
    if (pokemon->mUnk_639 != 0) {
        return 0;
    }
    if (pokemon->mKind == 3) {
        return 0;
    }
    count = 0;
    noOwner = NULL;
    notOwner = 0;
    if (&data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList != NULL) {
        for (area = data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList.mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                isOwner = (((IsCharacterHandleValid(&area->mOwner) != 0) ? ((UnkStruct_020346f0 *) area->mOwner.mUnk_00)
                                                                         : (noOwner)) == pokemon)
                              ? (1)
                              : (notOwner);
                targetMask = area->mTargetMask;
                if (isOwner != 0 && (targetMask & 2) != 0 || isOwner == 0 && (targetMask & 4) != 0) {
                    RefreshCollisionShape((CollCommon *) ((u32 *) ((u8 *) pokemon + 0x2b8)));
                    count++;
                    if (DoShapesOverlap(area, (u8 *) pokemon + 0x2c0) != 0) {
                        CallOwnerOnHit(area, (UnkStruct_02007bc4 *) pokemon);
                        pokemon->vfunc_83(area);
                    }
                }
            }
        }
    }
    return count;
}

void ApplyPokemonHitArea(UnkStruct_020346f0 *pokemon, HitArea *area) {
    pokemon->ApplyHit(area->mKindBits, (Unk020655e0 *) area);
}

void RunTowardHitSource(UnkStruct_020346f0 *pokemon, Unk020655e0 *area, UnkStruct_020346f0 *source) {
    if (source->vfunc_2() == 1) {
        if (GetHitEffectId(area) == 29) {
            pokemon->func_020426a4();
            Vec3 *sourcePos = source->vfunc_76();
            pokemon->mTarget.x = sourcePos->x;
            pokemon->mTarget.y = sourcePos->y;
            pokemon->mTarget.z = sourcePos->z;
            pokemon->mTargetSet = 1;
            pokemon->mRunning = 1;
            pokemon->SetState(3);
        }
    }
}
