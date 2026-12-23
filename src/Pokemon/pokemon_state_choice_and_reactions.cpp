#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/pokemon_fade.h"
#include "Pokemon/pokemon.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Menu/menu_screens.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/state_set.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/body_shape.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Player/player_position.h"
#include "Math/map_random.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pick_other_target.h"
#include "Effect/effect_handle.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/states_group_follow.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Character/character_handle.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/overhead_effect.h"
#include "Math/sin_cos.h"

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

// Sight action 62: aims at another object in sight and enters the state for it.
BOOL Pokemon::TryReactToOtherInSight() {
    int state;

    if (GetSightAction() == POKEMON_ACTION_REACT_TO_OTHER && mState != POKEMON_STATE_TRANSFORM) {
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
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_JUMP);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_OUT_AND_BACK:
            if (mState != POKEMON_STATE_OUT_AND_BACK) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_OUT_AND_BACK);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_TURNING_EFFECT:
            if (mState != POKEMON_STATE_TURNING_EFFECT) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_TURNING_EFFECT);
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
            if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                source = GetPosition();
                position.x = source->x;
                position.y = source->y;
                position.z = source->z;
                other->StartChaseState(&position);
            }
        }
    }
}

BOOL Pokemon::TryCloseReaction(s32 distance) {
    if (GetSightAction() == POKEMON_ACTION_PEEK_DELAY && distance < (mRecord->mBodyRadius << 9)) {
        SetState(POKEMON_STATE_PEEK_DELAY);
        return TRUE;
    }
    return FALSE;
}

