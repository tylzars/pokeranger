#include "Pokemon/states_spawn_shake_and_effects.h"
#include "Pokemon/pokemon_data.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/jump_velocity.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/move_dispatch.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/wrap_radians.h"
#include "Math/map_random.h"
#include "Math/map_random_below.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_stop_all_by_owner.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sprite/anim_player.h"
#include "Character/character_touch_default.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Message/text_printer.h"
#include "Pokemon/no_action_time.h"
#include "Map/map.h"
#include "Math/vector_arithmetic.h"
#include "Input/tp_target_and_mgr_classes.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Vanishes, reappears elsewhere with two more Pokemon hiding in it, then shows itself again.
void Pokemon::UpdateSpawnPairState(Vec3 *velocity) {
    s32 time;
    Pokemon *spawned;
    s32 i;
    s32 species;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_PHANTOM));
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mHidden = 1;
                SetCollisionEnabled(FALSE);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetPosition(&PickWanderPoint(this));
                for (i = 0; i < 2; i++) {
                    species = GetCharacterId();
                    // One species spawns the next one in the list instead of its own.
                    if (species == SPECIES_SUIKUN_SPAWNER) {
                        species = SPECIES_SUIKUN_SPAWNED;
                    }
                    Vec3 spawnPoint = PickWanderPoint(this);
                    spawned = SpawnPokemonFromCharacter(this, species, &spawnPoint, mHeading);
                    spawned->HideInObject(this);
                }
                mStep = 10;
            }
            break;
        case 10:
            mStateTimer = MapRandomBelow(45);
            mStep = 11;
            break;
        case 11:
            if (mStateTimer == 0) {
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mHidden = 0;
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_WARP_OFF));
                mStep = 12;
            }
            break;
        case 12:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                SetCollisionEnabled(TRUE);
                time = mNoActionTimer;
                if (time < 480) {
                    mNoActionTimer = 480;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Attacks by running in loops that drift toward a wander point, for three seconds.
void Pokemon::UpdateCirclingState(Vec3 *velocity) {
    s32 time;
    Vec3 offset;
    Vec3 facingOffset;
    s32 speed;
    s32 value;
    s32 angle;
    s32 *heading;
    u16 *unused;
    Vec3 *offsetPtr;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            const Vec3 &point = PickWanderPoint(this);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            heading = &mTurnHeading;
            *heading = GetTargetHeading();
            mStateValue = *heading;
            mStep = 1;
            break;

        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mAttackStrength = mRecord->mAttackParams->mAttackStrength;
                mHitKind = HIT_KIND_KNOCKBACK;
                facingOffset = GetFacingPointOffset(GetFacing());
                offsetPtr = &facingOffset;
                value = offsetPtr->y;
                SetVec(&offset, 0, value, 0);
                SpawnRecordEffect(&mRecordEffect, GetFacing(), &offset, 0);
                mStateTimer = 180;
                mStep = 2;
            }
            break;

        case 2:
            // The running direction turns a little each frame, plus a drift at half speed.
            speed = GetRunSpeed();
            heading = &mStateValue;
            *heading = WrapRadians(*heading - 428);
            velocity->x = velocity->x + FROM_FIXED12(-(speed * LookupSin(*heading)));
            velocity->z = velocity->z + FROM_FIXED12(-(speed * LookupCos(mStateValue)));
            angle = mTurnHeading;
            if (angle >= 0) {
                value = gSinCosTable[RADIANS_SIN_COS_INDEX(angle)];
            } else {
                value = -gSinCosTable[RADIANS_SIN_COS_INDEX(-angle)];
            }
            speed = speed / 2;
            velocity->x = velocity->x + FROM_FIXED12(-(speed * value));
            velocity->z = velocity->z + FROM_FIXED12(-(speed * LookupCos(mTurnHeading)));
            if (mStateTimer == 0) {
                SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                mHitKind = HIT_KIND_NONE;
                mStep = 3;
            }
            break;

        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                StopRecordEffect();
                time = mNoActionTimer;
                if (time < 240) {
                    mNoActionTimer = 240;
                }
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Runs to a wander point unseen and untouchable, then shows itself again.
void Pokemon::UpdateHiddenRunState(Vec3 *velocity) {
    s32 time;
    u16 *unused;
    switch (mStep) {
        case 0:
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_GST_WARP_ON));
            SetAnimation(POKEMON_ANIM_ABILITY);
            SetCollisionEnabled(FALSE);
            SetTouchable(FALSE);
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                const Vec3 &point = PickWanderPoint(this);
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
                ResetMoveState();
                mHidden = 1;
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, GetRunSpeed()) != 0) {
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_GST_WARP_OFF));
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mHidden = 0;
                mStep = 3;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetCollisionEnabled(TRUE);
                time = mNoActionTimer;
                if (time < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
}

