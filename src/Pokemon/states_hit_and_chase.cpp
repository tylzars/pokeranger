#include "Pokemon/states_hit_and_chase.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/footstep_and_pair_effects.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/capture_blocked_clear.h"
#include "Effect/effect_handle.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Math/map_random.h"
#include "Math/wrap_radians.h"
#include "Sound/stream_and_waza_sound.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/sized_effect_14e.h"
#include "Character/character_mgr.h"
#include "Pokemon/condition2_effect.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/effect_152_set.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/focus_position.h"
#include "Map/map_screen_position.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/state_set.h"
#include "Player/player_position.h"
#include "Math/vector_arithmetic.h"
#include "fixed_arctangent.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Swaps between two facings while falling; ends after mStateValue frames, never when that is 0.
void Pokemon::UpdateState64(Vec3 *move) {
    s32 facing;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 oldFacing = GetFacing();
                mStateTimer = 30;
                if (oldFacing == POKEMON_FACING_DOWN_LEFT) {
                    facing = POKEMON_FACING_DOWN_RIGHT;
                } else {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffect152(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

void Pokemon::UpdateState65(Vec3 *move) {
    ClearCaptureBlockedFlag();
}

void Pokemon::UpdateConditionWaitState(Vec3 *move) {
    if (mStep == 0) {
        ClearCaptureBlockedFlag();
        SetAnimation(POKEMON_ANIM_STAND);
        ApplyFall(move);
        if ((mPokemonFlags & POKEMON_FLAG_CONDITION2) == 0) {
            SetState(POKEMON_STATE_DECIDE);
        }
    }
}

// Floats inside an effect for a set time, bobbing for most species, then lets go of it and falls.
void Pokemon::UpdateFloatState(Vec3 *move) {
    Vec3 effectPos;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = 20;
            mLineLoopCount = 0;
            EffectHandleResult startHandle = SpawnSizedEffectPart(0);
            mStateEffect = startHandle;
            SetEffectUniformScale(&mStateEffect, mStateExtraValue);
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                EffectHandleResult partHandle = SpawnSizedEffectPart(1);
                mStateEffect = partHandle;
                SetEffectUniformScale(&mStateEffect, mStateExtraValue);
                mStateTimer = mStateValue;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer != 0) {
                if (ShouldSkipHop() == FALSE) {
                    // The line loop count serves as the bob's angle here.
                    move->y += SIN_OF_ANGLE(mLineLoopCount & 0xffff) / 32;
                    mLineLoopCount += 0x222;
                    if (move->y < 0) {
                        if (move->y + GetPosition()->y < 0) {
                            move->y = 0;
                        }
                    }
                    if (move->y > 0) {
                        if (move->y + GetPosition()->y > 0x1000) {
                            move->y = 0;
                        }
                    }
                }
                SetVec(&effectPos, 0, mBodyOffsetY, 1);
                if (IsEffectAlive(&mStateEffect) != FALSE) {
                    PlaceFollowEffect(&mStateEffect, &effectPos);
                }
            } else {
                StopEffects();
                EffectHandleResult endHandle = SpawnSizedEffectPart(2);
                mStateEffect = endHandle;
                SetEffectUniformScale(&mStateEffect, mStateExtraValue);
                mStateTimer = 20;
                mStep = 3;
            }
            break;
        case 3:
            if (mStateTimer == 0) {
                ResetActionFields();
                mStep = 4;
            }
            break;
        case 4:
            ApplyFall(move);
            if (GetPosition()->y <= 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Slides back with a fading hit velocity, hopping and spinning, then recovers.
void Pokemon::UpdateKnockbackState(Vec3 *move) {
    u32 facing = mFacing;
    Vec3 velocity;
    Vec3 scaled;
    Vec3 copy;
    velocity.x = mHitVelocity.x;
    velocity.y = mHitVelocity.y;
    velocity.z = mHitVelocity.z;
    copy = velocity;
    scaled = *ScaleVec(&copy, 0xf31);
    CopyVec(&velocity, &scaled);
    CopyVec(&mHitVelocity, &velocity);
    AddToVec(move, velocity);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = mStateValue / 2;
            // One that skips the hop only spins while it slides.
            if (ShouldSkipHop() != FALSE) {
                mStep = 10;
                break;
            }
            mVelocityY = 0x200;
            mFallAccel = ComputeFallAccel(0x800);
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_FLYING_PEN02));
            mStep = 1;
            break;
        case 1:
            move->y = move->y + mVelocityY;
            if (mStateTimer == 0) {
                mFallAccel = ComputeFallAccel(0x800);
                mStep = 2;
            }
            if ((mUpdateFrames & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            break;
        case 2:
            if (mVelocityY < 0) {
                mFallAccel = ComputeFallAccel(75);
                mStep = 3;
            }
        case 3:
            if (GetPosition()->y > 0) {
                ApplyFall(move);
            } else {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 0xf) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            break;
        case 100:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    SetFacing(facing);
    mHeading = GetFacingHeading(facing);
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

void Pokemon::UpdatePausedState(Vec3 *move) {
    Vec3 *worldPos;
    Map *map;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetSizedEffect14e(TRUE);
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                if (HasFreeWazaPlayer(gWazaSound) != FALSE) {
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_FREEZE_PEN03));
                }
                worldPos = GetShapePosition();
                map = gMapMgr->mCurrentMap;
                if (map != NULL && map->mCaptureLine != NULL) {
                    SpawnCyanLineParticles(map->mCaptureLine, worldPos);
                }
                mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                SetSizedEffect14e(FALSE);
                mState69HitIgnoreTimer = 60;
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Slides away spinning, then drifts in small circles with a slower spin before deciding again.
void Pokemon::UpdatePushSpinState(Vec3 *move) {
    u32 facing;
    s32 value;
    ApplyFall(move);
    facing = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = 3;
            mStep = 1;
        case 1:
            AddToVec(move, mHitVelocity);
            if (mStateTimer == 0) {
                mTurnHeading = MapRandomSigned(RADIANS_HALF_TURN);
                mStateTimer = 120;
                mStep = 2;
            }
            if ((mStateTimer & 1) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            SetFacing(facing);
            return;
        case 2:
            if ((mStateTimer & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            SetFacing(facing);
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            mTurnHeading += 0x1ac;
            mTurnHeading = WrapRadians(mTurnHeading);
            value = LookupSin(mTurnHeading);
            move->x += value >> 5;
            move->z += LookupCos(mTurnHeading) >> 5;
            return;
    }
}

void Pokemon::UpdateHitBounceState(Vec3 *move) {
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = mStateValue;
            mStep = 1;
            mVelocityY = 0;
            mFallAccel = mBaseFallAccel;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    if (GetNoInKind() != SPECIES_NO_GYARADOS_F && (s32) mStateTimer >= 8 && (mUpdateFrames & 7) == 0) {
        move->y += 0x800;
    }
    if ((mUpdateFrames & 0x1f) == 0) {
        SpawnCondition2Effect();
    }
}

// Spins through the facings all along; the hit velocity pushes it only during the first of two waits.
void Pokemon::UpdateState72(Vec3 *move) {
    u32 facing;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = 15;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mStateTimer = 60;
                mStep = 2;
            } else {
                move->x = mHitVelocity.x;
                move->z = mHitVelocity.z;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    facing = mFacing;
    if ((mUpdateFrames & 1) == 0) {
        facing++;
        if (facing >= 4) {
            facing = POKEMON_FACING_DOWN_LEFT;
        }
    }
    SetFacing(facing);
}

void Pokemon::UpdateLookAroundState(Vec3 *move) {
    s32 facing;
    ApplyFall(move);
    facing = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SpawnEffect79();
            if (facing == POKEMON_FACING_UP_LEFT) {
                facing = POKEMON_FACING_DOWN_LEFT;
            }
            if (facing == POKEMON_FACING_UP_RIGHT) {
                facing = POKEMON_FACING_DOWN_RIGHT;
            }
            SetFacing(facing);
            SetAnimation(POKEMON_ANIM_STAND);
            mStateTimer = 60;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    if ((mUpdateFrames & 0xf) == 0) {
        SetFacing(facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT);
    }
}

// Turns from side to side in place, hovering for most species, and is nudged back from the screen edges.
void Pokemon::UpdateHeldState(Vec3 *move) {
    Vec3 focus;
    Vec3 focusOut;
    s32 value;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
        case 10:
            if (mStateTimer == 0) {
                s32 oldFacing = GetFacing();
                mStateTimer = 30;
                if (oldFacing == POKEMON_FACING_DOWN_LEFT) {
                    value = POKEMON_FACING_DOWN_RIGHT;
                } else {
                    value = POKEMON_FACING_DOWN_LEFT;
                }
                SetFacing(value);
                mHeading = GetFacingHeading(value);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            // The countdown that ends this state runs only in the second phase.
            if ((s32) mStep >= 10) {
                if (mStateCounter != 0) {
                    mStateCounter--;
                    if (mStateCounter == 0) {
                        mVelocityY = 0;
                        SetEffect152(FALSE);
                        if (GetPosition()->y > 0) {
                            mStep = 20;
                        } else {
                            SetState(POKEMON_STATE_DECIDE);
                        }
                    }
                }
            }
            value = GetNoInKind();
            if (value != SPECIES_NO_DIGDA && value != SPECIES_NO_DAGTRIO) {
                if (GetPosition()->y < 0x2800) {
                    move->y = move->y + 0x800;
                }
            }
            ScreenPoint screenPos = GetMapScreenPosition(&mAccessMap, GetPosition());
            if (screenPos.mX < 32 || screenPos.mX > 224 || screenPos.mY < 52 || screenPos.mY > 160) {
                focusOut = GetFocusPosition(this);
                focus = focusOut;
                AddHeadingStep(move, 1000, GetPointHeading(&focus));
            }
            break;
        case 20:
            mVelocityY += mBaseFallAccel;
            move->y = mVelocityY;
            if (move->y + GetPosition()->y < 0) {
                move->y = -GetPosition()->y;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Runs a chase: a short wind-up, then a run at the player or the line.
void Pokemon::UpdateChaseState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 selfPos;
    Vec3 goalPos;
    BOOL outsideHomeArea = FALSE;
    Vec3 *playerPos;
    Vec3 *goal;
    s32 value;
    s32 moveResult;
    // Keep facing the target during the wind-up.
    if ((s32) mStep > 0 && (s32) mStep < 10) {
        if (mKind == POKEMON_KIND_FIELD) {
            TurnTowardPlayer();
        } else {
            if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            }
            TurnTowardTarget();
        }
    }
    switch (mStep) {
        case 0:
            mStateCounter = 0;
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            ResetMoveState();
            // The wind-up animation depends on how the Pokemon moves.
            switch (mMoveKind) {
                case 15:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStateTimer = 60;
                        mStep = 1;
                    }
                    break;
                case 3:
                case POKEMON_MOVE_KIND_SLOWING:
                case 38:
                    if (mChaseEndsInEffect != 0) {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 10;
                    } else if (mStandAbilityDesc != 0) {
                        SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                        mStep = 2;
                    } else {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 10;
                    }
                    break;
                default:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else if (mAbilityDesc != 0) {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 3;
                    } else {
                        SetMoveAnimation();
                        mStep = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 10;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 10:
            value = mStateValue;
            if (value != 0) {
                mStateTimer = value;
            } else {
                mStateTimer = 180;
            }
            mStep = 11;
        case 11:
            // Run at the target; a chase of the player stops outside the home area, unless that is ignored.
            if (mKind == POKEMON_KIND_FIELD) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (mIgnoresHomeArea == 0) {
                    selfPos = *GetPosition();
                    if (IsInHomeArea(&selfPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                    goal = &mTarget;
                    goalPos = *goal;
                    if (IsInHomeArea(&goalPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                }
            } else if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            } else {
                distance = GetTargetDistance();
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            mStateCounter++;
            // A chase that ends in an effect counts as arrived from farther away the longer it has run.
            if (mChaseEndsInEffect != 0) {
                value = (mStateCounter >> 5) << 9;
                value = value + (GetShapeExtent() + 0x2000);
                if (distance < value) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                    break;
                }
            }
            if (mStateTimer == 0 || moveResult != 0 || outsideHomeArea != 0) {
                if (moveResult != 0) {
                    if ((s32) mNoActionTimer < 120) {
                        mNoActionTimer = 120;
                    }
                }
                if (mChaseEndsInEffect != 0) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                } else if (mAbilityStandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                    mStep = 100;
                } else {
                    SetState((u16) GetUnreactingRestState());
                }
            }
            break;
        case 100:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetState((u16) GetUnreactingRestState());
            }
            break;
    }
    // Some move kinds leave a trail of effects while chasing.
    if ((s32) mStep < 100) {
        if (mMoveKind == 3 || mMoveKind == 38) {
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect78();
            }
        }
    }
}

// Runs at the player or the end of the line until it gets there or time is up, then rests.
void Pokemon::UpdateRunToTargetState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 reach;
    BOOL reached = FALSE;
    Vec3 *playerPos;
    s32 moveResult;
    switch (mStep) {
        case 0:
            ResetMoveState();
            SetMoveAnimation();
            mStateTimer = 180;
            mStep = 10;
            break;
        case 10:
            reach = (mRecord->mBodyRadius << 10) + 0x2000;
            if (mKind == POKEMON_KIND_FIELD) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (distance < reach) {
                    reached = TRUE;
                }
            } else if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
                if (distance < reach) {
                    reached = TRUE;
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            if (mStateTimer == 0 || moveResult != 0 || reached != 0) {
                if ((s32) mNoActionTimer < 600) {
                    mNoActionTimer = 600;
                }
                SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
            }
            break;
    }
}

// Runs a charge: aim at a point past the player or line, rush it, then rest.
void Pokemon::UpdateRunPastState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 goal;
    Vec3 direction;
    s32 value;
    s32 deltaZ;
    s32 sineOrAngle;
    Vec3 *goalPtr;
    targetPos.z = 0;
    targetPos.y = 0;
    targetPos.x = 0;
    goal.z = 0;
    goal.y = 0;
    goal.x = 0;
    switch (mStep) {
        case 0:
            SpawnOverheadEffect();
            // The aim point lies past the player, on the side away from the Pokemon.
            if (mKind == POKEMON_KIND_FIELD) {
                value = GetPosition()->x - GetPlayerPosition()->x;
                deltaZ = GetPosition()->z - GetPlayerPosition()->z;
                heading = WrapRadians(FX_Atan2(value, deltaZ));
                CopyPosition(&goal, GetPlayerPosition());
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
                SetVec(&direction, -value, 0, -deltaZ);
                NormalizeVec(&direction);
                // The idle action's value sets how strong the hit is, never below one.
                value = (u32) GetIdleActionValue() / 10 << 12;
                if (value < 0x1000) {
                    value = 0x1000;
                }
                mAttackDirection.x = direction.x;
                mAttackDirection.y = direction.y;
                mAttackDirection.z = direction.z;
                mAttackStrength = value;
                mHeading = GetTargetHeading();
                FaceHeading();
            }
            mFootstepsEnabled = TRUE;
            if (mWalkStandDesc != 0 && GetAnimation() == POKEMON_ANIM_WALK) {
                SetAnimation(POKEMON_ANIM_WALK_STAND);
                mStep = 1;
                break;
            }
            if (mStandAbilityDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                SetAnimation(POKEMON_ANIM_ABILITY);
                PlaySpeciesStreamSound();
                mStep = 10;
            }
            break;
        case 1:
            if (mKind != POKEMON_KIND_FIELD) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                    TurnTowardHeading(heading);
                } else {
                    TurnTowardTarget();
                }
            }
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                switch (GetAnimation()) {
                    case POKEMON_ANIM_WALK_STAND:
                        if (mStandAbilityDesc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                            PlaySpeciesStreamSound();
                        } else {
                            SetAnimation(POKEMON_ANIM_ABILITY);
                        }
                        break;
                    case POKEMON_ANIM_STAND_ABILITY:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                }
                if (GetAnimation() == POKEMON_ANIM_ABILITY) {
                    mStep = 10;
                }
            }
            break;
        case 10:
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_TACKLE_CHARGE));
            if (mKind != POKEMON_KIND_FIELD) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) == FALSE) {
                    goalPtr = &mTarget;
                    CopyPosition(&targetPos, goalPtr);
                    value = GetPosition()->x - targetPos.x;
                    deltaZ = GetPosition()->z - targetPos.z;
                    heading = WrapRadians(FX_Atan2(value, deltaZ));
                }
                CopyVec(&goal, &targetPos);
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
            }
            ResetMoveState();
            mHitKind = HIT_KIND_KNOCKBACK;
            mStep = 11;
            break;
        case 11:
            value = GetRunSpeed();
            distance = GetTargetDistance();
            // Close to the goal, ease down to walking speed and start the closing animation, if there is one.
            if (distance < 0x4000) {
                value = GetRunSpeed();
                value -= GetWalkSpeed();
                value *= distance;
                value = value / 0x4000;
                value += GetWalkSpeed();
                if (GetAnimation() == POKEMON_ANIM_ABILITY && mAbilityStandDesc != 0) {
                    if (mKind == POKEMON_KIND_FIELD) {
                        mHitKind = HIT_KIND_CAPTURE;
                    } else {
                        mHitKind = HIT_KIND_NONE;
                    }
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                }
            }
            if (AdvanceMove(move, value) != 0) {
                if (mMoveKind == 3) {
                    mStep = 12;
                } else {
                    mStep = 20;
                }
            }
            break;
        case 12:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 20;
            }
            break;
        case 20:
            if ((s32) mNoActionTimer < 0x78) {
                mNoActionTimer = 0x78;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}
