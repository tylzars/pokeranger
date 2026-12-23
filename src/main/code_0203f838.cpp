#include "main/code_0203f838.h"
#include "main/code_0202c42c.h"
#include "main/code_0202cb30.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_02042acc.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0204307c.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f354.h"
#include "main/code_0203fd6c.h"
#include "main/code_0205683c.h"
#include "main/code_0206bcc0.h"
#include "main/code_020148d4.h"
#include "main/code_020935ec.h"
#include "main/code_02092d04.h"
#include "main/code_02047210.h"

#pragma thumb on

int Pokemon::GetUnreactingRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case 18:
        case 19:
        case 20:
        case 23:
        case 24:
        case 0x25:
            return 7;
        case 2:
        case 16:
        case 21:
        case 22:
            if (GetPosition()->y > 0) {
                return 7;
            }
            break;
    }
    return 6;
}

int Pokemon::GetRecordEffectState() {
    if (mState == 8) {
        return 0;
    }
    if (mState == 9) {
        return 0;
    }
    switch (mMoveKind) {
        case 0x1b:
        case 0x1c:
            if (mHidden != 0) {
                return 0;
            }
    }
    if (GetNoInKind() == 0xcb && GetPosition()->y > 0) {
        return 0;
    }
    return 8;
}

void Pokemon::StartCapturedState() {
    mCaptureStarted = 1;
    SetCollisionEnabled(0);
    StopRecordEffect();
    StopEffects();
    StopFollowEffectsByOwner(&mAccessMap->mEffectMgr, this);
    SetState(0x5c);
}

void Pokemon::StartSpinState() {
    mAfterimageSpacing = mRecord->mDrawParams->mAfterimageSpacing;
    mAnim.mStepsPerCall = 1;
    if (TryStartActionState() == 0) {
        StopEffects();
        SetState(0x59);
    }
}

int Pokemon::StartRunToViewEdge() {
    Vec3 seenPos;
    s32 angle;
    s32 distance;
    s32 side;
    if (mKind == 2) {
        if (FindLineEndInSight(this, &seenPos, &angle, &distance) != 0) {
            side = GetPokemonHeadingQuadrant(angle);
            switch (side) {
                case 0:
                    side = MapRandomBelow(2) == 0 ? 2 : 1;
                    break;
                case 1:
                    side = MapRandomBelow(2) == 0 ? 3 : 1;
                    break;
                case 2:
                    side = MapRandomBelow(2) == 0 ? 3 : 0;
                    break;
                case 3:
                    side = MapRandomBelow(2) == 0 ? 2 : 0;
                    break;
            }
        } else {
            side = MapRandomBelow(4);
        }
    } else {
        side = MapRandomBelow(4);
    }
    Vec3 target = GetMapOrigin(&mAccessMap);
    s32 margin = 16 - mStateValue;
    s32 width = 0x100 - margin;
    s32 height = 0xc0 - margin;
    switch (side) {
        case 0:
            target.x += margin << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 1:
            target.x += width << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 2:
            target.x += MapRandomBelow(width) << 9;
            target.z += margin << 9;
            break;
        default:
            target.x += MapRandomBelow(width) << 9;
            target.z += height << 9;
            break;
    }
    if (mFlying != 0) {
        target.z += GetRandomHeight();
    }
    mTarget.x = target.x;
    mTarget.y = target.y;
    mTarget.z = target.z;
    mTargetSet = TRUE;
    mRunning = TRUE;
    if ((s32) mNoActionTimer < 60) {
        mNoActionTimer = 60;
    }
    SetState(0x53);
    return 1;
}

int Pokemon::PickFollowerTargetState() {
    if (mState != 0x4b) {
        Pokemon *follower = FindNearestFollower();
        if (follower != NULL) {
            SetCharacterHandle((CharacterHandle *) &mOtherObject, follower);
            return 0x4b;
        }
    }
    return 0;
}

Pokemon *Pokemon::FindNearestFollower() {
    Pokemon *nearest = NULL;
    s32 bestDistance = 0x7fffffff;
    Pokemon *other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mCharacterFlags & 0x10) != 0 && other->mKind == 1) {
            void *table = gPokemonDataTable;
            if (IsExcludedSpecies(table, other->GetCharacterId()) == 0) {
                Vec3 *positionForX = GetPosition();
                Vec3 *otherForX = other->GetPosition();
                Vec3 *positionForZ = GetPosition();
                Vec3 *otherForZ = other->GetPosition();
                s32 distance = ComputeLength2D(positionForX->x - otherForX->x, positionForZ->z - otherForZ->z);
                if (distance < bestDistance) {
                    nearest = other;
                    bestDistance = distance;
                }
            }
        }
        other = other->mNext;
    }
    if (bestDistance > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}

void Pokemon::HideInObject(Pokemon *object) {
    mHiddenInObject = 1;
    SetCharacterHandle((CharacterHandle *) &mOtherObject, object);
    if (GetNoInKind() == 0x83) {
        mHiddenInObjectTimer = 0x1770;
    } else {
        mHiddenInObjectTimer = 0x21c;
    }
    mHidden = 1;
    SetCollisionEnabled(0);
    mDrawFlags |= 1;
    mShadow.mHidden = 1;
    if ((object->mCharacterFlags & 0x20000) != 0) {
        mCharacterFlags |= 0x20000;
    } else {
        mCharacterFlags &= 0xfffdffff;
    }
    SetState(0x34);
    mStep = 10;
}

BOOL Yakumono::HasTargetPoint() {
    YakumonoListEntry *listData = mListEntry;
    int targetFlag;
    if (listData != NULL) {
        targetFlag = listData->mTargetPointKind;
    } else {
        targetFlag = 0;
    }
    if (targetFlag != 0) {
        return TRUE;
    }
    return FALSE;
}
