#include "Pokemon/pokemon_movement.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Math/wrap_radians.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/record_effect_spawn.h"
#include "Effect/effect_handle.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/hit_rate.h"
#include "Math/map_random.h"
#include "fixed_divide_and_square_root.h"
#include "types.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"
#include "Sound/stream_and_waza_sound.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Map/map.h"
#include "Character/spawns_from_character.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/states_rest.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "fixed_arctangent.h"

void Pokemon::ApplyFall(Vec3 *move) {
    if (GetPosition()->y > 0) {
        move->y += mVelocityY;
        if (move->y + GetPosition()->y < 0) {
            move->y = -GetPosition()->y;
            mVelocityY = 0;
        } else {
            mVelocityY += mFallAccel;
        }
    }
}

void Pokemon::AddHeadingStep(Vec3 *move, s32 length, s32 angle) {
    s32 trig;

    trig = LookupSin(angle);
    if (angle < 0) {
        angle = -angle;
    }
    move->x = move->x + (-(trig * length) >> 12);
    trig = gSinCosTable[RADIANS_SIN_COS_INDEX(angle) + 1];
    move->z = move->z + (-(trig * length) >> 12);
}

// Moves a Pokemon one frame by its move kind and turns it to its target; returns the next state.
s32 Pokemon::AdvanceMove(Vec3 *move, s32 speed) {
    s32 nextState;
    BOOL movesWhileTurning = FALSE;
    s32 distance = GetTargetDistance();
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        speed = GetRunSpeed();
    }
    s32 turnSpeed = GetTurnSpeed();
    // One move kind goes four times as fast while out of view.
    if (IsInView() == FALSE && mMoveKind == 36) {
        turnSpeed = turnSpeed << 2;
        speed = speed << 2;
    }
    s32 moveKind = mMoveKind;
    if (mKind == POKEMON_KIND_FOLLOWER && moveKind == POKEMON_MOVE_KIND_WEAVE) {
        moveKind = 0;
    }
    switch (moveKind) {
        case 6:
        case 7:
        case POKEMON_MOVE_KIND_HIGH_JUMP:
            nextState = AdvanceJumpMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_SLOWING:
            nextState = AdvanceSlowingMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_SWERVE:
            nextState = AdvanceSwerveMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_WARP:
            nextState = AdvanceFacingMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_WEAVE:
            nextState = AdvanceWeaveMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_ZIGZAG:
            nextState = AdvanceZigzagMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT:
            movesWhileTurning = TRUE;
            nextState = AdvanceGlideMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_SLOPE:
            movesWhileTurning = TRUE;
            nextState = AdvanceSlopeMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
            movesWhileTurning = TRUE;
            nextState = AdvanceRiseAndFallMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_HOVER:
            movesWhileTurning = TRUE;
            nextState = AdvanceHoverMove(move, speed);
            break;
        case 15:
        case 17:
        case POKEMON_MOVE_KIND_WEAVE_FLY:
        case 19:
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            movesWhileTurning = TRUE;
            nextState = AdvanceBobMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_STEADY_HEIGHT:
            movesWhileTurning = TRUE;
            nextState = AdvanceSteadyHeightMove(move, speed);
            break;
        case POKEMON_MOVE_KIND_PLAIN:
            nextState = AdvancePlainMove(move, speed);
            break;
        default:
            movesWhileTurning = TRUE;
            nextState = AdvanceWalkMove(move, speed);
            break;
    }
    // Turn gradually; the picture's direction changes only after a short hold.
    if (mSteersToTarget != 0 && mNearTarget == 0) {
        mTargetHeading = GetTargetHeading();
        s32 angle = ComputeTurnStep(mHeading, mTargetHeading, turnSpeed);
        angle = WrapRadians(angle + mHeading);
        mHeading = angle;
        if (mFacingHoldTimer == 0) {
            FaceHeading();
            mFacingHoldTimer = 3;
        }
        s32 facing = GetFacing();
        if (facing != GetPokemonHeadingQuadrant(angle)) {
            if (mFacingHoldTimer != 0) {
                mFacingHoldTimer = mFacingHoldTimer - 1;
            }
        } else {
            mFacingHoldTimer = 3;
        }
        if (mTargetHeading == mHeading) {
            mReachedTargetHeading = TRUE;
        } else {
            mReachedTargetHeading = FALSE;
            // A Pokemon that may not move while turning stands until the heading is reached.
            if (movesWhileTurning == 0 || mTurnInPlaceTimer != 0) {
                move->z = 0;
                move->x = move->z;
            }
        }
    }
    if (mTurnInPlaceTimer != 0) {
        mTurnInPlaceTimer = mTurnInPlaceTimer - 1;
    }
    if (nextState != 0 && mState == POKEMON_STATE_RUN_TO_VIEW_EDGE && distance < 0x1000) {
        u16 restState = mTargetHeight > 0 ? POKEMON_STATE_VIEW_EDGE_AIR_REST : POKEMON_STATE_VIEW_EDGE_GROUND_REST;
        nextState = restState;
    } else if (nextState != 0 && mKind == POKEMON_KIND_CAPTURE && GetNoInKind() == SPECIES_NO_BOOMANDA &&
               mNoActionTimer == 0 && mSpeciesTimerExpired != 0 && mFlying != 0) {
        mFlying = FALSE;
        nextState = POKEMON_STATE_DROP_SHAKE;
    }
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        if (mMoveKind != 36 && GetAnimation() == POKEMON_ANIM_STAND_ATTACK1) {
            move->z = 0;
            move->x = move->z;
        }
        if (nextState != 0) {
            StopRecordEffect();
        }
    }
    return nextState;
}