// Without a valid other object the state only ends; a transform also holds off actions for a while.
void Pokemon::UpdateTransformState(Vec3 *velocity) {
    s32 time;
    u16 *unused;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStep = 1;
            return;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                    SetPokemonSpecies(this, mOtherObject.GetCharacter()->GetCharacterId());
                    SetAnimation(POKEMON_ANIM_STAND);
                    mTransformed = 1;
                    time = mNoActionTimer;
                    if (time < 240) {
                        mNoActionTimer = 240;
                    }
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Darts to random points around its starting place and back until three seconds are up.
void Pokemon::UpdateOutAndBackState(Vec3 *velocity) {
    Vec3 target;
    Vec3 homePoint;
    Vec3 direction;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            mAnim.mStepsPerCall = 2;
            mStateValue = GetPosition()->x;
            mStateExtraValue = GetPosition()->z;
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1:
            direction = GetAngleVector(MapRandomSigned(RADIANS_HALF_TURN));
            SetVec(&target, mStateValue + direction.x * 6, 0, mStateExtraValue + direction.z * 6);
            mTarget.x = target.x;
            mTarget.y = target.y;
            mTarget.z = target.z;
            mHeading = GetTargetHeading();
            mTargetSet = 1;
            ResetMoveState();
            mStep = 2;
            break;
        case 2:
            if (AdvanceMove(velocity, 4000) != 0) {
                SetVec(&homePoint, mStateValue, 0, mStateExtraValue);
                mTarget.x = homePoint.x;
                mTarget.y = homePoint.y;
                mTarget.z = homePoint.z;
                mHeading = GetTargetHeading();
                mTargetSet = 1;
                ResetMoveState();
                mStep = 3;
            }
            break;
        case 3:
            if (AdvanceMove(velocity, 4000) != 0) {
                if (mStateTimer != 0) {
                    mStep = 1;
                } else {
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// Attacks by shaking the map, after a wind-up animation when the Pokemon has one.
void Pokemon::UpdateShakeState(Vec3 *velocity) {
    s32 time;
    u16 *unused;
    switch (mStep) {
        case 0:
            SpawnOverheadEffect();
            mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            if (mStandAbilityDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                mStep = 1;
                return;
            }
            SetAnimation(POKEMON_ANIM_ABILITY);
            mStep = 2;
            return;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 2;
                return;
            }
            break;
        case 2:
            mUnk_65f = 1;
            StartMapShake(1);
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EARTHSHAKE));
            mStateTimer = 0;
            mStep = 3;
            return;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                time = mNoActionTimer;
                if (time < 30) {
                    mNoActionTimer = 30;
                }
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            // While the animation lasts it hits the line wherever it is drawn.
            mHitsLineAnywhere = 1;
            time = mStateTimer;
            if (time == 0) {
                mStateTimer = 30;
                SpawnGroundEffect();
            }
            break;
    }
}

// Attacks by slamming the ground, after a hop when in the air, and keeps the map shaking.
void Pokemon::UpdateDropShakeState(Vec3 *velocity) {
    s32 time;
    s32 *velocityY;
    u16 *unused;
    switch (mStep) {
        case 0:
            mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            if (GetPosition()->y > 0) {
                SetAnimation(POKEMON_ANIM_FLY);
                mAnim.mStepsPerCall = 2;
                mVelocityY = GetJumpVelocity();
                mStep = 1;
            } else {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                mStep = 10;
            }
            break;
        case 1:
            velocityY = &mVelocityY;
            *velocityY = *velocityY + mBaseFallAccel;
            velocity->y = *velocityY;
            if (velocity->y < 0) {
                PlaySpeciesStreamSound();
                SetAnimation(POKEMON_ANIM_FLY_STAND);
                mStateTimer = 0;
                mAnim.mStepsPerCall = 1;
                mUnk_65f = 1;
                mStep = 2;
            }
            break;
        case 2:
            velocityY = &mVelocityY;
            *velocityY = *velocityY + mBaseFallAccel;
            velocity->y = *velocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                StartMapShake(1);
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EARTHSHAKE));
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 100;
            }
            break;
        case 10:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                PlaySpeciesStreamSound();
                SetAnimation(POKEMON_ANIM_ABILITY);
                StartMapShake(1);
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EARTHSHAKE));
                mStep = 100;
            }
            break;
        case 100:
            mHitsLineAnywhere = 1;
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                time = mNoActionTimer;
                if (time < 30) {
                    mNoActionTimer = 30;
                }
                // The species timer restarts, much sooner for a flying one.
                mSpeciesTimerExpired = 0;
                if (mFlying != 0) {
                    mSpeciesTimer = MapRandomBelow(60) + 600;
                } else {
                    mSpeciesTimer = MapRandomBelow(300) + 1800;
                }
                SetState(POKEMON_STATE_DECIDE);
            } else {
                if ((mUpdateFrames & 31) == 0) {
                    StartMapShake(1);
                }
                time = mStateTimer;
                if (time == 0) {
                    mStateTimer = 30;
                    SpawnGroundEffect();
                }
            }
            break;
    }
}