// Starts the sight actions that cut in on other behaviour; a jump is aimed at the point. TRUE if one began.
BOOL Pokemon::TryUrgentTargetSightAction(Vec3 *targetPos) {
    int state;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RETREAT_EFFECT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = TRUE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETREAT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = FALSE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_JUMP);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RANDOM_TARGET_MOVE:
            state = TryPickRandomTarget();
            if (state != 0) {
                SetState(state);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_FADE_MOVE:
            if (mState != POKEMON_STATE_FADE_MOVE) {
                SetState(POKEMON_STATE_FADE_MOVE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_HIDDEN_RUN:
            if (mState != POKEMON_STATE_HIDDEN_RUN) {
                SetState(POKEMON_STATE_HIDDEN_RUN);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_WARP:
            if (mState != POKEMON_STATE_WARP) {
                SetState(POKEMON_STATE_WARP);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Reacts to a sighted target with this Pokemon's sight action; TRUE when it changes state.
BOOL Pokemon::TryTargetSightAction(s32 distance, Vec3 *targetPos, s32 angle) {
    Vec3 point;
    Vec3 *source;
    s32 state;
    s32 reach;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RECORD_EFFECT:
            state = GetRecordEffectState();
            if (state != 0) {
                if (IsFullyInView(this) != FALSE) {
                    mRepeatsEffect = TRUE;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(state);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_SMOKE_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(POKEMON_STATE_SMOKE_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_WEIGHTED_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_WEIGHTED_SMOKE_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(POKEMON_STATE_WEIGHTED_SMOKE_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_CHASE:
            if (mState != POKEMON_STATE_CHASE) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_CHASE_TO_EFFECT:
            if (mState != POKEMON_STATE_CHASE) {
                if (mCanHide == 0 || mHidden == 0) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mChaseEndsInEffect = TRUE;
                    mStateValue = GetSightActionTime();
                    SetState(POKEMON_STATE_CHASE);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_RUN_PAST:
            if (mState != POKEMON_STATE_RUN_PAST) {
                if (mCanHide == 0 || mHidden == 0) {
                    mAttackStrength = mRecord->mAttackParams->mAttackStrength;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SpawnOverheadEffect();
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    SetState(POKEMON_STATE_RUN_PAST);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_RUN_TO_TARGET:
            if (mState != POKEMON_STATE_RUN_TO_TARGET) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_RUN_TO_TARGET);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LANDING:
            if (mState != POKEMON_STATE_LANDING) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_LANDING);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_JUMP_RUN_OFF_EFFECT:
            mSpawnsEffect7a = TRUE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(POKEMON_STATE_JUMP_THEN_RUN_OFF);
            return TRUE;
        case POKEMON_ACTION_JUMP_RUN_OFF:
            mSpawnsEffect7a = FALSE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(POKEMON_STATE_JUMP_THEN_RUN_OFF);
            return TRUE;
        case POKEMON_ACTION_SPAWN_PAIR:
            if (mHiddenInObject == 0) {
                if (mState != POKEMON_STATE_SPAWN_PAIR) {
                    if (IsFullyInView(this) != FALSE) {
                        SetState(POKEMON_STATE_SPAWN_PAIR);
                        return TRUE;
                    }
                }
            }
            break;
        // This action's beam reaches the target, or further when the action's own reach is longer.
        case POKEMON_ACTION_POLYGON_EFFECT:
            if (mState != POKEMON_STATE_POLYGON_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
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
                    MoveAlongHeading(&point, reach, angle);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                    SetState(POKEMON_STATE_POLYGON_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_BLOCK_CAPTURE:
            if (mState != POKEMON_STATE_BLOCK_CAPTURE) {
                if (IsFullyInView(this) != FALSE) {
                    SetState(POKEMON_STATE_BLOCK_CAPTURE);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// Reacts to the player inside the sight range and angle; returns TRUE after a state change.
BOOL Pokemon::TryFieldReaction(BOOL turnToPlayer) {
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
    if (groundOrDistance != 0 && IsHeadingInView(GetPlayerHeading()) != FALSE) {
        groundOrDistance = GetPlayerDistance();
        homeOrNear = 1;
        if (mIgnoresHomeArea == 0) {
            source = GetPosition();
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            if (IsInHomeArea(&position) == FALSE) {
                homeOrNear = 0;
            }
            source = GetPlayerPosition();
            playerPos.x = source->x;
            playerPos.y = source->y;
            playerPos.z = source->z;
            if (IsInHomeArea(&playerPos) == FALSE) {
                homeOrNear = 0;
            }
        }
        if (homeOrNear != 0 && groundOrDistance < GetFarDistance()) {
            if (turnToPlayer != 0) {
                TurnTowardPlayer();
            }
            if (GetIdleAction() == POKEMON_IDLE_ACTION_FADE && mActionEffectTimer == 1) {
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

    if (GetSightAction() == POKEMON_ACTION_FOLLOWER_TARGET && mNoActionTimer == 0) {
        state = PickFollowerTargetState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

// Starts the sight actions that cut in on other behaviour; a jump is aimed at the player. TRUE if one began.
BOOL Pokemon::TryUrgentSightAction() {
    Vec3 *playerPos;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RETREAT_EFFECT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = TRUE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETREAT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = FALSE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETURN_HOME:
            // Only from the ground: home when free to act, otherwise a retreat.
            if (GetPosition()->y == 0) {
                if (mState != POKEMON_STATE_RETREAT && mState != POKEMON_STATE_RETURN_HOME) {
                    if (mNoActionTimer == 0) {
                        SetState(POKEMON_STATE_RETURN_HOME);
                    } else {
                        SetState(POKEMON_STATE_RETREAT);
                    }
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                SetState(POKEMON_STATE_JUMP);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_FADE_MOVE:
            if (mState != POKEMON_STATE_FADE_MOVE) {
                SetState(POKEMON_STATE_FADE_MOVE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_HIDDEN_RUN:
            if (mState != POKEMON_STATE_HIDDEN_RUN) {
                SetState(POKEMON_STATE_HIDDEN_RUN);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_WARP:
            if (mState != POKEMON_STATE_WARP) {
                SetState(POKEMON_STATE_WARP);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

BOOL Pokemon::TryAnyRangeSightAction() {
    if (GetSightAction() == POKEMON_ACTION_REMOVE_FOLLOWER && mState != POKEMON_STATE_REMOVE_FOLLOWER) {
        SetState(POKEMON_STATE_REMOVE_FOLLOWER);
        return TRUE;
    }
    return FALSE;
}

// Starts the state that the sight action calls for at close range. TRUE if one began.
BOOL Pokemon::TryNearSightAction() {
    switch (GetSightAction()) {
        case POKEMON_ACTION_CHASE:
            if (mState != POKEMON_STATE_CHASE) {
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_CHASE_TO_EFFECT:
            if (mState != POKEMON_STATE_CHASE) {
                mChaseEndsInEffect = TRUE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_TO_TARGET:
            if (mState != POKEMON_STATE_RUN_TO_TARGET) {
                SetState(POKEMON_STATE_RUN_TO_TARGET);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_PAST:
            if (mState != POKEMON_STATE_RUN_PAST) {
                SetState(POKEMON_STATE_RUN_PAST);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RECORD_EFFECT:
            if (mState != POKEMON_STATE_RECORD_EFFECT) {
                SetState(POKEMON_STATE_RECORD_EFFECT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_SMOKE_EFFECT) {
                SetState(POKEMON_STATE_SMOKE_EFFECT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LANDING:
            if (mState != POKEMON_STATE_LANDING) {
                SetState(POKEMON_STATE_LANDING);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LAUNCH_PLAYER:
            if (mState != POKEMON_STATE_LAUNCH_PLAYER) {
                SetState(POKEMON_STATE_LAUNCH_PLAYER);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_TO_PLAYER:
            if (mState != POKEMON_STATE_RUN_TO_PLAYER) {
                SetState(POKEMON_STATE_RUN_TO_PLAYER);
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
        case POKEMON_ACTION_RECORD_EFFECT:
        case POKEMON_ACTION_RETURN_HOME:
        case POKEMON_ACTION_SMOKE_EFFECT:
        case POKEMON_ACTION_LAUNCH_PLAYER:
        case POKEMON_ACTION_RUN_TO_TARGET:
        case POKEMON_ACTION_RETREAT_EFFECT:
        case POKEMON_ACTION_RETREAT:
        case POKEMON_ACTION_CHASE:
        case POKEMON_ACTION_CHASE_TO_EFFECT:
        case POKEMON_ACTION_RUN_PAST:
            if (GetFirstPartyStillFrames() > 300) {
                break;
            }
            if (mState == POKEMON_STATE_INITIAL) {
                break;
            }
        case 4:
        case 5:
            mHoldRest = TRUE;
            break;
        default:
            state = GetRestState();
            if (state == POKEMON_STATE_AIR_REST || GetPosition()->y == 0) {
                SetState((u16) state);
                return TRUE;
            }
            break;
    }
    return FALSE;
}
