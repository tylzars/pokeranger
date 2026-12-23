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

s32 Pokemon::TryStartTalkOrScript(s32 playerIndex) {
    if (Character::TryStartTalkOrScript(playerIndex) != 0) {
        return 1;
    }
    switch (mKind) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            switch (mState) {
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
                    if (gModeMgr->vfunc_76(playerIndex, (Pokemon *) this) != 0) {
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
            push = *other->GetShapePosition();
            position = *GetShapePosition();
            difference = *SubtractFromVec(&position, &push);
            CopyVec(&push, &difference);
            if (IsZeroVec(&push) == 0) {
                NormalizeVec(&push);
                ScaleVec(&push, 0x800);
                mCollisionPush.x = push.x;
                mCollisionPush.y = push.y;
                mCollisionPush.z = push.z;
            }
            break;
    }
}

s32 CollidePokemonWithHitAreas(Pokemon *pokemon) {
    s32 count;
    HitArea *area;
    s32 isOwner;
    Pokemon *noOwner;
    s32 notOwner;
    u8 targetMask;
    if ((pokemon->mFlags & COLLISION_FLAG_ENABLED) == 0) {
        return 0;
    }
    if (pokemon->mCaptureOrder != 0) {
        return 0;
    }
    if (pokemon->mKind == 3) {
        return 0;
    }
    count = 0;
    noOwner = NULL;
    notOwner = 0;
    if (&gMapMgr->mCurrentMap->mHitAreas.mActiveList != NULL) {
        for (area = gMapMgr->mCurrentMap->mHitAreas.mActiveList.mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                isOwner = (((IsCharacterHandleValid(&area->mOwner) != 0) ? ((Pokemon *) area->mOwner.mCharacter)
                                                                         : (noOwner)) == pokemon)
                              ? (1)
                              : (notOwner);
                targetMask = area->mTargetMask;
                if (isOwner != 0 && (targetMask & 2) != 0 || isOwner == 0 && (targetMask & 4) != 0) {
                    RefreshCollisionShape((CollCommon *) ((u32 *) ((u8 *) pokemon + 0x2b8)));
                    count++;
                    if (DoShapesOverlap(area, (u8 *) pokemon + 0x2c0) != 0) {
                        CallOwnerOnHit(area, (UnkStruct_02007bc4 *) pokemon);
                        pokemon->ApplyHitArea(area);
                    }
                }
            }
        }
    }
    return count;
}

void ApplyPokemonHitArea(Pokemon *pokemon, HitArea *area) {
    pokemon->ApplyHit(area->mKindBits, (Unk020655e0 *) area);
}

void RunTowardHitSource(Pokemon *pokemon, Unk020655e0 *area, Pokemon *source) {
    if (source->GetCharacterKind() == 1) {
        if (GetHitEffectId(area) == 29) {
            pokemon->func_020426a4();
            Vec3 *sourcePos = source->vfunc_08();
            pokemon->mTarget.x = sourcePos->x;
            pokemon->mTarget.y = sourcePos->y;
            pokemon->mTarget.z = sourcePos->z;
            pokemon->mTargetSet = 1;
            pokemon->mRunning = 1;
            pokemon->SetState(3);
        }
    }
}
