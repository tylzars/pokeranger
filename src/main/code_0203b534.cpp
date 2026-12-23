#include "main/code_0203b534.h"
#include "main/code_0203aa08.h"
#include "main/code_02040018.h"
#include "main/code_02041210.h"
#include "main/code_0204124c.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020310fc.h"
#include "main/code_02044ab4.h"
#include "main/code_02044934.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"

#pragma thumb on

void Pokemon::SetFieldIdleState() {
    int state;
    if (mNoActionTimer == 0) {
        state = PickFieldIdleState();
        if (state == 0) {
            state = POKEMON_STATE_MOVE;
        }
    } else {
        state = POKEMON_STATE_MOVE;
    }
    if ((mMoveKind == POKEMON_MOVE_KIND_FIELD_STAY_PUT || mMoveKind == POKEMON_MOVE_KIND_STAY_PUT) &&
        state == POKEMON_STATE_MOVE) {
        state = POKEMON_STATE_GROUND_REST;
    }
    SetState(state);
}

// Chooses a state from the idle action, a random target or the record; 0 for none.
s32 Pokemon::PickFieldIdleState() {
    u32 chance = GetIdleActionChance();
    u32 targetChance;
    if (MapRandomBelow(100) < chance) {
        switch (GetIdleAction()) {
            case POKEMON_IDLE_ACTION_TIMED_REST:
                if (mRestOverrideState == 0) {
                    mRestOverrideState = 1;
                    mStateValue = GetIdleActionValue();
                    return (u16) GetRestState();
                }
                mRestOverrideState = 0;
                break;
            case POKEMON_IDLE_ACTION_RUN:
                mRunning = TRUE;
                break;
            case POKEMON_IDLE_ACTION_TARGET_OTHER:
                return PickOtherAsTarget();
            case POKEMON_IDLE_ACTION_ACTION_EFFECT:
                if (mActionEffectTimer == 0) {
                    return POKEMON_STATE_ACTION_EFFECT;
                }
                break;
            case POKEMON_IDLE_ACTION_BLOCK_CAPTURE:
                return POKEMON_STATE_BLOCK_CAPTURE;
            case POKEMON_IDLE_ACTION_SPAWN: {
                s32 distance = GetPlayerDistance();
                if (distance < GetFarDistance()) {
                    if ((s32) mSpawnsRemaining > 0) {
                        distance = GetHomeDistance();
                        if (distance > 0x2000) {
                            if (distance < GetFarDistance()) {
                                return POKEMON_STATE_SPAWN;
                            }
                        }
                    }
                }
            } break;
            case POKEMON_IDLE_ACTION_ATTACK:
                return POKEMON_STATE_ATTACK;
            case POKEMON_IDLE_ACTION_STREAM_SOUND:
                return POKEMON_STATE_STREAM_SOUND;
            case POKEMON_IDLE_ACTION_REACTING_STREAM_SOUND:
                return POKEMON_STATE_REACTING_STREAM_SOUND;
            case POKEMON_IDLE_ACTION_RETURN_HOME: {
                s32 distance = GetHomeDistance();
                if (distance > GetNearDistance()) {
                    Vec3 *home = &mHomePosition;
                    mTarget.x = home->x;
                    mTarget.y = home->y;
                    mTarget.z = home->z;
                    mTargetSet = TRUE;
                    mRunning = TRUE;
                    return POKEMON_STATE_MOVE;
                }
            } break;
            case POKEMON_IDLE_ACTION_PEEK_OUT:
                return POKEMON_STATE_PEEK_OUT;
            case POKEMON_IDLE_ACTION_RECORD_EFFECT:
                return POKEMON_STATE_RECORD_EFFECT;
            case POKEMON_IDLE_ACTION_SMOKE_EFFECT:
                return POKEMON_STATE_SMOKE_EFFECT;
            case POKEMON_IDLE_ACTION_LANDING:
                return POKEMON_STATE_LANDING;
            case POKEMON_IDLE_ACTION_SPAWN_PAIR:
                if (mHiddenInObject == 0) {
                    return POKEMON_STATE_SPAWN_PAIR;
                }
                break;
            case POKEMON_IDLE_ACTION_CIRCLING:
                return POKEMON_STATE_CIRCLING;
            case POKEMON_IDLE_ACTION_HIDDEN_RUN:
                return POKEMON_STATE_HIDDEN_RUN;
            case POKEMON_IDLE_ACTION_WARP:
                return POKEMON_STATE_WARP;
        }
    }
    targetChance = GetRandomTargetChance();
    if (targetChance != 0 && MapRandomBelow(100) < targetChance) {
        Vec3 *playerForX = GetPlayerPosition();
        Vec3 *playerForZ = GetPlayerPosition();
        s32 distance = ComputeLength2D(playerForX->x - mHomePosition.x, playerForZ->z - mHomePosition.z);
        if (distance < GetHomeAreaExtent()) {
            s32 state = TryPickRandomTarget();
            if (state != 0) {
                return state;
            }
        }
    }
    if (mRecord->mYakumonoId != 0) {
        if (MapRandomBelow(100) < chance) {
            return POKEMON_STATE_BECOME_YAKUMONO;
        }
    }
    UpdateGroupLeadership();
    return 0;
}