void Pokemon::ResetMoveState() {
    mMoveStarting = TRUE;
    mNearTarget = FALSE;
    mReachedTargetHeading = FALSE;
    mSteersToTarget = TRUE;
    mNeedsHeightToArrive = FALSE;
    mRetargetTimer = 1;
    mTurnInPlaceTimer = 0;
    mFacingHoldTimer = 0;
}

BOOL Pokemon::DecrementRetargetTimer() {
    BOOL due = FALSE;
    if (mMoveStarting != 0) {
        due = TRUE;
    }
    if (mRetargetTimer > 0) {
        mRetargetTimer--;
        if (mRetargetTimer == 0) {
            due = TRUE;
        }
    }
    return due;
}

void Pokemon::SetMoveAttackAnim() {
    switch (GetAnimation()) {
        case POKEMON_ANIM_STAND_ATTACK1:
            SetAnimation(POKEMON_ANIM_ATTACK1);
            break;
        case POKEMON_ANIM_ATTACK1:
            if (mMoveKind == 36 && mStandAttack1Desc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
            }
            break;
        default:
            if (mStandAttack1Desc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
            } else {
                SetAnimation(POKEMON_ANIM_ATTACK1);
            }
            break;
    }
}

// In the move attack state with animation 3, starts the move effect at the set call count.
void Pokemon::UpdateMoveEffect() {
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        if (GetAnimation() == POKEMON_ANIM_ATTACK1 &&
            mMoveEffectFrames == mRecord->mAttackParams->mEffectDelayFrameCount) {
            if (IsEffectAlive(&mRecordEffect) == FALSE || IsEffectTimerZero(&mRecordEffect) == FALSE) {
                SpawnRecordEffect(&mRecordEffect, GetFacing(), 0, 0);
            }
        }
        mMoveEffectFrames++;
    }
}

// One frame of moving to the target; returns a rest state once there or stopped by a wall, else zero.
u16 Pokemon::AdvanceWalkMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
        }
        mMoveStarting = FALSE;
        switch (mState) {
            case POKEMON_STATE_MOVE_ATTACK:
                SetMoveAttackAnim();
                break;
            case POKEMON_STATE_CHASE:
            case POKEMON_STATE_RUN_PAST:
            case POKEMON_STATE_RETREAT:
            case POKEMON_STATE_RETURN_HOME:
            case POKEMON_STATE_OUT_AND_BACK:
                break;
            default:
                switch (mMoveKind) {
                    case POKEMON_MOVE_KIND_ABILITY_ANIM:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                    case 36:
                        if (mKind == POKEMON_KIND_CAPTURE) {
                            SetAnimation(POKEMON_ANIM_FLY);
                        }
                        break;
                    default:
                        SetAnimation(POKEMON_ANIM_WALK);
                        break;
                }
                break;
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    if (mAnim.IsAnimEnding(mData)) {
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
            mMoveEffectFrames = 0;
        }
    }
    UpdateMoveEffect();
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else if (distance < speed * 60) {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        // Near the target but facing well away from it, it stands still while it turns.
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mHitWall) {
        nextState = GetRestState();
    }
    return nextState;
}

