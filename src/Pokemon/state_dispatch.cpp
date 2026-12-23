#include "Pokemon/state_dispatch.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Character/character_talk.h"
#include "Character/character_tint_and_velocity.h"
#include "Character/character_draw.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_movement.h"
#include "Character/outline_and_character_defaults.h"

#pragma thumb on
// Runs a Pokemon's current state once a frame, then the effects that go with its movement.
void Pokemon::UpdateCurrentState() {
    Vec3 velocity;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    if (mCharacterFlags & CHARACTER_FLAG_IN_PLAY) {
        if (mKind == POKEMON_KIND_FIELD &&
            (mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
            UpdateCharacterInView(this);
            return;
        }
        UpdateCharacterTintAndEffects(this);
        if (mOrbitEffectCount != 0) {
            SpawnOrbitEffects();
        }
        // The checks run first can take over the frame, and then the state is skipped.
        if (UpdateBeforeState(this) == FALSE) {
            SetVec(&velocity, 0, 0, 0);
            // Each state fills in this frame's velocity; some first look for something to react to.
            switch (mState) {
                case POKEMON_STATE_INITIAL:
                    SetupInitialState(this);
                    break;
                case POKEMON_STATE_STEERED:
                    UpdateSteeredState(this, &velocity);
                    break;
                case POKEMON_STATE_DECIDE:
                    UpdateDecideState(this);
                    break;
                case POKEMON_STATE_MOVE:
                    if (!TryReact(FALSE)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case POKEMON_STATE_GROUND_REST:
                    if (!TryReact(TRUE)) {
                        UpdateGroundRestState(&velocity);
                    }
                    break;
                case POKEMON_STATE_AIR_REST:
                    if (!TryReact(TRUE)) {
                        UpdateAirRestState(&velocity);
                    }
                    break;
                case POKEMON_STATE_UNREACTING_AIR_REST:
                    UpdateAirRestState(&velocity);
                    break;
                case POKEMON_STATE_UNREACTING_GROUND_REST:
                    UpdateGroundRestState(&velocity);
                    break;
                case POKEMON_STATE_RECORD_EFFECT:
                case POKEMON_STATE_KEPT_RECORD_EFFECT:
                    UpdateRecordEffectState(&velocity);
                    break;
                case POKEMON_STATE_TURN_TO_FOCUS:
                    UpdateTurnToFocusState(&velocity);
                    break;
                case POKEMON_STATE_MOVE_ATTACK:
                    AdvanceMoveState(&velocity);
                    break;
                case POKEMON_STATE_SMOKE_EFFECT:
                case POKEMON_STATE_WEIGHTED_SMOKE_EFFECT:
                    UpdateRecordEffectState(&velocity);
                    break;
                case POKEMON_STATE_FALL:
                    UpdateFallState(&velocity);
                    break;
                case 16:
                case POKEMON_STATE_JUMP:
                case POKEMON_STATE_JUMP_AHEAD:
                    UpdateJumpState(&velocity);
                    break;
                case POKEMON_STATE_PEEK_OUT:
                    UpdatePeekOutState(&velocity);
                    break;
                case POKEMON_STATE_PEEK_DELAY:
                    UpdatePeekDelayState(&velocity);
                    break;
                case POKEMON_STATE_HIDDEN_WAIT:
                    UpdateHiddenWaitState(&velocity);
                    break;
                case POKEMON_STATE_CHASE:
                    UpdateChaseState(&velocity);
                    break;
                case POKEMON_STATE_RUN_TO_TARGET:
                    UpdateRunToTargetState(&velocity);
                    break;
                case POKEMON_STATE_RUN_PAST:
                    UpdateRunPastState(&velocity);
                    break;
                case POKEMON_STATE_RETREAT:
                    UpdateRetreatState(&velocity);
                    break;
                case POKEMON_STATE_RUN_HALFWAY:
                    UpdateRunHalfwayState(&velocity);
                    break;
                case POKEMON_STATE_FADE_MOVE:
                    UpdateFadeMoveState(&velocity);
                    break;
                case POKEMON_STATE_REMOVE_FOLLOWER:
                    if (!TryReact(TRUE)) {
                        UpdateRemoveFollowerState(&velocity);
                    }
                    break;
                case POKEMON_STATE_RETURN_HOME:
                    UpdateReturnHomeState(&velocity);
                    break;
                case POKEMON_STATE_FOLLOW_LEADER:
                    UpdateFollowLeaderState(&velocity);
                    break;
                case POKEMON_STATE_FADE_OUT:
                    UpdateFadeOutState(&velocity);
                    break;
                case POKEMON_STATE_BLOCK_CAPTURE:
                    UpdateBlockCaptureState(&velocity);
                    break;
                case POKEMON_STATE_GROW:
                    UpdateGrowState(&velocity);
                    break;
                case POKEMON_STATE_ATTACK:
                    UpdateAttackState(&velocity);
                    break;
                case POKEMON_STATE_ACTION_EFFECT:
                    UpdateActionEffectState(&velocity);
                    break;
                case POKEMON_STATE_RUN_AHEAD:
                    UpdateRunAheadState(&velocity);
                    break;
                case POKEMON_STATE_STREAM_SOUND:
                    UpdateStreamSoundState(&velocity);
                    break;
                case POKEMON_STATE_REACTING_STREAM_SOUND:
                    if (!TryReact(TRUE)) {
                        UpdateStreamSoundState(&velocity);
                    }
                    break;
                case POKEMON_STATE_AHEAD_EFFECT:
                    UpdateAheadEffectState(&velocity);
                    break;
                case POKEMON_STATE_POLYGON_EFFECT:
                    UpdatePolygonEffectState(&velocity);
                    break;
                case POKEMON_STATE_SPAWN:
                    UpdateSpawnState(&velocity);
                    break;
                case POKEMON_STATE_BECOME_YAKUMONO:
                    UpdateBecomeYakumonoState(&velocity);
                    break;
                case 42:
                    UpdateState42(&velocity);
                    break;
                case POKEMON_STATE_WARP:
                    UpdateWarpState(&velocity);
                    break;
                case POKEMON_STATE_SINK:
                    UpdateSinkState(&velocity);
                    break;
                case POKEMON_STATE_EMERGE:
                    UpdateEmergeState(&velocity);
                    break;
                case POKEMON_STATE_LEAP_OUT:
                    UpdateLeapOutState(&velocity);
                    break;
                case POKEMON_STATE_PULSE_KIRI_ON:
                    UpdatePulseKiriOnState(&velocity);
                    break;
                case POKEMON_STATE_PULSE_KIRI_OFF:
                    UpdatePulseKiriOffState(&velocity);
                    break;
                case POKEMON_STATE_TURNING_EFFECT:
                    UpdateTurningEffectState(&velocity);
                    break;
                case POKEMON_STATE_RANDOM_TARGET_MOVE:
                    if (!TryReact(FALSE)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case POKEMON_STATE_LANDING:
                    UpdateLandingState(&velocity);
                    break;
                case POKEMON_STATE_SPAWN_PAIR:
                    UpdateSpawnPairState(&velocity);
                    break;
                case POKEMON_STATE_CIRCLING:
                    UpdateCirclingState(&velocity);
                    break;
                case POKEMON_STATE_HIDDEN_RUN:
                    UpdateHiddenRunState(&velocity);
                    break;
                case POKEMON_STATE_TRANSFORM:
                    UpdateTransformState(&velocity);
                    break;
                case POKEMON_STATE_OUT_AND_BACK:
                    UpdateOutAndBackState(&velocity);
                    break;
                case POKEMON_STATE_HOP_THEN_RUN:
                    UpdateHopThenRunState(&velocity);
                    break;
                case POKEMON_STATE_HOP_BACK:
                    UpdateHopBackState(&velocity);
                    break;
                case 59:
                    UpdateState59(&velocity);
                    break;
                case 60:
                    UpdateState60(&velocity);
                    break;
                case 61:
                    UpdateState61(&velocity);
                    break;
                case POKEMON_STATE_ORBITING_EFFECT:
                    UpdateOrbitingEffectState(&velocity);
                    break;
                case 63:
                    UpdateState63(&velocity);
                    break;
                case 64:
                    UpdateState64(&velocity);
                    break;
                case 65:
                    UpdateState65(&velocity);
                    break;
                case POKEMON_STATE_CONDITION_WAIT:
                    UpdateConditionWaitState(&velocity);
                    break;
                case POKEMON_STATE_FLOAT:
                    UpdateFloatState(&velocity);
                    break;
                case POKEMON_STATE_KNOCKBACK:
                    UpdateKnockbackState(&velocity);
                    break;
                case POKEMON_STATE_PAUSED:
                    UpdatePausedState(&velocity);
                    break;
                case POKEMON_STATE_PUSH_SPIN:
                    UpdatePushSpinState(&velocity);
                    break;
                case POKEMON_STATE_HIT_BOUNCE:
                    UpdateHitBounceState(&velocity);
                    break;
                case 72:
                    UpdateState72(&velocity);
                    break;
                case POKEMON_STATE_LOOK_AROUND:
                    UpdateLookAroundState(&velocity);
                    break;
                case POKEMON_STATE_HELD:
                    UpdateHeldState(&velocity);
                    break;
                case POKEMON_STATE_FOLLOWER_TARGET:
                    UpdateFollowerTargetState(&velocity);
                    break;
                case POKEMON_STATE_LAUNCH_PLAYER:
                    UpdateLaunchPlayerState(&velocity);
                    break;
                case POKEMON_STATE_RUN_TO_PLAYER:
                    UpdateRunToPlayerState(&velocity);
                    break;
                case POKEMON_STATE_RISE_AWAY:
                    UpdateRiseAwayState(&velocity);
                    break;
                case POKEMON_STATE_JUMP_SPIN:
                    UpdateJumpSpinState(&velocity);
                    break;
                case POKEMON_STATE_APPROACH:
                    UpdateApproachState(&velocity);
                    break;
                case POKEMON_STATE_FORCED_LEAVE:
                    UpdateForcedLeaveState(&velocity);
                    break;
                case POKEMON_STATE_HOP_THEN_REMOVE:
                    UpdateHopState(&velocity);
                    break;
                case POKEMON_STATE_RUN_TO_VIEW_EDGE:
                    if (!TryReact(FALSE)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case POKEMON_STATE_JUMP_THEN_RUN_OFF:
                    UpdateJumpThenRunOffState(&velocity);
                    break;
                case POKEMON_STATE_VIEW_EDGE_GROUND_REST:
                    if (!TryReact(FALSE)) {
                        UpdateGroundRestState(&velocity);
                    }
                    break;
                case POKEMON_STATE_VIEW_EDGE_AIR_REST:
                    if (!TryReact(TRUE)) {
                        UpdateAirRestState(&velocity);
                    }
                    break;
                case POKEMON_STATE_SHAKE:
                    UpdateShakeState(&velocity);
                    break;
                case POKEMON_STATE_DROP_SHAKE:
                    UpdateDropShakeState(&velocity);
                    break;
                case POKEMON_STATE_SPIN:
                case POKEMON_STATE_HIT_SPIN:
                    UpdateSpinState(&velocity);
                    break;
                case POKEMON_STATE_LEAVE:
                    UpdateLeaveState(&velocity);
                    break;
                case POKEMON_STATE_CAPTURED:
                    UpdateCapturedState(&velocity);
                    break;
                case POKEMON_STATE_SHRINK_RING:
                    UpdateShrinkRingState(&velocity);
                    break;
                case POKEMON_STATE_NEW_SPECIES:
                    UpdateNewSpeciesState(&velocity);
                    break;
                case POKEMON_STATE_RANDOM_EFFECT:
                    UpdateRandomEffectState(&velocity);
                    break;
                case POKEMON_STATE_START_EFFECT_SERIES:
                    UpdateStartEffectSeriesState(&velocity);
                    break;
                case POKEMON_STATE_SPAWN_FLANKS:
                    UpdateSpawnFlanksState(&velocity);
                    break;
                case POKEMON_STATE_AIMED_EFFECT:
                    UpdateAimedEffectState(&velocity);
                    break;
                case POKEMON_STATE_FLY_AWAY:
                    UpdateFlyAwayState(&velocity);
                    break;
                case POKEMON_STATE_MOVE_TO_POINT:
                    AdvanceMoveState(&velocity);
                    break;
                case POKEMON_STATE_CARRY_AWAY:
                    UpdateCarryAwayState(&velocity);
                    break;
                case POKEMON_STATE_DELIVER:
                    UpdateDeliverState(&velocity);
                    break;
                case POKEMON_STATE_CHASE_LINE_TAIL:
                    UpdateChaseLineTailState(&velocity);
                    break;
                case POKEMON_STATE_CIRCLE_POINT:
                    UpdateCirclePointState(&velocity);
                    break;
                case 106:
                    UpdateState106(&velocity);
                    break;
                case 107:
                    UpdateState107(&velocity);
                    break;
                case POKEMON_STATE_ATTACK_ANIM_HOLD:
                    UpdateAttackAnimHoldState(&velocity);
                    break;
                case POKEMON_STATE_ASSIST_CENTER_EFFECT:
                case POKEMON_STATE_LEAVE_CENTER_EFFECT:
                    UpdateCenterEffectState(&velocity);
                    break;
                case POKEMON_STATE_HEAL:
                    UpdateHealState(&velocity);
                    break;
                case POKEMON_STATE_HP_TO_LINE_TYPE:
                    UpdateHpToLineTypeState(&velocity);
                    break;
                case POKEMON_STATE_HOLD_OTHERS:
                    UpdateHoldOthersState(&velocity);
                    break;
                case POKEMON_STATE_ANIM_THEN_REST:
                    UpdateAnimThenRestState(&velocity);
                    break;
                case 99:
                case POKEMON_STATE_OUT_OF_PLAY:
                    break;
            }
            s32 z = velocity.z;
            s32 y = velocity.y;
            s32 x = velocity.x;
            mCharacterVelocity.x = x;
            mCharacterVelocity.y = y;
            mCharacterVelocity.z = z;
            UpdateActionEffect(&velocity);
            UpdateMoveEffects(&velocity);
        }
        UpdateAfterState(this);
    }
}
#pragma thumb off
