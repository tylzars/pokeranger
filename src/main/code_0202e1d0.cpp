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

#pragma thumb on

void UnkStruct_020346f0::UpdateSpawnPairState(Vec3 *velocity) {
    s32 time;
    UnkStruct_020346f0 *spawned;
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
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                mHidden = 1;
                SetCollisionEnabled(0);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                vfunc_74(func_02040720(this));
                for (i = 0; i < 2; i++) {
                    species = vfunc_4();
                    if (species == 142) {
                        species = 143;
                    }
                    Vec3 spawnPoint = func_02040720(this);
                    spawned = func_02040140(this, species, &spawnPoint, mHeading);
                    spawned->func_0203f858(this);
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
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetAnimation(0);
                SetCollisionEnabled(1);
                time = mNoActionTimer;
                if (time < 480) {
                    mNoActionTimer = 480;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateCirclingState(Vec3 *velocity) {
    s32 time;
    Vec3 offset;
    Vec3 facingOffset;
    s32 speed;
    s32 value;
    s32 angle;
    s32 *heading;
    u16 *q;
    Vec3 *offsetPtr;
    switch (mStep) {
        case 0:
            SetAnimation(8);
            func_020426a4();
            PlaySpeciesStreamSound();
            const Vec3 &point = func_02040720(this);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            heading = &mTurnHeading;
            *heading = GetTargetHeading();
            mStateValue = *heading;
            mStep = 1;
            break;

        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetAnimation(3);
                mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
                mUnk_2be = 2;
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
                mUnk_2be = 0;
                mStep = 3;
            }
            break;

        case 3:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                StopRecordEffect();
                time = mNoActionTimer;
                if (time < 240) {
                    mNoActionTimer = 240;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateHiddenRunState(Vec3 *velocity) {
    s32 time;
    u16 *p;
    switch (mStep) {
        case 0:
            PlayWazaSound(gWazaSound, 0x2057);
            SetAnimation(5);
            SetCollisionEnabled(0);
            SetTouchable(0);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                const Vec3 &point = func_02040720(this);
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
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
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

void UnkStruct_020346f0::UpdateTransformState(Vec3 *velocity) {
    s32 time;
    u16 *p;
    switch (mStep) {
        case 0:
            SetAnimation(3);
            mStep = 1;
            return;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                if (IsCharacterHandleValid(&mOtherObject) != 0) {
                    SetPokemonSpecies(this,
                                      (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : NULL)->vfunc_4());
                    SetAnimation(0);
                    mUnk_633 = 1;
                    time = mNoActionTimer;
                    if (time < 240) {
                        mNoActionTimer = 240;
                    }
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateOutAndBackState(Vec3 *velocity) {
    Vec3 target;
    Vec3 homePoint;
    Vec3 direction;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            mUnk_2b6 = 2;
            mStateValue = vfunc_76()->x;
            mUnk_714 = vfunc_76()->z;
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1:
            direction = GetAngleVector(MapRandomSigned(12868));
            SetVec(&target, mStateValue + direction.x * 6, 0, mUnk_714 + direction.z * 6);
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
                SetVec(&homePoint, mStateValue, 0, mUnk_714);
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
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateShakeState(Vec3 *velocity) {
    s32 time;
    u16 *p;
    switch (mStep) {
        case 0:
            func_020426a4();
            mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            if (mAnimData10 != 0) {
                SetAnimation(10);
                mStep = 1;
                return;
            }
            SetAnimation(5);
            mStep = 2;
            return;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetAnimation(5);
                mStep = 2;
                return;
            }
            break;
        case 2:
            mUnk_65f = 1;
            func_020448fc(1);
            PlayWazaSound(gWazaSound, 0x202b);
            mStateTimer = 0;
            mStep = 3;
            return;
        case 3:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetAnimation(0);
                time = mNoActionTimer;
                if (time < 30) {
                    mNoActionTimer = 30;
                }
                SetState(2);
                return;
            }
            mUnk_65e = 1;
            time = mStateTimer;
            if (time == 0) {
                mStateTimer = 30;
                func_02041e98();
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateDropShakeState(Vec3 *velocity) {
    s32 time;
    s32 *velocityY;
    u16 *q;
    switch (mStep) {
        case 0:
            mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            if (vfunc_76()->y > 0) {
                SetAnimation(13);
                mUnk_2b6 = 2;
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
                mUnk_2b6 = 1;
                mUnk_65f = 1;
                mStep = 2;
            }
            break;
        case 2:
            velocityY = &mVelocityY;
            *velocityY = *velocityY + mBaseFallAccel;
            velocity->y = *velocityY;
            if (velocity->y + vfunc_76()->y < 0) {
                velocity->y = -vfunc_76()->y;
                func_020448fc(1);
                PlayWazaSound(gWazaSound, 0x202b);
                SetAnimation(5);
                mStep = 100;
            }
            break;
        case 10:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                PlaySpeciesStreamSound();
                SetAnimation(5);
                func_020448fc(1);
                PlayWazaSound(gWazaSound, 0x202b);
                mStep = 100;
            }
            break;
        case 100:
            mUnk_65e = 1;
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetAnimation(0);
                time = mNoActionTimer;
                if (time < 30) {
                    mNoActionTimer = 30;
                }
                mUnk_6f3 = 0;
                if (mUnk_623 != 0) {
                    mUnk_6f0 = MapRandomBelow(60) + 600;
                } else {
                    mUnk_6f0 = MapRandomBelow(300) + 1800;
                }
                SetState(2);
            } else {
                if ((mUpdateFrames & 31) == 0) {
                    func_020448fc(1);
                }
                time = mStateTimer;
                if (time == 0) {
                    mStateTimer = 30;
                    func_02041e98();
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdatePulseKiriOnState(Vec3 *velocity) {
    s32 time;
    Unk0206a318C effect;
    Vec3 position;
    MapWeatherLayers *weather;
    u16 *p;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                weather = &mUnk_2f8->mUnk_0374;
                if (weather->mPulseKiriOn == 0) {
                    SetMapWeatherPulseKiri(weather, 1, 60);
                }
                position = *vfunc_76();
                SpawnPlainEffect(&effect, this, 52, &position, 0, 0, 0xffff);
                time = mNoActionTimer;
                if (time < 720) {
                    mNoActionTimer = 720;
                }
                SetState(3);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdatePulseKiriOffState(Vec3 *velocity) {
    Vec3 origin;
    Unk0206a318C effect;
    u32 facing;
    u16 *p;
    s32 time;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            origin = GetMapOrigin(&mUnk_2f8);
            mTarget.x = origin.x + 0x10000;
            mTarget.y = origin.y;
            mTarget.z = origin.z + 0xe000;
            mTargetSet = 1;
            mStep = 1;
            break;
        case 1:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                SetMapWeatherPulseKiri(&mUnk_2f8->mUnk_0374, 0, 60);
                SetAnimation(3);
                mStateTimer = 0;
                mUnk_61e = 2;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                PlaySpeciesStreamSound();
                facing = GetFacing();
                effect.mUnk_00 = 0;
                effect.mUnk_04 = 0;
                SpawnRecordEffect(&effect, facing, 0, 0);
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
                mStateTimer = 20;
            }
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    time = mNoActionTimer;
                    if (time < 120) {
                        mNoActionTimer = 120;
                    }
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateTurningEffectState(Vec3 *velocity) {
    Unk0206a318C effect;
    Vec3 direction;
    u32 facing;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            mStateTimer = 0;
            mUnk_61e = 1;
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
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    s32 time = GetNoActionTime();
                    if (mNoActionTimer < time) {
                        mNoActionTimer = time;
                    }
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateNewSpeciesState(Vec3 *velocity) {
    Vec3 position;
    Vec3 offset;
    Unk0206a318C effect;
    s32 species;
    switch (mStep) {
        case 0:
            ResetCaptureCount();
            mStep = 1;
            break;
        case 1:
            position = *vfunc_80();
            SetVec(&offset, 0, 0, 1);
            SpawnPlainEffect(&effect, this, 301, &position, 0, &offset, 0xffff);
            mStateTimer = 60;
            mStep = 2;
            break;
        case 2:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                species = vfunc_4();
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
                mUnk_6f3 = 0;
                if (vfunc_4() == 229) {
                    mUnk_6f0 = MapRandomBelow(60) + 600;
                } else {
                    mUnk_6f0 = MapRandomBelow(120) + 1320;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateRandomEffectState(Vec3 *velocity) {
    Unk0206a318C recordEffect;
    Unk0206a318C effect;
    Vec3 position;
    u32 choice;
    switch (mStep) {
        case 0:
            ResetCaptureCount();
            FaceHeading();
            if (vfunc_76()->y > 0) {
                mStep = 1;
            } else {
                mStep = 2;
            }
            break;
        case 1:
            if (vfunc_76()->y > 0) {
                ApplyFall(velocity);
            } else {
                PlayWazaSound(gWazaSound, 0x203f);
                func_020448fc(1);
                mStep = 2;
            }
            break;
        case 2:
            PlaySpeciesStreamSound();
            func_020426a4();
            SetAnimation(3);
            mStateTimer = mRecord->mUnk_28->mEffectDelayFrameCount;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                recordEffect.mUnk_00 = 0;
                recordEffect.mUnk_04 = 0;
                SpawnRecordEffect(&recordEffect, GetFacing(), 0, 0);
                mStep = 10;
            }
            break;
        case 10:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                mUnk_6f3 = 0;
                choice = MapRandomBelow(3);
                if (choice == mUnk_6f2) {
                    choice++;
                    if ((s32) choice >= 3) {
                        choice = 0;
                    }
                }
                mUnk_6f2 = choice;
                if (vfunc_4() == 7) {
                    mUnk_6f0 = MapRandomBelow(60) + 600;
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
                    if (vfunc_4() == 8) {
                        mUnk_6f0 = MapRandomBelow(60) + 3600;
                    } else {
                        mUnk_6f0 = MapRandomBelow(120) + 840;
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
                position = *vfunc_76();
                SpawnKindFlagEffect(&effect, this, choice, &position, 0, 0xffff);
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateStartEffectSeriesState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                mUnk_704 = 75;
                mUnk_706 = 1;
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateSpawnFlanksState(Vec3 *velocity) {
    Vec3 leftPoint;
    Vec3 rightPoint;
    UnkStruct_020346f0 *spawned;
    const Vec3 &focus = GetFocusPosition(this);
    s32 focusX = focus.x;
    focusX = (s64) focusX;
    s32 focusZ = focus.z;
    s32 spacing = mRecord->mSize;
    spacing = (spacing + spacing / 2 + 128) << 9;
    switch (mStep) {
        case 0:
            PlaySpeciesStreamSound();
            SetAnimation(5);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SetVec(&leftPoint, focusX - spacing, 0, focusZ);
                spawned = func_02040140(this, 82, &leftPoint, WrapRadians(GetPointHeading(&leftPoint) + 12868));
                if (spawned != NULL) {
                    spawned->PlaySpeciesStreamSound();
                    if ((mUnk_418 & 0x20000) != 0) {
                        spawned->mUnk_418 |= 0x20000;
                    } else {
                        spawned->mUnk_418 &= ~0x20000;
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
                spawned = func_02040140(this, 82, &rightPoint, WrapRadians(GetPointHeading(&rightPoint) + 12868));
                if (spawned != NULL) {
                    spawned->PlaySpeciesStreamSound();
                    if ((mUnk_418 & 0x20000) != 0) {
                        spawned->mUnk_418 |= 0x20000;
                    } else {
                        spawned->mUnk_418 &= ~0x20000;
                    }
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateAimedEffectState(Vec3 *velocity) {
    Vec3 direction;
    Unk0206a318C effect;
    u32 effectId;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            func_020426a4();
            direction = GetAngleVector(mHeading);
            Vec3 facingPos = GetFacingPointPosition(GetFacing());
            if (vfunc_4() == 141) {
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
                StopAllEffectsByOwner(&mUnk_2f8->mUnk_19b0, (s32) this);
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
            mRecordEffect.mUnk_00 = effect.mUnk_00;
            mRecordEffect.mUnk_04 = effect.mUnk_04;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                if (vfunc_4() == 141) {
                    mUnk_6f0 = 420;
                } else {
                    mUnk_6f0 = 480;
                }
                SetState(2);
            }
            break;
    }
}

s32 Pokemon::func_v70(s32 a, s32 b) {
    if (mUnk_4a0 == 2) {
        return 0;
    }
    if (Character::func_v70(a, b) != 0) {
        return 1;
    }
    switch (mUnk_618) {
        case 21:
        case 79:
        case 80:
        case 81:
        case 82:
            return 0;
    }
    return 1;
}

void Pokemon::vfunc_14() {
    s32 x;
    Vec3 v;
    Vec3 w;
    s32 y;
    s32 z;
    s32 t;
    if (MapAccess::mUnk_00 == NULL) {
        return;
    }
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (((UnkStruct_020346f0 *) this)->IsLargeSize() != 0) {
            t = 24;
        } else if (((UnkStruct_020346f0 *) this)->IsSmallSize() != 0) {
            t = 10;
        } else {
            t = 16;
        }
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    } else {
        s32 p = mUnk_4b8->mUnk_09;
        s32 q = mUnk_4b8->mUnk_0a;
        s32 k = mUnk_4b8->mUnk_0b;
        z = k;
        if ((u32) ((UnkStruct_020346f0 *) this)->GetFacing() >= 2) {
            p = -p;
        }
        x = p + (Billboard::mUnk_2a0.mOffsetX >> 8) << 9;
        y = q - (Billboard::mUnk_2a0.mOffsetY >> 8) << 9;
        z <<= 9;
        t = mUnk_4b8->mSize;
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    }
    SetVec(&v, x, y, z);
    w = *vfunc_08();
    AddToVec(&v, &w);
    Unk02040018F r = GetMapScreenPosition(&this->MapAccess::mUnk_00, &v);
    TPTarget::mUnk_18 = r.mUnk_00;
    TPTarget::mUnk_1c = r.mUnk_04;
    TPTarget::mUnk_20 = v.z;
}

#pragma thumb off