// Hops one frame toward the target; returns a rest state once it has arrived or hit a wall.
u16 Pokemon::AdvanceJumpMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(POKEMON_ANIM_WALK);
        mTargetHeading = GetTargetHeading();
        if (GetPosition()->y <= 0) {
            mVelocityY = GetJumpVelocity();
            // One kind of move now and then jumps twice as high.
            if (mMoveKind == POKEMON_MOVE_KIND_HIGH_JUMP) {
                if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
                    if (MapRandomBelow(100) < GetIdleActionChance()) {
                        mVelocityY <<= 1;
                    }
                }
            }
        }
    } else if (GetAnimation() == POKEMON_ANIM_WALK) {
        mVelocityY += mBaseFallAccel;
        move->y = mVelocityY;
        AddHeadingStep(move, speed, mHeading);
        if (distance < 0x1000) {
            mNearTarget = TRUE;
        }
        // A party Pokemon slows as it closes in, so it does not overshoot.
        if (mKind == POKEMON_KIND_FOLLOWER && mNearTarget != 0) {
            if (distance > 0x1000) {
                distance = 0x1000;
            }
            move->x = move->x * distance >> 12;
            move->z = move->z * distance >> 12;
        }
        if (move->y + GetPosition()->y < 0) {
            move->y = -GetPosition()->y;
            mRetargetTimer = mRecord->mLandingRetargetTime;
            if (mRetargetTimer > 1) {
                SetAnimation(POKEMON_ANIM_STAND);
            } else {
                mRetargetTimer = 1;
            }
            if (mNearTarget != 0) {
                nextState = GetRestState();
            }
            if (nextState == 0 && mHitWall != 0) {
                nextState = GetRestState();
            }
        }
    }
    return nextState;
}

// Starts at run speed and slows to the given speed; returns a rest state when the move is over.
u16 Pokemon::AdvanceSlowingMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 currentSpeed;
    if (DecrementRetargetTimer()) {
        mMoveStarting = FALSE;
        mMoveValues[0] = GetRunSpeed();
        mMoveValues[1] = mMoveValues[0] / 30;
        mTargetHeading = GetTargetHeading();
        if (mState == POKEMON_STATE_CHASE) {
            SetAnimation(POKEMON_ANIM_WALK);
        }
    } else {
        if (distance < speed * 2) {
            mNearTarget = TRUE;
        }
        currentSpeed = mMoveValues[0];
        if (currentSpeed < speed) {
            currentSpeed = speed;
            if (mNearTarget != 0) {
                nextState = GetRestState();
            } else if (MapRandomBelow(10) == 0) {
                mRetargetTimer = 1;
            }
        } else {
            mMoveValues[0] = currentSpeed - mMoveValues[1];
        }
        AddHeadingStep(move, currentSpeed, mHeading);
        if (mKind == POKEMON_KIND_FOLLOWER && mNearTarget != 0) {
            if (distance > 0x1000) {
                distance = 0x1000;
            }
            move->x = move->x * distance >> 12;
            move->z = move->z * distance >> 12;
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Throws the heading off to a random side at each retarget.
u16 Pokemon::AdvanceSwerveMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 heading;
    mVelocityY = 0x200;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (mState != POKEMON_STATE_RUN_AHEAD && GetAnimation() != POKEMON_ANIM_FLY) {
            if (mStandFlyDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_FLY);
            }
        }
        mRetargetTimer = MapRandomBelow(60) + 30;
        mTargetHeading = GetTargetHeading();
        heading = mHeading;
        mHeading = WrapRadians(heading + MapRandomSigned(2) * RADIANS_QUARTER_TURN);
        if (mState == POKEMON_STATE_CHASE) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < 0x1000) {
        if (distance < speed * 2) {
            move->z = 0;
            move->x = move->z;
        }
        move->y = -mVelocityY;
        if (move->y + GetPosition()->y <= 0) {
            move->y = -GetPosition()->y;
            nextState = POKEMON_STATE_GROUND_REST;
        }
    } else if (GetPosition()->y < mTargetHeight) {
        move->y = mVelocityY;
    } else if (GetPosition()->y > mTargetHeight) {
        move->y = -mVelocityY;
    } else {
        move->y = 0;
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Only faces the target; returns the warp state until near.
u16 Pokemon::AdvanceFacingMove(Vec3 *move, s32 speed) {
    mHeading = GetTargetHeading();
    FaceHeading();
    if (GetTargetDistance() < speed * 2) {
        return GetRestState();
    }
    return POKEMON_STATE_WARP;
}

u16 Pokemon::AdvanceWeaveMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 heading;
    s32 value;
    s32 sine;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(POKEMON_ANIM_WALK);
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
        mMoveValues[0] = nextState;
    }
    heading = mHeading;
    if (distance < speed * 20) {
        AddHeadingStep(move, speed, heading);
        if (distance < speed * 2) {
            nextState = GetRestState();
        }
    } else {
        value = 0;
        if (mRetargetTimer >= 15 && mRetargetTimer < 45) {
            value = 1;
        }
        mMoveValues[0] += value ? 107 : -107;
        value = mMoveValues[0];
        sine = LookupSin(value);
        AddHeadingStep(move, speed, WrapRadians(heading + sine));
        if (distance < speed * 16) {
            nextState = GetRestState();
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// One frame of walking in zigzags to the target; returns a rest state once there or stopped, else zero.
u16 Pokemon::AdvanceZigzagMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveValues[1] = nextState;
            mMoveValues[0] = RADIANS_EIGHTH_TURN;
        }
        mMoveStarting = FALSE;
        mSteersToTarget = FALSE;
        SetAnimation(POKEMON_ANIM_WALK);
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    // Each leg has a fixed length, after which the slant flips to the other side.
    if (mMoveValues[1] > 0x4000) {
        if (mNearTarget) {
            nextState = GetRestState();
        } else {
            mMoveValues[0] = -mMoveValues[0];
            mMoveValues[1] = 0;
        }
    }
    if (nextState == 0) {
        mMoveValues[1] += speed;
        if (distance < speed * 25 && (mKind == POKEMON_KIND_FOLLOWER || mState == POKEMON_STATE_MOVE_TO_POINT)) {
            mHeading = mTargetHeading;
            FaceHeading();
            AddHeadingStep(move, speed, mHeading);
            if (distance < speed * 4) {
                mNearTarget = TRUE;
                nextState = GetRestState();
            }
        } else {
            mHeading = WrapRadians(mTargetHeading + mMoveValues[0]);
            FaceHeading();
            AddHeadingStep(move, speed, mHeading);
            if (distance < speed * 8) {
                mNearTarget = TRUE;
            }
        }
        if (nextState == 0 && mHitWall) {
            nextState = GetRestState();
        }
    }
    return nextState;
}

