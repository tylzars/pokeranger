#include "main/code_0203aa08.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_02041210.h"
#include "main/code_020414fc.h"
#include "main/code_020413cc.h"
#include "main/code_020043d8.h"
#include "main/code_02041624.h"
#include "main/code_020319dc.h"
#include "main/code_020426a4.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"
#include "main/code_020448bc.h"

#pragma thumb on

static inline void SightAddHeadingStep(Vec3 *move, int length, int angle) {
    s32 trig;
    s32 index;

    if (angle >= 0) {
        trig = gSinCosTable[((((angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        trig = -gSinCosTable[((((-angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    move->x = move->x + (-(length * trig) >> 12);
    if (angle < 0) {
        angle = -angle;
    }
    index = (((angle << 16) / 0x6488) & 0xffff) >> 4;
    trig = gSinCosTable[(index << 1) + 1];
    move->z = move->z + (-(length * trig) >> 12);
}

// Sight action 62: aims at another object in sight and enters the state for it.
BOOL Pokemon::TryReactToOtherInSight() {
    int state;

    if (GetSightAction() == 62 && mState != 55) {
        state = PickOtherInSightState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Pokemon::TryTimedReaction(Vec3 *targetPos) {
    switch (GetCaptureAction()) {
        case 51:
            if (mState != 17) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mCaptureFrames = 0;
                    SetState(17);
                    return TRUE;
                }
            }
            break;
        case 65:
            if (mState != 56) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(56);
                    return TRUE;
                }
            }
            break;
        case 66:
            if (mState != 49) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(49);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// When its counter is non-zero, clears it and passes this position to the other active objects.
void Pokemon::StartOthersCaptureReaction() {
    Pokemon *other;
    Vec3 position;
    Vec3 *source;

    if (mCaptureFrames != 0) {
        mCaptureFrames = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mCharacterFlags & 0x10) != 0) {
                source = GetPosition();
                position.x = source->x;
                position.y = source->y;
                position.z = source->z;
                other->StartState22(&position);
            }
        }
    }
}

BOOL Pokemon::TryCloseReaction(int distance) {
    if (GetSightAction() == 34 && distance < (mRecord->mBodyRadius << 9)) {
        SetState(20);
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::TryUrgentTargetSightAction(Vec3 *targetPos) {
    int state;

    switch (GetSightAction()) {
        case 44:
            if (mState != 25) {
                mSpawnsEffect7a = TRUE;
                SetState(25);
                return TRUE;
            }
            break;
        case 45:
            if (mState != 25) {
                mSpawnsEffect7a = FALSE;
                SetState(25);
                return TRUE;
            }
            break;
        case 51:
            if (mState != 17) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(17);
                return TRUE;
            }
            break;
        case 40:
            state = TryPickRandomTarget();
            if (state != 0) {
                SetState(state);
                return TRUE;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return TRUE;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return TRUE;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

BOOL Pokemon::TryTargetSightAction(int distance, Vec3 *targetPos, int angle) {
    Vec3 point;
    Vec3 *source;
    s32 state;
    s32 reach;

    switch (GetSightAction()) {
        case 32:
            state = GetRecordEffectState();
            if (state != 0) {
                if (IsFullyInView(this) != 0) {
                    mRepeatsEffect = TRUE;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(state);
                    return TRUE;
                }
            }
            break;
        case 36:
            if (mState != 12) {
                if (IsFullyInView(this) != 0) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(12);
                    return TRUE;
                }
            }
            break;
        case 54:
            if (mState != 13) {
                if (IsFullyInView(this) != 0) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(13);
                    return TRUE;
                }
            }
            break;
        case 46:
            if (mState != 22) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 47:
            if (mState != 22) {
                if (mCanHide == 0 || mHidden == 0) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mChaseEndsInEffect = TRUE;
                    mStateValue = GetSightActionTime();
                    SetState(22);
                    return TRUE;
                }
            }
            break;
        case 49:
            if (mState != 24) {
                if (mCanHide == 0 || mHidden == 0) {
                    mAttackStrength = mRecord->mAttackParams->mAttackStrength;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SpawnOverheadEffect();
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    SetState(24);
                    return TRUE;
                }
            }
            break;
        case 41:
            if (mState != 23) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(23);
                return TRUE;
            }
            break;
        case 35:
            if (mState != 51) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(51);
                return TRUE;
            }
            break;
        case 42:
            mSpawnsEffect7a = TRUE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(84);
            return TRUE;
        case 43:
            mSpawnsEffect7a = FALSE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(84);
            return TRUE;
        case 56:
            if (mHiddenInObject == 0) {
                if (mState != 52) {
                    if (IsFullyInView(this) != 0) {
                        SetState(52);
                        return TRUE;
                    }
                }
            }
            break;
        case 63:
            if (mState != 14) {
                if (IsFullyInView(this) != 0) {
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    reach = GetIdleActionValue() << 9;
                    if (distance > reach) {
                        reach = distance;
                    }
                    source = GetPosition();
                    point.x = source->x;
                    point.y = source->y;
                    point.z = source->z;
                    SightAddHeadingStep(&point, reach, angle);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                    SetState(14);
                    return TRUE;
                }
            }
            break;
        case 57:
            if (mState != 32) {
                if (IsFullyInView(this) != 0) {
                    SetState(32);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// Reacts to the player inside the sight range and angle; returns TRUE after a state change.
BOOL Pokemon::TryKind0Reaction(int turnToPlayer) {
    s32 groundOrDistance;
    s32 homeOrNear;
    BOOL isFadedIdle;
    Vec3 position;
    Vec3 playerPos;
    Vec3 *source;

    mHoldRest = FALSE;
    groundOrDistance = IsFlyingOrGrounded(this);
    if (groundOrDistance != 0 && TryReactToFollower()) {
        return TRUE;
    }
    if (groundOrDistance != 0 && IsHeadingInView(GetPlayerHeading()) != 0) {
        groundOrDistance = GetPlayerDistance();
        homeOrNear = 1;
        if (mIgnoresHomeArea == 0) {
            source = GetPosition();
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            if (IsInHomeArea(&position) == 0) {
                homeOrNear = 0;
            }
            source = GetPlayerPosition();
            playerPos.x = source->x;
            playerPos.y = source->y;
            playerPos.z = source->z;
            if (IsInHomeArea(&playerPos) == 0) {
                homeOrNear = 0;
            }
        }
        if (homeOrNear != 0 && groundOrDistance < GetFarDistance()) {
            if (turnToPlayer != 0) {
                TurnTowardPlayer();
            }
            if (GetIdleAction() == 8 && mActionEffectTimer == 1) {
                isFadedIdle = TRUE;
            } else {
                isFadedIdle = FALSE;
            }
            if (mHidden == 0 && mNoticedPlayer == 0 && isFadedIdle == 0) {
                mNoticedPlayer = TRUE;
                SpawnNoticeEffect();
            }
            homeOrNear = GetNearDistance();
            if (groundOrDistance < homeOrNear) {
                if (TryUrgentSightAction()) {
                    return TRUE;
                }
            }
            if (mNoActionTimer == 0) {
                if (TryAnyRangeSightAction()) {
                    return TRUE;
                }
                if (groundOrDistance < homeOrNear) {
                    if (TryNearSightAction()) {
                        return TRUE;
                    }
                }
                if (TryHoldOrEnterRest()) {
                    return TRUE;
                }
            }
        } else {
            mNoticedPlayer = FALSE;
        }
    } else {
        mNoticedPlayer = FALSE;
    }
    return FALSE;
}

BOOL Pokemon::TryReactToFollower() {
    int state;

    if (GetSightAction() == 37 && mNoActionTimer == 0) {
        state = PickFollowerTargetState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Pokemon::TryUrgentSightAction() {
    Vec3 *playerPos;

    switch (GetSightAction()) {
        case 44:
            if (mState != 25) {
                mSpawnsEffect7a = TRUE;
                SetState(25);
                return TRUE;
            }
            break;
        case 45:
            if (mState != 25) {
                mSpawnsEffect7a = FALSE;
                SetState(25);
                return TRUE;
            }
            break;
        case 33:
            if (GetPosition()->y == 0) {
                if (mState != 25 && mState != 29) {
                    if (mNoActionTimer == 0) {
                        SetState(29);
                    } else {
                        SetState(25);
                    }
                    return TRUE;
                }
            }
            break;
        case 51:
            if (mState != 17) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                SetState(17);
                return TRUE;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return TRUE;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return TRUE;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

BOOL Pokemon::TryAnyRangeSightAction() {
    if (GetSightAction() == 50 && mState != 28) {
        SetState(28);
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::TryNearSightAction() {
    switch (GetSightAction()) {
        case 46:
            if (mState != 22) {
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 47:
            if (mState != 22) {
                mChaseEndsInEffect = TRUE;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 41:
            if (mState != 23) {
                SetState(23);
                return TRUE;
            }
            break;
        case 49:
            if (mState != 24) {
                SetState(24);
                return TRUE;
            }
            break;
        case 32:
            if (mState != 8) {
                SetState(8);
                return TRUE;
            }
            break;
        case 36:
            if (mState != 12) {
                SetState(12);
                return TRUE;
            }
            break;
        case 35:
            if (mState != 51) {
                SetState(51);
                return TRUE;
            }
            break;
        case 39:
            if (mState != 76) {
                SetState(76);
                return TRUE;
            }
            break;
        case 38:
            if (mState != 77) {
                SetState(77);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Some sight actions only set the rest hold; the others enter the rest state when they can.
BOOL Pokemon::TryHoldOrEnterRest() {
    s32 state;

    switch (GetSightAction()) {
        case 32:
        case 33:
        case 36:
        case 39:
        case 41:
        case 44:
        case 45:
        case 46:
        case 47:
        case 49:
            if (GetFirstPartyStillFrames() > 300) {
                break;
            }
            if (mState == 0) {
                break;
            }
        case 4:
        case 5:
            mHoldRest = TRUE;
            break;
        default:
            state = GetRestState();
            if (state == 5 || GetPosition()->y == 0) {
                SetState((u16) state);
                return TRUE;
            }
            break;
    }
    return FALSE;
}