void Pokemon::UpdatePulseKiriOnState(Vec3 *velocity) {
    s32 time;
    EffectHandle effect;
    Vec3 position;
    MapWeatherLayers *weather;
    u16 *unused;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                weather = &mAccessMap->mWeather;
                if (weather->mPulseKiriOn == 0) {
                    SetMapWeatherPulseKiri(weather, TRUE, 60);
                }
                position = *GetPosition();
                SpawnPlainEffect(&effect, this, 52, &position, 0, 0, 0xffff);
                time = mNoActionTimer;
                if (time < 720) {
                    mNoActionTimer = 720;
                }
                SetState(POKEMON_STATE_MOVE);
            }
            break;
    }
}

// Walks to a fixed spot, turns off the Pulse Kiri (mist) weather and spins there.
void Pokemon::UpdatePulseKiriOffState(Vec3 *velocity) {
    Vec3 origin;
    EffectHandle effect;
    u32 facing;
    u16 *unused;
    s32 time;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            origin = GetMapOrigin(&mAccessMap);
            mTarget.x = origin.x + 0x10000;
            mTarget.y = origin.y;
            mTarget.z = origin.z + 0xe000;
            mTargetSet = 1;
            mStep = 1;
            break;
        case 1:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                SetMapWeatherPulseKiri(&mAccessMap->mWeather, FALSE, 60);
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStateTimer = 0;
                mStateCounter = 2;
                mStep = 2;
            }
            break;
        case 2:
            // Every twenty frames it turns to the next of the four facings.
            if (mStateTimer == 0) {
                PlaySpeciesStreamSound();
                facing = GetFacing();
                effect.mEmitter = NULL;
                effect.mSerial = 0;
                SpawnRecordEffect(&effect, facing, 0, 0);
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
                mStateTimer = 20;
            }
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStateCounter--;
                if (mStateCounter <= 0) {
                    time = mNoActionTimer;
                    if (time < 120) {
                        mNoActionTimer = 120;
                    }
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

void Pokemon::UpdateTurningEffectState(Vec3 *velocity) {
    EffectHandle effect;
    Vec3 direction;
    u32 facing;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            mStateTimer = 0;
            mStateCounter = 1;
            mStep = 1;
            return;
        case 1:
            if (mStateTimer == 0) {
                PlaySpeciesStreamSound();
                facing = GetFacing();
                direction = GetAngleVector(mHeading);
                Vec3 facingPos = GetFacingPointPosition(facing);
                SpawnKindFlagEffect(&effect, this, 371, &facingPos, &direction, 0xffff);
                facing++;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
                mStateTimer = 20;
            }
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStateCounter--;
                if (mStateCounter <= 0) {
                    s32 time = GetNoActionTime();
                    if (mNoActionTimer < time) {
                        mNoActionTimer = time;
                    }
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// Changes this Pokemon into another of a set of four species and restarts its species timer.
void Pokemon::UpdateNewSpeciesState(Vec3 *velocity) {
    Vec3 position;
    Vec3 offset;
    EffectHandle effect;
    s32 species;
    switch (mStep) {
        case 0:
            ResetCaptureCount();
            mStep = 1;
            break;
        case 1:
            position = *GetShapePosition();
            SetVec(&offset, 0, 0, 1);
            SpawnPlainEffect(&effect, this, 301, &position, 0, &offset, 0xffff);
            mStateTimer = 60;
            mStep = 2;
            break;
        case 2:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                species = GetCharacterId();
                // A set state value gives the first of the four, else one of the other three, never the current one.
                if (mStateValue == 0) {
                    switch (species) {
                        case SPECIES_DEOXYS_N:
                            switch (MapRandomBelow(3)) {
                                case 1:
                                    species = SPECIES_DEOXYS_A_TO_N;
                                    break;
                                case 2:
                                    species = SPECIES_DEOXYS_D_TO_N;
                                    break;
                                default:
                                    species = SPECIES_DEOXYS_S_TO_N;
                                    break;
                            }
                            break;
                        case SPECIES_DEOXYS_A_TO_N:
                            if (MapRandomBelow(2) == 1) {
                                species = SPECIES_DEOXYS_D_TO_N;
                            } else {
                                species = SPECIES_DEOXYS_S_TO_N;
                            }
                            break;
                        case SPECIES_DEOXYS_D_TO_N:
                            if (MapRandomBelow(2) == 1) {
                                species = SPECIES_DEOXYS_A_TO_N;
                            } else {
                                species = SPECIES_DEOXYS_S_TO_N;
                            }
                            break;
                        case SPECIES_DEOXYS_S_TO_N:
                            if (MapRandomBelow(2) == 1) {
                                species = SPECIES_DEOXYS_A_TO_N;
                            } else {
                                species = SPECIES_DEOXYS_D_TO_N;
                            }
                            break;
                    }
                } else {
                    species = SPECIES_DEOXYS_N;
                }
                SetPokemonSpecies(this, species);
                FaceHeading();
                mStateTimer = 120;
                mStep = 3;
            }
            break;
        case 3:
            if (mStateTimer == 0) {
                mSpeciesTimerExpired = 0;
                if (GetCharacterId() == SPECIES_DEOXYS_N) {
                    mSpeciesTimer = MapRandomBelow(60) + 600;
                } else {
                    mSpeciesTimer = MapRandomBelow(120) + 1320;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Lands if in the air, then casts one of three effects, never the same one twice running.
void Pokemon::UpdateRandomEffectState(Vec3 *velocity) {
    EffectHandle recordEffect;
    EffectHandle effect;
    Vec3 position;
    u32 choice;
    switch (mStep) {
        case 0:
            ResetCaptureCount();
            FaceHeading();
            if (GetPosition()->y > 0) {
                mStep = 1;
            } else {
                mStep = 2;
            }
            break;
        case 1:
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_FIRE_PEN02));
                StartMapShake(1);
                mStep = 2;
            }
            break;
        case 2:
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                recordEffect.mEmitter = NULL;
                recordEffect.mSerial = 0;
                SpawnRecordEffect(&recordEffect, GetFacing(), 0, 0);
                mStep = 10;
            }
            break;
        case 10:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mSpeciesTimerExpired = 0;
                choice = MapRandomBelow(3);
                if (choice == mPrevEffectChoice) {
                    choice++;
                    if ((s32) choice >= 3) {
                        choice = 0;
                    }
                }
                mPrevEffectChoice = choice;
                // The set of effects and the wait for the next one depend on the species.
                if (GetCharacterId() == 7) {
                    mSpeciesTimer = MapRandomBelow(60) + 600;
                    switch (choice) {
                        case 0:
                            choice = 422;
                            break;
                        case 1:
                            choice = 423;
                            break;
                        default:
                            choice = 424;
                            break;
                    }
                } else {
                    if (GetCharacterId() == SPECIES_LIZAADON_A) {
                        mSpeciesTimer = MapRandomBelow(60) + 3600;
                    } else {
                        mSpeciesTimer = MapRandomBelow(120) + 840;
                    }
                    switch (choice) {
                        case 0:
                            choice = 419;
                            break;
                        case 1:
                            choice = 420;
                            break;
                        default:
                            choice = 421;
                            break;
                    }
                }
                position = *GetPosition();
                SpawnKindFlagEffect(&effect, this, choice, &position, 0, 0xffff);
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdateStartEffectSeriesState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mEffectSeriesInterval = 75;
                mEffectSeriesTimer = 1;
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Calls in two Pokemon, one on each side of the focused spot, half a second apart.
void Pokemon::UpdateSpawnFlanksState(Vec3 *velocity) {
    Vec3 leftPoint;
    Vec3 rightPoint;
    Pokemon *spawned;
    const Vec3 &focus = GetFocusPosition(this);
    s32 focusX = focus.x;
    focusX = (s64) focusX;
    s32 focusZ = focus.z;
    // The spacing grows with this Pokemon's size.
    s32 spacing = mRecord->mSize;
    spacing = (spacing + spacing / 2 + 128) << 9;
    switch (mStep) {
        case 0:
            PlaySpeciesStreamSound();
            SetAnimation(POKEMON_ANIM_ABILITY);
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetVec(&leftPoint, focusX - spacing, 0, focusZ);
                spawned = SpawnPokemonFromCharacter(this, SPECIES_BUUBAA_FLANK, &leftPoint,
                                                    WrapRadians(GetPointHeading(&leftPoint) + RADIANS_HALF_TURN));
                if (spawned != NULL) {
                    spawned->PlaySpeciesStreamSound();
                    if ((mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) != 0) {
                        spawned->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    } else {
                        spawned->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    }
                }
                SetAnimation(POKEMON_ANIM_STAND);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetVec(&rightPoint, focusX + spacing, 0, focusZ);
                spawned = SpawnPokemonFromCharacter(this, SPECIES_BUUBAA_FLANK, &rightPoint,
                                                    WrapRadians(GetPointHeading(&rightPoint) + RADIANS_HALF_TURN));
                if (spawned != NULL) {
                    spawned->PlaySpeciesStreamSound();
                    if ((mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) != 0) {
                        spawned->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    } else {
                        spawned->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    }
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Casts one of three effects along its heading and waits for its animation to end.
void Pokemon::UpdateAimedEffectState(Vec3 *velocity) {
    Vec3 direction;
    EffectHandle effect;
    u32 effectId;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            direction = GetAngleVector(mHeading);
            Vec3 facingPos = GetFacingPointPosition(GetFacing());
            if (GetCharacterId() == SPECIES_ENTEI_NO_ORBIT) {
                switch (MapRandomBelow(3)) {
                    case 0:
                        effectId = 403;
                        break;
                    case 1:
                        effectId = 404;
                        break;
                    default:
                        effectId = 405;
                        break;
                }
                StopAllEffectsByOwner(&mAccessMap->mEffectMgr, this);
            } else {
                switch (MapRandomBelow(3)) {
                    case 0:
                        effectId = 406;
                        break;
                    case 1:
                        effectId = 407;
                        break;
                    default:
                        effectId = 408;
                        break;
                }
            }
            SpawnKindFlagEffect(&effect, this, effectId, &facingPos, &direction, 0xffff);
            mRecordEffect.mEmitter = effect.mEmitter;
            mRecordEffect.mSerial = effect.mSerial;
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (GetCharacterId() == SPECIES_ENTEI_NO_ORBIT) {
                    mSpeciesTimer = 420;
                } else {
                    mSpeciesTimer = 480;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

BOOL Pokemon::TryTouch(s32 playerIndex, s32 mode) {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return FALSE;
    }
    if (Character::TryTouch(playerIndex, mode) != FALSE) {
        return TRUE;
    }
    switch (mState) {
        case POKEMON_STATE_HIDDEN_WAIT:
        case POKEMON_STATE_JUMP_SPIN:
        case POKEMON_STATE_APPROACH:
        case POKEMON_STATE_FORCED_LEAVE:
        case POKEMON_STATE_HOP_THEN_REMOVE:
            return FALSE;
    }
    return TRUE;
}

// Places the touch circle on the screen where the Pokemon is drawn.
void Pokemon::UpdateTouchArea() {
    s32 x;
    Vec3 touchPoint;
    Vec3 position;
    s32 y;
    s32 z;
    s32 extent;
    if (MapAccess::mAccessMap == NULL) {
        return;
    }
    // A hidden one that can hide itself has a plain circle at its own position, sized by its size class.
    if (mCanHide != 0 && mHidden != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (IsLargeSize() != FALSE) {
            extent = 24;
        } else if (IsSmallSize() != FALSE) {
            extent = 10;
        } else {
            extent = 16;
        }
        TPTarget::mTouchShape = TOUCH_SHAPE_ROUND;
        TPTarget::mTouchExtent = extent;
    } else {
        s32 offsetX = mRecord->mTouchOffsetX;
        s32 offsetY = mRecord->mTouchOffsetY;
        s32 offsetZ = mRecord->mTouchOffsetZ;
        z = offsetZ;
        if (GetFacing() >= POKEMON_FACING_UP_RIGHT) {
            offsetX = -offsetX;
        }
        x = offsetX + (Billboard::mAnim.mOffsetX >> 8) << 9;
        y = offsetY - (Billboard::mAnim.mOffsetY >> 8) << 9;
        z <<= 9;
        extent = mRecord->mSize;
        TPTarget::mTouchShape = TOUCH_SHAPE_ROUND;
        TPTarget::mTouchExtent = extent;
    }
    SetVec(&touchPoint, x, y, z);
    AddCopyToVec(&touchPoint, *GetPosition());
    ScreenPoint screenPosition = GetMapScreenPosition(&this->MapAccess::mAccessMap, &touchPoint);
    TPTarget::mScreenX = screenPosition.mX;
    TPTarget::mScreenY = screenPosition.mY;
    TPTarget::mTouchDepth = touchPoint.z;
}

#pragma thumb off