// Height and ground distance run out together.
u16 Pokemon::AdvanceGlideMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    s32 unused;
    mTargetHeading = GetTargetHeading();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = FALSE;
            if (mState == POKEMON_STATE_CHASE) {
                mTargetHeight = 0;
            } else {
                u32 roll = MapRandomBelow(100);
                if (roll < GetHeightChangeChance() || mTargetHeight == 0) {
                    if (mMoveKind == POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT) {
                        mTargetHeight = GetRandomHeight();
                    } else {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                }
            }
            if (mState == POKEMON_STATE_MOVE_ATTACK) {
                SetMoveAttackAnim();
            } else if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            }
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (mAnim.IsAnimEnding(mData)) {
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
            mMoveEffectFrames = 0;
        } else if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    UpdateMoveEffect();
    frames = FX_DivS32(distance, speed);
    if (frames < 1) {
        frames = 1;
    }
    mVelocityY = FX_DivS32(mTargetHeight - GetPosition()->y, frames);
    s32 velocity = mVelocityY;
    if ((velocity < 0 ? -velocity : velocity) > speed) {
        mVelocityY = velocity > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 || (mTargetHeight - GetPosition()->y < 0
                                 ? -(mTargetHeight - GetPosition()->y)
                                 : mTargetHeight - GetPosition()->y) < (move->y < 0 ? -move->y : move->y) * 2) {
            nextState = mTargetHeight > 0 ? POKEMON_STATE_AIR_REST : POKEMON_STATE_GROUND_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Height step set at each retarget, climbs in half the time; a target of 0 recomputes each call.
u16 Pokemon::AdvanceSlopeMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    u32 roll;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = nextState;
            if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc != 0) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                }
            }
            mTargetHeading = GetTargetHeading();
            switch (mState) {
                case POKEMON_STATE_RUN_TO_VIEW_EDGE:
                    mTargetHeight = GetRandomHeight();
                    break;
                case POKEMON_STATE_CHASE:
                    mTargetHeight = 0;
                    break;
                case POKEMON_STATE_CARRY_AWAY:
                case POKEMON_STATE_DELIVER:
                    break;
                default:
                    roll = MapRandomBelow(100);
                    if (roll < GetHeightChangeChance() || mTargetHeight == 0) {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                    break;
            }
            mVelocityY = mTargetHeight - GetPosition()->y;
            frames = distance / speed;
            if (mVelocityY > 0) {
                frames = frames / 2;
            }
            if (frames < 1) {
                frames = 1;
            }
            mVelocityY = mVelocityY / frames;
            if (ABS(mVelocityY) > speed) {
                mVelocityY = mVelocityY > 0 ? speed : -speed;
            }
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (mTargetHeight == 0) {
        frames = distance / speed;
        if (frames < 1) {
            frames = 1;
        }
        mVelocityY = (mTargetHeight - GetPosition()->y) / frames;
        if (ABS(mVelocityY) > speed) {
            mVelocityY = mVelocityY > 0 ? speed : -speed;
        }
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    } else if (move->y > 0) {
        SetAnimation(POKEMON_ANIM_HOVER);
    } else {
        SetAnimation(POKEMON_ANIM_FLY);
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 || ABS(mTargetHeight - GetPosition()->y) < ABS(move->y) * 2) {
            nextState = mTargetHeight > 0 ? POKEMON_STATE_AIR_REST : POKEMON_STATE_GROUND_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Climbs to a picked height, then comes down to the ground.
s32 Pokemon::AdvanceRiseAndFallMove(Vec3 *move, s32 speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 value;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = FALSE;
            if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc != 0) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            }
            mTargetHeading = GetTargetHeading();
            mTargetHeight = GetRandomHeight();
            value = distance / speed;
            if (value < 1) {
                value = 1;
            }
            mVelocityY = ((mTargetHeight - GetPosition()->y) / value) << 1;
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    if (mTargetHeight > 0) {
        if (GetPosition()->y >= mTargetHeight) {
            mTargetHeight = 0;
        }
    }
    if (mTargetHeight == 0) {
        value = distance / speed;
        if (value < 1) {
            value = 1;
        }
        mVelocityY = -GetPosition()->y / value;
    }
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    value = move->y;
    if (value > 0 && value + GetPosition()->y > mTargetHeight) {
        move->y = mTargetHeight - GetPosition()->y;
    } else if (value < 0 && move->y + GetPosition()->y < mTargetHeight) {
        move->y = mTargetHeight - GetPosition()->y;
    }
    if (distance < speed * 2) {
        nextState = POKEMON_STATE_GROUND_REST;
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Follows the target height and ends in the air rest state.
s32 Pokemon::AdvanceHoverMove(Vec3 *move, s32 speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (GetAnimation() != POKEMON_ANIM_FLY) {
            if (mStandFlyDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_FLY);
            }
        }
        mTargetHeading = GetTargetHeading();
        switch (mState) {
            case POKEMON_STATE_CHASE:
            case POKEMON_STATE_LANDING:
            case POKEMON_STATE_RUN_TO_PLAYER:
            case POKEMON_STATE_RISE_AWAY:
                mNeedsHeightToArrive = TRUE;
                mTargetHeight = 0;
                break;
            default:
                mTargetHeight = GetRandomHeight();
                break;
        }
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    frames = distance / speed;
    if (frames < 1) {
        frames = 1;
    }
    mVelocityY = (mTargetHeight - GetPosition()->y) / frames;
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    speed <<= 1;
    if (distance < speed) {
        move->z = 0;
        move->x = move->z;
        if (mNeedsHeightToArrive != 0) {
            if (ABS(GetPosition()->y - mTargetHeight) < speed) {
                nextState = POKEMON_STATE_AIR_REST;
            }
        } else {
            nextState = POKEMON_STATE_AIR_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Flies a Pokemon toward its target, bobbing; returns a next state on arrival or at a wall.
s32 Pokemon::AdvanceBobMove(Vec3 *move, s32 speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 bobOffset;
    s32 value;
    s32 sine;
    s32 heading;
    // When a new target is due, pick a height and the climb rate to reach it on the way.
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = FALSE;
            mBobAngle = 0;
            mMoveValues[0] = 0;
        }
        if (mState != POKEMON_STATE_RUN_PAST && GetAnimation() != POKEMON_ANIM_FLY) {
            if (mStandFlyDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_FLY);
            }
        }
        mTargetHeading = GetTargetHeading();
        value = distance / speed;
        if (mState == POKEMON_STATE_CHASE) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
        mVelocityY = (mTargetHeight - GetPosition()->y) / value;
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    bobOffset = NextBobOffset(speed);
    // Two move kinds swerve from side to side.
    switch (mMoveKind) {
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
            value = (mMoveValues[0] & 32) ? RADIANS_EIGHTH_TURN : -RADIANS_EIGHTH_TURN;
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            sine = LookupSin(value);
            AddHeadingStep(move, speed, heading + sine);
            break;
        case POKEMON_MOVE_KIND_WEAVE_FLY:
            value = FROM_FIXED12(SIN_OF_ANGLE((mMoveValues[0] << 10) & 0xffff) * RADIANS_EIGHTH_TURN);
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            sine = LookupSin(value);
            AddHeadingStep(move, speed, heading + sine);
            break;
        case 15:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case 17:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
        default:
            move->y = mVelocityY + bobOffset;
            AddHeadingStep(move, speed, mHeading);
            break;
    }
    // Do not rise above the chosen height or sink below the ground.
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < 0) {
            move->y = 0;
        }
    }
    if (distance < speed * 2 || mHitWall != 0) {
        if (mKind == POKEMON_KIND_ASSIST) {
            nextState = 99;
        } else if (GetMaxRestTime() > 0) {
            nextState = POKEMON_STATE_AIR_REST;
        } else {
            nextState = POKEMON_STATE_DECIDE;
        }
    } else if (distance < speed * 60) {
        // Close but badly aimed: turn on the spot.
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Size and speed of the bob depend on the move kind; kind 37 draws a new random size each cycle.
s32 Pokemon::NextBobOffset(s32 speed) {
    s32 offset;
    s32 quarter;

    switch (mMoveKind) {
        case 19:
            offset = FROM_FIXED12((speed >> 2) * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x200;
            return offset;
        case 15:
        case 17:
            offset = FROM_FIXED12(speed * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x800;
            return offset;
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            if ((mBobAngle & 0xffff) == 0) {
                quarter = speed >> 2;
                mBobHeight = quarter + MapRandomBelow(quarter);
            }
            offset = FROM_FIXED12(mBobHeight * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x400;
            return offset;
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
            break;
    }
    offset = FROM_FIXED12((speed >> 2) * SIN_OF_ANGLE(mBobAngle & 0xffff));
    mBobAngle += 0x200;
    return offset;
}

// Height goes to the target height at a step recomputed at each retarget.
u16 Pokemon::AdvanceSteadyHeightMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = FALSE;
        }
        switch (mState) {
            case POKEMON_STATE_CHASE:
                mTargetHeight = 0;
                break;
            case POKEMON_STATE_MOVE_ATTACK:
                mTargetHeight = GetRandomHeight();
                break;
            case POKEMON_STATE_MOVE_TO_POINT:
                break;
            default:
                switch (GetCharacterId()) {
                    case SPECIES_LIZAADON_A:
                        mTargetHeight = GetRandomHeight();
                        break;
                    case 6:
                        mTargetHeight = 0;
                        break;
                    case SPECIES_BOOMANDA:
                        if (mFlying) {
                            mTargetHeight = GetRandomHeight();
                        } else {
                            mTargetHeight = 0;
                        }
                        break;
                    default:
                        if (distance >= 0xa000) {
                            mTargetHeight = GetRandomHeight();
                        } else {
                            mTargetHeight = 0;
                        }
                        break;
                }
                break;
        }
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
        } else {
            if (mTargetHeight > 0 || GetPosition()->y > 0) {
                if (GetAnimation() != POKEMON_ANIM_FLY) {
                    if (mStandFlyDesc) {
                        SetAnimation(POKEMON_ANIM_STAND_FLY);
                    } else {
                        SetAnimation(POKEMON_ANIM_FLY);
                    }
                }
            } else {
                if (GetAnimation() == POKEMON_ANIM_FLY) {
                    if (mFlyStandDesc) {
                        SetAnimation(POKEMON_ANIM_FLY_STAND);
                    } else {
                        SetAnimation(POKEMON_ANIM_WALK);
                    }
                } else {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
        }
        s32 climbRate;
        if (mTargetHeight - GetPosition()->y < 0) {
            climbRate = -(mTargetHeight - GetPosition()->y);
        } else {
            climbRate = mTargetHeight - GetPosition()->y;
        }
        climbRate = climbRate / 60;
        if (climbRate < 68) {
            climbRate = 68;
        }
        mMoveValues[0] = climbRate;
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 300;
    }
    if (mAnim.IsAnimEnding(mData)) {
        mMoveEffectFrames = 0;
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
        } else {
            switch (GetAnimation()) {
                case POKEMON_ANIM_STAND_FLY:
                    SetAnimation(POKEMON_ANIM_FLY);
                    break;
                case POKEMON_ANIM_FLY_STAND:
                    SetAnimation(POKEMON_ANIM_WALK);
                    break;
            }
        }
    }
    UpdateMoveEffect();
    if (GetPosition()->y < mTargetHeight) {
        move->y = mMoveValues[0];
    }
    if (GetPosition()->y > mTargetHeight) {
        move->y = -mMoveValues[0];
    }
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = mTargetHeight - GetPosition()->y;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < 0) {
            move->y = -GetPosition()->y;
        }
    }
    if (mTargetHeight == 0) {
        if (GetPosition()->y == 0) {
            SetAnimation(POKEMON_ANIM_WALK);
        }
    }
    if (mState != POKEMON_STATE_MOVE_TO_POINT) {
        s32 animation = GetAnimation();
        if (animation == POKEMON_ANIM_ATTACK1 || animation == POKEMON_ANIM_FLY) {
            speed = GetRunSpeed();
        }
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        move->x = move->z = 0;
        if (mTargetHeight == GetPosition()->y) {
            s32 arriveAnimation = GetAnimation();
            if (arriveAnimation != POKEMON_ANIM_FLY_STAND && arriveAnimation != POKEMON_ANIM_STAND_FLY) {
                nextState = GetRestState();
            }
        }
    } else if (distance < speed * 60) {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->x = move->z = 0;
        }
    }
    if (nextState == 0 && mHitWall) {
        nextState = GetRestState();
    }
    return nextState;
}

