#include "Pokemon/states_hit_reactions.h"
#include "Menu/hp_gauge.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_hit.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/hit_state_effects.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Math/wrap_radians.h"
#include "Effect/effect_handle.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Effect/effect_emitter.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon.h"
#include "Capture/capture_line_class.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Weather/map_weather_layers.h"
#include "Menu/menu_screens.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Collision/coll_common.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/states_chase.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Math/sin_cos.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/state_record_effect.h"
#include "Math/map_random.h"
#include "Map/map_screen_position.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Player/player_position.h"
#include "Math/vector_arithmetic.h"
#include "fixed_arctangent.h"

// Hops once, then runs between picked points until the count ends.
void Pokemon::UpdateHopThenRunState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mStateCounter = mStateValue;
            if (ShouldSkipHop() != FALSE) {
                mStep = 2;
            } else {
                mVelocityY = 0x1000;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y <= 0) {
                velocity->y = -GetPosition()->y;
                if (mStateCounter == 0) {
                    mHopHitIgnoreTimer = 60;
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                } else {
                    mStateTimer = 30;
                    ResetMoveState();
                    PickMoveTarget(this);
                    mStep = 2;
                }
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 2:
            if (AdvanceMove(velocity, ScaleBySpeedRate(0x300)) != 0) {
                mStateTimer = 0;
            }
            if (mStateTimer == 0) {
                mStep = 1;
            }
            mHeading = GetTargetHeading();
            FaceHeading();
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
    if (mStateCounter != 0) {
        mStateCounter--;
    }
}

// Turns away and hops back, or slides back where it should not hop, flickering as it goes.
void Pokemon::UpdateHopBackState(Vec3 *velocity) {
    s32 speed = ScaleBySpeedRate(0x100);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mHeading = WrapRadians(mHeading + RADIANS_HALF_TURN);
            FaceHeading();
            if (ShouldSkipHop() != FALSE) {
                mStep = 10;
            } else {
                mVelocityY = 0xbb8;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x190;
            AddHeadingStep(velocity, speed, mHeading);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 10:
            AddHeadingStep(velocity, speed, mHeading);
            if (mStateTimer == 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 100:
            if (*(const u32 *) &mPokemonFlags & 0x800) {
                mPokemonFlags &= ~0x800;
                mConditionTimer = 0;
            }
            mHopHitIgnoreTimer = 40;
            SetAnimation(POKEMON_ANIM_STAND);
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Is tossed up by a hit, lands, then thrashes from side to side until the time runs out.
void Pokemon::UpdateState59(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            SetMoveAnimation();
            mVelocityY = 0x555;
            velocity->y = velocity->y + mVelocityY;
            mStep = 1;
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            velocity->x = mHitVelocity.x;
            velocity->z = mHitVelocity.z;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                mStateCounter = mStateValue;
                mStateTimer = 0;
                SetEffectca(TRUE);
                mStep = 10;
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectca(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Thrashes from side to side on the ground until the time runs out, without being tossed first.
void Pokemon::UpdateState60(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffecte0(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    if ((mStateCounter & 0x3f) == 0) {
        Vec3 position;
        Vec3 *source = GetShapePosition();
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        EffectHandle effectHandle;
        SetEffectHandle(&effectHandle,
                        SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0xa5, 0, &position, 0, 0, 0xffff, 0, 0, 6));
    }
}

// Drops to the ground, swaps between two facings and ends after mStateValue frames, never when 0.
void Pokemon::UpdateState61(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectd7(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// As UpdateState61, but with no drop to the ground and no animation reset at the end.
void Pokemon::UpdateState63(Vec3 *velocity) {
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
            if (mStateTimer == 0) {
                s32 newFacing;
                s32 facing = GetFacing();
                mStateTimer = 30;
                newFacing = facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectc9(FALSE);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// An effect circles the character while it turns.
void Pokemon::UpdateOrbitingEffectState(Vec3 *velocity) {
    Vec3 effectPosition;
    Vec3 *source = GetShapePosition();
    effectPosition.x = source->x;
    effectPosition.y = source->y;
    effectPosition.z = source->z;
    switch (mStep) {
        case 0: {
            SetAnimation(POKEMON_ANIM_STAND);
            ClearCaptureBlockedFlag();
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            StopEffects();
            EffectHandle effectHandle;
            SpawnPlainEffect(&effectHandle, this, 0x172, &effectPosition, NULL, NULL, 0xffff);
            mStateEffect.mEmitter = effectHandle.mEmitter;
            mStateEffect.mSerial = effectHandle.mSerial;
            mStateExtraValue = GetFacingHeading(mFacing);
            mStep = 1;
            break;
        }
        case 1: {
            if (mStateTimer == 0) {
                StopEffects();
                mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                SetState(POKEMON_STATE_DECIDE);
            } else {
                s32 angle = mStateExtraValue;
                s32 sine;
                sine = LookupSin(angle);
                effectPosition.x += -(sine * 0x3000) >> 12;
                s32 absAngle = angle < 0 ? -angle : angle;
                effectPosition.z += FROM_FIXED12(-(gSinCosTable[RADIANS_SIN_COS_INDEX(absAngle) + 1] * 0x1800));
                SetEffectPos(&mStateEffect, &effectPosition);
                mStateExtraValue = WrapRadians(angle + 0x359);
                mHeading = mStateExtraValue;
                FaceHeading();
            }
            break;
        }
    }
}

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
