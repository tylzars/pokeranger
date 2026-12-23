#include "Pokemon/states_rest.h"
#include "Sprite/anim_player.h"
#include "Pokemon/bob_offset.h"
#include "Pokemon/moves_jump_slow_and_swerve.h"
#include "Pokemon/move_heading_step.h"
#include "Pokemon/fall_step.h"
#include "Pokemon/state_set.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/turn_speed.h"
#include "Pokemon/random_height.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/map_random.h"
#include "Math/map_random_below.h"
#include "Math/wrap_radians.h"
#include "Sound/stream_and_waza_sound.h"
#include "Character/character_in_view.h"
#include "fixed_arctangent.h"
#include "Math/sin_cos.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Keeps the sight action 48 target point beyond the found target.
void Pokemon::UpdateOvershootTargetAndClearCount() {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 angle;
    s32 deltaZ;

    if (mKind == POKEMON_KIND_CAPTURE && GetSightAction() == POKEMON_ACTION_OVERSHOOT) {
        if (FindLineEndInSight(this, &targetPos, &heading, &distance)) {
            angle = GetPosition()->x - targetPos.x;
            deltaZ = GetPosition()->z - targetPos.z;
            angle = WrapRadians(FX_Atan2(angle, deltaZ));
            Vec3 position = targetPos;
            MoveAlongHeading(&position, 0xa000, angle);
            mTarget.x = position.x;
            mTarget.y = position.y;
            mTarget.z = position.z;
            TurnTowardTarget();
        }
    }
    if (mMoveKind == 36 && mKind == POKEMON_KIND_CAPTURE && mState == POKEMON_STATE_MOVE_ATTACK) {
        mCaptureFrames = 0;
    }
}