u16 Pokemon::AdvancePlainMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = FALSE;
        if (mState == POKEMON_STATE_RETREAT) {
            mSteersToTarget = FALSE;
        } else {
            SetAnimation(POKEMON_ANIM_WALK);
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// State handler for moving: turns to the target, moves, then picks the next state.
void Pokemon::AdvanceMoveState(Vec3 *move) {
    BOOL blocked;
    int nextState;
    int value;
    s32 sine;
    s32 probeX;
    s32 cosine;
    int speed;
    Vec3 position;
    Vec3 probe;
    UpdateOvershootTargetAndClearCount();
    switch (mStep) {
        case 0:
            mHeading = GetFacingHeading(GetFacing());
            mTurnOnly = FALSE;
            if (mState != POKEMON_STATE_MOVE_TO_POINT) {
                if (mKind == POKEMON_KIND_FOLLOWER) {
                    if (gModeMgr->IsDraggingOrHelping()) {
                        Map *view = mAccessMap;
                        if (IsBoxInMapView(view, GetPosition(), -32, -32)) {
                            SetState(POKEMON_STATE_GROUND_REST);
                            return;
                        }
                    }
                }
                if (mTargetSet == 0 && mKind != POKEMON_KIND_FOLLOWER) {
                    PickMoveTarget(this);
                }
            }
            if (mState == POKEMON_STATE_MOVE_ATTACK) {
                SpawnOverheadEffect();
                PlaySpeciesStreamSound();
                StopRecordEffect();
            }
            mTargetSet = FALSE;
            mStep = ShouldTurnFirst() ? 2 : 10;
            if (mTurnOnly != 0) {
                mStep = 20;
            }
            if (mMoveKind == POKEMON_MOVE_KIND_HIDE_WHILE_MOVING) {
                if (mHidesWhileMoving != 0) {
                    if (mStandWalkDesc != 0) {
                        if (GetAnimation() == POKEMON_ANIM_STAND) {
                            SetAnimation(POKEMON_ANIM_STAND_WALK);
                            mStep = 1;
                        }
                    }
                    SetCollisionEnabled(FALSE);
                    SpawnEffect9b();
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POP01));
                }
            } else if (mFlying != 0) {
                if (mStandFlyDesc != 0 && GetAnimation() != POKEMON_ANIM_FLY) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                    mStep = 1;
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            } else {
                if (mStandWalkDesc != 0 && GetAnimation() != POKEMON_ANIM_WALK) {
                    SetAnimation(POKEMON_ANIM_STAND_WALK);
                    mStep = 1;
                } else {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
            ResetMoveState();
            break;
        case 1:
            if (mHidesWhileMoving == 0) {
                TurnTowardTarget();
            }
            if (mAnim.IsAnimEnding(mData)) {
                if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
                    SetAnimation(POKEMON_ANIM_FLY);
                } else if (GetAnimation() == POKEMON_ANIM_STAND_ABILITY) {
                    SetAnimation(POKEMON_ANIM_ABILITY);
                } else if (GetAnimation() != POKEMON_ANIM_ABILITY) {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
                if (mHidesWhileMoving != 0) {
                    mHidden = TRUE;
                    if (ShouldTurnFirst()) {
                        mHeading = GetTargetHeading();
                        FaceHeading();
                    }
                    mStep = 10;
                } else {
                    mStep = ShouldTurnFirst() ? 2 : 10;
                }
                if (mTurnOnly != 0) {
                    mStep = 20;
                }
            }
            break;
        case 2:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (value < 0) {
                value = -value;
            }
            if (value < 0x648) {
                mStep = 10;
            }
            break;
        case 10:
            if (mKind == POKEMON_KIND_FIELD && mFlying == 0) {

                int heading;
                int angle;
                int k;
                s32 spread;
                heading = mHeading;
                position = *GetPosition();
                spread = -RADIANS_QUARTER_TURN;
                blocked = FALSE;
                k = 0;
                for (; k < 5; k++) {
                    angle = WrapRadians(heading + spread);
                    spread += RADIANS_EIGHTH_TURN;
                    sine = LookupSin(angle);
                    probeX = position.x + (-sine << 1);
                    cosine = LookupCos(angle);
                    SetVec(&probe, probeX, position.y, position.z + (-cosine << 1));
                    if (IsBlockedPosition(&probe)) {
                        blocked = TRUE;
                        break;
                    }
                }
                if (blocked != 0) {
                    mTurnHeading = GetTargetHeading();
                    value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
                    if (value < 0) {
                        value = -value;
                    }
                    if (value > 0) {
                        TurnTowardHeading(mTurnHeading);
                        break;
                    }
                }
            }
            mStep = 11;
        case 11:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                s32 x = mFollowPoint.x;
                s32 y = mFollowPoint.y;
                s32 z = mFollowPoint.z;
                mTarget.x = x;
                mTarget.y = y;
                mTarget.z = z;
            }
            if (mState == POKEMON_STATE_MOVE_TO_POINT) {
                speed = mMoveToSpeed;
            } else if (mRunning != 0) {
                speed = GetRunSpeed();
            } else {
                speed = GetWalkSpeed();
            }
            if (speed > 0) {
                nextState = AdvanceMove(move, speed);
                if (nextState == 0) {
                    break;
                }
                if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
                    StopActionEffect(this);
                }
                switch (mState) {
                    case POKEMON_STATE_RANDOM_TARGET_MOVE:
                        switch (nextState) {
                            case POKEMON_STATE_GROUND_REST:
                            case POKEMON_STATE_AIR_REST:
                                nextState = POKEMON_STATE_DECIDE;
                                break;
                        }
                        break;
                    case POKEMON_STATE_MOVE_ATTACK:
                        value = GetNoActionTime();
                        if (mNoActionTimer < value) {
                            mNoActionTimer = value;
                        }
                        break;
                    case POKEMON_STATE_MOVE_TO_POINT:
                        nextState = POKEMON_STATE_DECIDE;
                        break;
                }
                if (mFollowPointPicked != 0) {
                    mUnk_664 = TRUE;
                }
                SetState(nextState);
            } else {
                if (mFollowPointPicked != 0) {
                    mUnk_664 = TRUE;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 20:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (value < 0) {
                value = -value;
            }
            if (value == 0) {
                SetState((u16) GetRestState());
            }
            break;
    }
    if (mSpawnsEffect7a != 0) {
        if ((mUpdateFrames & 0x1f) == 0) {
            SpawnEffect7a();
        }
    }
    if (mFlying == 0) {
        if (mMoveKind != 6 && mMoveKind != 7 && mMoveKind != POKEMON_MOVE_KIND_HIGH_JUMP) {
            ApplyFall(move);
        }
    }
}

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
