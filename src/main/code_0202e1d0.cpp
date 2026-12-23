#include "main/code_0202e1d0.h"
#include "main/code_0202c42c.h"
#include "main/code_0202cb30.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_020a5c54.h"
#include "main/code_020020d4.h"
#include "main/code_02004058.h"
#include "main/code_020378d0.h"
#include "main/code_02042e7c.h"
#include "main/code_02096248.h"
#include "main/code_02042b8c.h"
#include "main/code_02047210.h"
#include "main/code_020b132c.h"

#pragma thumb on

// Vanishes, reappears elsewhere with two more Pokemon hiding in it, then shows itself again.
void Pokemon::UpdateSpawnPairState(Vec3 *velocity) {
    s32 time;
    Pokemon *spawned;
    s32 i;
    s32 species;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            PlayWazaSound(gWazaSound, 0x2055);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                mHidden = 1;
                SetCollisionEnabled(0);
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
                    if (species == 142) {
                        species = 143;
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
                SetAnimation(11);
                mHidden = 0;
                PlayWazaSound(gWazaSound, 0x2054);
                mStep = 12;
            }
            break;
        case 12:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(0);
                SetCollisionEnabled(1);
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
            SetAnimation(8);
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
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(3);
                mAttackStrength = mRecord->mAttackParams->mAttackStrength;
                mHitKind = 2;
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
            velocity->x =
                velocity->x +
                (-(speed * ((*heading >= 0) ? (gSinCosTable[(((*heading << 16) / 0x6488 & 0xffff) >> 4) * 2])
                                            : (-gSinCosTable[(((-(*heading) << 16) / 0x6488 & 0xffff) >> 4) * 2]))) >>
                 12);
            angle = mStateValue;
            if (angle < 0) {
                angle = -angle;
            }
            velocity->z =
                velocity->z + (-(speed * gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            angle = mTurnHeading;
            if (angle >= 0) {
                value = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                value = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            speed = speed / 2;
            velocity->x = velocity->x + (-(speed * value) >> 12);
            angle = mTurnHeading;
            if (angle < 0) {
                angle = -angle;
            }
            velocity->z =
                velocity->z + (-(speed * gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            if (mStateTimer == 0) {
                SetAnimation(9);
                mHitKind = 0;
                mStep = 3;
            }
            break;

        case 3:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                StopRecordEffect();
                time = mNoActionTimer;
                if (time < 240) {
                    mNoActionTimer = 240;
                }
                SetAnimation(0);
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
            PlayWazaSound(gWazaSound, 0x2057);
            SetAnimation(5);
            SetCollisionEnabled(0);
            SetTouchable(0);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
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
                PlayWazaSound(gWazaSound, 0x2058);
                SetAnimation(11);
                mHidden = 0;
                mStep = 3;
            }
            break;
        case 3:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetCollisionEnabled(1);
                time = mNoActionTimer;
                if (time < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
}

void Pokemon::UpdateTransformState(Vec3 *velocity) {
    s32 time;
    u16 *unused;
    switch (mStep) {
        case 0:
            SetAnimation(3);
            mStep = 1;
            return;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                    SetPokemonSpecies(this, mOtherObject.GetCharacter()->GetCharacterId());
                    SetAnimation(0);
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
            SetAnimation(5);
            mAnim.mStepsPerCall = 2;
            mStateValue = GetPosition()->x;
            mStateExtraValue = GetPosition()->z;
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1:
            direction = GetAngleVector(MapRandomSigned(12868));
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
            if (mAnimData10 != 0) {
                SetAnimation(10);
                mStep = 1;
                return;
            }
            SetAnimation(5);
            mStep = 2;
            return;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(5);
                mStep = 2;
                return;
            }
            break;
        case 2:
            mUnk_65f = 1;
            StartMapShake(1);
            PlayWazaSound(gWazaSound, 0x202b);
            mStateTimer = 0;
            mStep = 3;
            return;
        case 3:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(0);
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
                SetAnimation(13);
                mAnim.mStepsPerCall = 2;
                mVelocityY = GetJumpVelocity();
                mStep = 1;
            } else {
                SetAnimation(10);
                mStep = 10;
            }
            break;
        case 1:
            velocityY = &mVelocityY;
            *velocityY = *velocityY + mBaseFallAccel;
            velocity->y = *velocityY;
            if (velocity->y < 0) {
                PlaySpeciesStreamSound();
                SetAnimation(14);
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
                PlayWazaSound(gWazaSound, 0x202b);
                SetAnimation(5);
                mStep = 100;
            }
            break;
        case 10:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                PlaySpeciesStreamSound();
                SetAnimation(5);
                StartMapShake(1);
                PlayWazaSound(gWazaSound, 0x202b);
                mStep = 100;
            }
            break;
        case 100:
            mHitsLineAnywhere = 1;
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(0);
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
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                weather = &mAccessMap->mWeather;
                if (weather->mPulseKiriOn == 0) {
                    SetMapWeatherPulseKiri(weather, 1, 60);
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
                SetMapWeatherPulseKiri(&mAccessMap->mWeather, 0, 60);
                SetAnimation(3);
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
                    facing = 0;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
                mStateTimer = 20;
            }
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                mStateCounter--;
                if (mStateCounter <= 0) {
                    time = mNoActionTimer;
                    if (time < 120) {
                        mNoActionTimer = 120;
                    }
                    SetAnimation(0);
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
            SetAnimation(5);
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
                    facing = 0;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
                mStateTimer = 20;
            }
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                mStateCounter--;
                if (mStateCounter <= 0) {
                    s32 time = GetNoActionTime();
                    if (mNoActionTimer < time) {
                        mNoActionTimer = time;
                    }
                    SetAnimation(0);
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
                        case 229:
                            switch (MapRandomBelow(3)) {
                                case 1:
                                    species = 230;
                                    break;
                                case 2:
                                    species = 232;
                                    break;
                                default:
                                    species = 234;
                                    break;
                            }
                            break;
                        case 230:
                            if (MapRandomBelow(2) == 1) {
                                species = 232;
                            } else {
                                species = 234;
                            }
                            break;
                        case 232:
                            if (MapRandomBelow(2) == 1) {
                                species = 230;
                            } else {
                                species = 234;
                            }
                            break;
                        case 234:
                            if (MapRandomBelow(2) == 1) {
                                species = 230;
                            } else {
                                species = 232;
                            }
                            break;
                    }
                } else {
                    species = 229;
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
                if (GetCharacterId() == 229) {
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
                PlayWazaSound(gWazaSound, 0x203f);
                StartMapShake(1);
                mStep = 2;
            }
            break;
        case 2:
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            SetAnimation(3);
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
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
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
                    if (GetCharacterId() == 8) {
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
                SetAnimation(0);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdateStartEffectSeriesState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                mEffectSeriesInterval = 75;
                mEffectSeriesTimer = 1;
                SetAnimation(0);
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
            SetAnimation(5);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetVec(&leftPoint, focusX - spacing, 0, focusZ);
                spawned =
                    SpawnPokemonFromCharacter(this, 82, &leftPoint, WrapRadians(GetPointHeading(&leftPoint) + 12868));
                if (spawned != NULL) {
                    spawned->PlaySpeciesStreamSound();
                    if ((mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) != 0) {
                        spawned->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    } else {
                        spawned->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
                    }
                }
                SetAnimation(0);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetVec(&rightPoint, focusX + spacing, 0, focusZ);
                spawned =
                    SpawnPokemonFromCharacter(this, 82, &rightPoint, WrapRadians(GetPointHeading(&rightPoint) + 12868));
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
            SetAnimation(5);
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            direction = GetAngleVector(mHeading);
            Vec3 facingPos = GetFacingPointPosition(GetFacing());
            if (GetCharacterId() == 141) {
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
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                if (GetCharacterId() == 141) {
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
    if (mKind == 2) {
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
        TPTarget::mTouchShape = 0;
        TPTarget::mTouchExtent = extent;
    } else {
        s32 offsetX = mRecord->mTouchOffsetX;
        s32 offsetY = mRecord->mTouchOffsetY;
        s32 offsetZ = mRecord->mTouchOffsetZ;
        z = offsetZ;
        if (GetFacing() >= 2) {
            offsetX = -offsetX;
        }
        x = offsetX + (Billboard::mAnim.mOffsetX >> 8) << 9;
        y = offsetY - (Billboard::mAnim.mOffsetY >> 8) << 9;
        z <<= 9;
        extent = mRecord->mSize;
        TPTarget::mTouchShape = 0;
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