BOOL Pokemon::TryReact(BOOL turnToPlayer) {
    BOOL result = FALSE;
    switch (mKind) {
        case POKEMON_KIND_FOLLOWER:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryFollowerFollow(turnToPlayer);
            break;
        case POKEMON_KIND_CAPTURE:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryCaptureReaction(turnToPlayer);
            break;
        case POKEMON_KIND_FIELD:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryFieldReaction(turnToPlayer);
            break;
    }
    return result;
}

// Keeps a follower beside the player at its follow point.
BOOL Pokemon::TryFollowerFollow(BOOL turnToPlayer) {
    s32 followXOrDistance;
    s32 followZ;
    Vec3 *posForX;
    Vec3 *posForZ;
    if (gGameData->mTuningValues.mSteerPokemonByKeys != 0 || mControl != NULL || mScriptThread != NULL ||
        mScriptControl != NULL) {
        if (mFlying != 0 || GetPosition()->y <= 0) {
            if (mState != POKEMON_STATE_STEERED) {
                ResetActionFields();
                SetState(POKEMON_STATE_STEERED);
            }
            return TRUE;
        }
    }
    followXOrDistance = mFollowPoint.x;
    followZ = mFollowPoint.z;
    posForX = GetPosition();
    posForZ = GetPosition();
    followXOrDistance = ComputeLength2D(posForX->x - followXOrDistance, posForZ->z - followZ);
    if (mFollowSettled != 0 && mFollowsAtSide != 0) {
        if (followXOrDistance <= GetPlayerDistance()) {
            mFollowSettled = FALSE;
        }
    }
    if (mFollowSettled == 0 && followXOrDistance > 0x1800) {
        if (followXOrDistance > GetFarDistance()) {
            mAnim.mStepsPerCall = 2;
            mRunning = TRUE;
        }
        if (mState != POKEMON_STATE_MOVE) {
            SetState(POKEMON_STATE_MOVE);
            return TRUE;
        }
    } else {
        if (mFollowSettled == 0 && mFollowsAtSide == 0) {
            mFollowSettled = TRUE;
        }
        mAnim.mStepsPerCall = 1;
        mRunning = FALSE;
    }
    return FALSE;
}

// Tries the reactions to others and to the drawn line in order of priority; TRUE once one starts.
BOOL Pokemon::TryCaptureReaction(BOOL turnToPlayer) {
    Vec3 targetPos;
    s32 angle;
    s32 distance;
    if (mAccessMap->IsCaptureActive() == FALSE) {
        return FALSE;
    }
    if (IsFlyingOrGrounded(this) == FALSE) {
        return FALSE;
    }
    if (GetCharacterId() == SPECIES_SUIKUN_SPAWNER && mHiddenInObject == 0) {
        if (TryGroupReaction() != FALSE) {
            return TRUE;
        }
    }
    if (mNoActionTimer == 0) {
        if (TryReactToOtherInSight() != FALSE) {
            return TRUE;
        }
    }
    if (FindLineEndInSight(this, &targetPos, &angle, &distance) != FALSE) {
        if (TryTimedReaction(&targetPos) != FALSE) {
            return TRUE;
        }
        if (TryCloseReaction(distance) != FALSE) {
            return TRUE;
        }
        if (distance < GetFarDistance()) {
            if (IsHeadingInView(angle) != FALSE) {
                if (TryUrgentTargetSightAction(&targetPos) != FALSE) {
                    return TRUE;
                }
                if (mNoActionTimer == 0) {
                    if (TryTargetSightAction(distance, &targetPos, angle) != FALSE) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// Turns the group to its focus once the others are all in view; alone, enters the spawn pair state.
BOOL Pokemon::TryGroupReaction() {
    int groupCount;
    int notState52Count;
    int inViewCount;
    Pokemon *other;
    if (IsFullyInView(this) != FALSE) {
        groupCount = 0;
        notState52Count = 0;
        inViewCount = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                other->mKind == POKEMON_KIND_CAPTURE && other->mHiddenInObject != 0) {
                int group = GetNoInKind();
                if (group == other->GetNoInKind()) {
                    groupCount++;
                    if (other->mState != POKEMON_STATE_SPAWN_PAIR) {
                        notState52Count++;
                        if (IsFullyInView(other) != FALSE) {
                            inViewCount++;
                        }
                    }
                }
            }
        }
        if (mGroupTurnBlockTimer == 0 && notState52Count >= 1 && groupCount == inViewCount) {
            for (other = mList->mFirst; other != NULL; other = other->mNext) {
                if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                    other->mKind == POKEMON_KIND_CAPTURE && other->mHiddenInObject != 0) {
                    int ownGroup = GetNoInKind();
                    if (ownGroup == other->GetNoInKind()) {
                        if (other->mState != POKEMON_STATE_SPAWN_PAIR) {
                            other->StartTurnToFocusState();
                        }
                    }
                }
            }
            StartTurnToFocusState();
            return TRUE;
        }
        if (groupCount == 0 && mState != POKEMON_STATE_SPAWN_PAIR) {
            SetState(POKEMON_STATE_SPAWN_PAIR);
            return TRUE;
        }
    }
    return FALSE;
}