// Rest state on the ground: waits until the rest ends.
void Pokemon::UpdateGroundRestState(Vec3 *move) {
    s32 moveKind;
    s32 minFrames;

    switch (mStep) {
        case 0:
            ResetActionFields();
            if (TryStartRestAction()) {
                return;
            }
            if (ShouldEndRest()) {
                minFrames = 30;
                if (mNoActionTimer < minFrames) {
                    mNoActionTimer = minFrames;
                }
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            moveKind = mMoveKind;
            if (moveKind == POKEMON_MOVE_KIND_HIDE_WHILE_MOVING && mHidesWhileMoving == 0) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 2;
                break;
            }
            if (moveKind == POKEMON_MOVE_KIND_ABILITY_ANIM) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 2;
                break;
            }
            if (moveKind == POKEMON_MOVE_KIND_HIGH_JUMP) {
                ResetMoveState();
                SetAnimation(POKEMON_ANIM_WALK);
                mStep = 2;
                break;
            }
            if (mFlyStandDesc) {
                if (GetAnimation() == POKEMON_ANIM_FLY || GetAnimation() == POKEMON_ANIM_HOVER) {
                    SetAnimation(POKEMON_ANIM_FLY_STAND);
                    mStep = 1;
                    break;
                }
            }
            if (mAttack1StandDesc) {
                if (GetAnimation() == POKEMON_ANIM_ATTACK1) {
                    SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                    mStep = 1;
                    break;
                }
            }
            if (mWalkStandDesc) {
                if (GetAnimation() == POKEMON_ANIM_WALK) {
                    SetAnimation(POKEMON_ANIM_WALK_STAND);
                    if (mHidesWhileMoving) {
                        SpawnEffect9b();
                        mHidden = FALSE;
                        PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POP01));
                    }
                    mStep = 1;
                    break;
                }
            }
            SetAnimation(POKEMON_ANIM_STAND);
            if (mHidesWhileMoving) {
                SetCollisionEnabled(TRUE);
            }
            mStep = 2;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_STAND);
                if (mHidesWhileMoving) {
                    SetCollisionEnabled(TRUE);
                }
                mStep = 2;
            }
            break;
        case 2:
            if (mState == POKEMON_STATE_VIEW_EDGE_GROUND_REST) {
                mStateTimer = 1;
            } else if (mRestOverrideState == 1) {
                mRestOverrideState = 2;
                mStateTimer = mStateValue;
            } else {
                mStateTimer = GetRandomRestTime();
            }
            mStep = 3;
        case 3:
            if (mStateTimer == 0) {
                if (mHoldRest == 0) {
                    SetState(POKEMON_STATE_DECIDE);
                }
            } else if (mKind == POKEMON_KIND_CAPTURE) {
                if (ShouldLeaveMap(this)) {
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    if (mMoveKind == POKEMON_MOVE_KIND_HIGH_JUMP) {
        AdvanceJumpMove(move, 0);
    } else {
        ApplyFall(move);
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        TurnTowardPlayer();
    }
}

BOOL Pokemon::ShouldEndRest() {
    if (mKind == POKEMON_KIND_FIELD) {
        if (IsNoRestPosition(GetPosition())) {
            return TRUE;
        }
    } else if (mKind == POKEMON_KIND_CAPTURE) {
        if (IsInView() == FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Pokemon::TryStartRestAction() {
    u32 roll;

    if (mKind == POKEMON_KIND_CAPTURE && GetIdleAction() == POKEMON_IDLE_ACTION_SINK_OR_EMERGE &&
        mIdleActionTimer == 0) {
        roll = MapRandomBelow(100);
        if (roll < GetIdleActionChance()) {
            SetCollisionEnabled(FALSE);
            if (mHidden) {
                mIdleActionTimer = GetIdleActionValue();
                SetState(POKEMON_STATE_EMERGE);
            } else {
                SetState(POKEMON_STATE_SINK);
            }
            return TRUE;
        }
    }
    if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
        if (mMoveKind == POKEMON_MOVE_KIND_LEAP_OUT) {
            SetState(POKEMON_STATE_LEAP_OUT);
            return TRUE;
        }
        if (mNoActionTimer == 0 && GetIdleAction() == POKEMON_IDLE_ACTION_LEAP_OUT) {
            roll = MapRandomBelow(100);
            if (roll < GetIdleActionChance()) {
                SetState(POKEMON_STATE_LEAP_OUT);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Rest state in the air: bobs until the rest ends.
void Pokemon::UpdateAirRestState(Vec3 *move) {
    s32 heading;
    s32 limit;

    switch (mStep) {
        case 0:
            ResetActionFields();
            if (ShouldEndRest()) {
                limit = 30;
                if (mNoActionTimer < limit) {
                    mNoActionTimer = limit;
                }
                SetState(POKEMON_STATE_DECIDE);
                break;
            }
            if (mMoveKind == POKEMON_MOVE_KIND_SLOPE) {
                SetAnimation(POKEMON_ANIM_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_HOVER);
            }
            if (mState == POKEMON_STATE_VIEW_EDGE_AIR_REST) {
                mStateTimer = 1;
            } else if (mRestOverrideState == 1) {
                mRestOverrideState = 2;
                mStateTimer = mStateValue;
            } else {
                mStateTimer = GetRandomRestTime();
            }
            mStateCounter = 0;
            mTurnHeading = mHeading;
            mTargetHeight = GetRandomHeight();
            mStep = 1;
            break;
        case 1:
            move->y = NextBobOffset(GetWalkSpeed());
            if (move->y < 0) {
                if (move->y + GetPosition()->y <= 0) {
                    move->y = 0;
                }
            }
            if (move->y > 0) {
                if (move->y + GetPosition()->y > mTargetHeight) {
                    move->y = 0;
                }
            }
            if (mKind == POKEMON_KIND_FOLLOWER) {
                TurnTowardPlayer();
                break;
            }
            if (mStateTimer == 0 && mHoldRest == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            if (mNoticedPlayer == 0) {
                if (mMoveKind != POKEMON_MOVE_KIND_STEADY_HEIGHT && mMoveKind != POKEMON_MOVE_KIND_WEAVE_FLY &&
                    mMoveKind != 19) {
                    limit = 45;
                    if (mStateTimer > limit) {
                        mStateCounter = mStateCounter + 1;
                        if (mStateCounter > 20) {
                            if (MapRandomBelow(20) == 0) {
                                mStateCounter = 0;
                                mTurnHeading = MapRandomSigned(RADIANS_HALF_TURN);
                            }
                        }
                    }
                    heading = mHeading;
                    if (mTurnHeading != heading) {
                        mHeading = WrapRadians(heading + ComputeTurnStep(heading, mTurnHeading, GetTurnSpeed()));
                        FaceHeading();
                    }
                }
            }
            break;
    }
}
