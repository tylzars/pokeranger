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
