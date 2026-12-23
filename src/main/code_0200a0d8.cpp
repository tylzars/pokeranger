#include "main/code_0200a0d8.h"
#include "main/code_0200f410.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"
#include "main/code_0200db4c.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02047210.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_02004768.h"
#include "main/code_0200cc8c.h"
#include "types.h"
#include "main/code_0200cd7c.h"
#include "main/code_0205611c.h"

#pragma thumb off

struct PlayerVec3 : public Vec3 {
    PlayerVec3(const Vec3 &a) {
        x = a.x;
        y = a.y;
        z = a.z;
    }
};

static inline Vec3 ComputeSteeredVelocity(UnkStruct_02007bc4 *character, Vec3 *direction, const s32 &accel,
                                          const s32 &decel, s32 accelScale, s32 decelScale) {
    Vec3 velocity;
    Vec3 forward;
    Vec3 sideways;
    Vec3 axis;
    Vec3 velocityCopy;
    Vec3 along;
    Vec3 axisAgain;
    s32 addition = (s32) (((s64) accel * accelScale + 0x800) >> 12);
    s32 brake = (decel * decelScale) >> 12;
    if (brake <= 0) {
        if (decel <= 0 || decelScale <= 0) {
            brake = 0;
        } else {
            brake = 1;
        }
    }
    CopyPlayerVelocity(&velocity, &character->mUnk_650);
    s32 alongSpeed = GetPlayerVecDotProduct(&velocity, direction);
    CopyPlayerMoveVec(&axis, direction);
    SetScaledPlayerVec(&forward, &axis, alongSpeed);
    CopyPlayerMoveVec(&velocityCopy, &velocity);
    SetPlayerVecDifference(&sideways, &velocityCopy, &forward);
    if (alongSpeed < 0) {
        if (alongSpeed < -brake) {
            alongSpeed = alongSpeed + brake;
        } else {
            alongSpeed = 0;
        }
    }
    alongSpeed = alongSpeed + addition;
    CopyPlayerMoveVec(&axisAgain, direction);
    SetScaledPlayerVec(&along, &axisAgain, alongSpeed);
    CopyVec(&forward, &along);
    s32 sideSpeed = GetPlayerVecLength(&sideways);
    if (sideSpeed > brake) {
        sideSpeed -= brake;
        ResizeVec(&sideways, sideSpeed);
    } else if (sideSpeed >= -brake) {
        sideways.x = sideways.y = sideways.z = 0;
    } else {
        sideSpeed += brake;
        ResizeVec(&sideways, sideSpeed);
    }
    AddToVec(&forward, &sideways);
    s32 speed = GetPlayerVecLength(&forward);
    if (speed <= 0) {
        velocity.x = velocity.y = velocity.z = 0;
    } else {
        Vec3 *result = ResizeVec(&forward, speed);
        CopyVec(&velocity, result);
    }
    return velocity;
}

static inline void CopyPlayerVecValue(Vec3 *dest, const PlayerVec3 &source) {
    CopyVec(dest, (Vec3 *) &source);
}

static inline void SubtractPlayerVecValue(Vec3 *vector, const PlayerVec3 &amount) {
    SubtractFromVec(vector, (Vec3 *) &amount);
}

static inline Vec3 *ScalePlayerVecValue(const PlayerVec3 &vector, s32 scale) {
    return ScaleVec((Vec3 *) &vector, scale);
}

static inline Vec3 GetTidePointOrSame(Map *map, const Vec3 &position) {
    MapSpecial *special = map->mUnk_1ae0;
    return special == NULL ? position : special->GetTidePoint((Vec3 *) &position);
}

static inline Vec3 GetStateHeadingVector(s32 heading) {
    s32 sine;
    if (heading >= 0) {
        sine = gSinCosTable[(((heading << 16) / 0x6488) & 0xffff) >> 4 << 1];
    } else {
        sine = -gSinCosTable[(((-heading << 16) / 0x6488) & 0xffff) >> 4 << 1];
    }
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    if (heading < 0) {
        heading = -heading;
    }
    direction.z = -gSinCosTable[((((heading << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
    return direction;
}

void UnkStruct_02007bc4::func_0200a0d8() {
    s32 rideRate;
    s32 value;
    Vec3 input;
    s32 inputLength;
    s32 heading;
    s32 playRate;
    s32 decelOrSpeed;
    if (mUnk_48c == 1) {
        NopPlayerUpdate();
    }
    if (mUnk_464 != 0) {
        mUnk_4a9 = 1;
    }
    if (mUnk_464 != 0 && mUnk_48c == 1) {
        data_020f18c8->vfunc_104(0);
    }
    if (ShouldSkipUpdate(this) != 0) {
        return;
    }
    func_02004a24(this);
    mUnk_608 = mUnk_608 + 1;
    UpdateNpcCollision();
    UpdateNoHitTimers();
    ClearToonShaded();
    UpdateHoldTimer();
    if (mUnk_60e != 0) {
        return;
    }
    UpdateOccasionalMotion();
    mUnk_378 = 0;
    mUnk_374 = mUnk_378;
    mUnk_370 = mUnk_374;
    vfunc_138();
    mUnk_604 = GetProbeNonFlowCollisionAt(&mUnk_2fc, vfunc_130());
    func_02004768(this);
    s32 moveX = GetCharacterMoveX(this);
    SetVec(&input, moveX, 0, -GetCharacterMoveY(this));
    inputLength = GetVecLengthXZ(&input);
    Vec3 direction;
    direction.x = direction.y = direction.z = 0;
    if (inputLength < 0x2aa) {
        direction.x = direction.y = direction.z = 0;
    } else {
        CopyVec(&direction, &input);
        NormalizeVecXZ(&direction);
    }
    if (mUnk_48c == 1) {
        mUnk_2bc[0] = 1;
    } else if (mUnk_48c == 2 && mUnk_558 != -1) {
        mUnk_2bc[0] = 4;
    } else {
        mUnk_2bc[0] = 2;
    }
    if (mUnk_750 == 4) {
        s32 moveHeading;
        if (TryGetCameraMoveHeading(&moveHeading) == 0) {
            moveHeading = func_020051a8();
        }
        TurnCharacterTowardHeading(this, moveHeading);
    }
    heading = mUnk_3cc;
    SetCharacterHeading(this, heading);
    if (mUnk_750 != 0 && mUnk_6b8.mBillboard != 0) {
        SetRideHeading(heading);
    }
    if (mUnk_464 != 0 && inputLength < 0x2aa) {
        ClearVelocity();
    }
    if ((mUnk_418 & 0x800) == 0 && inputLength > 0x2aa) {
        mUnk_3dc = 0x6488;
        TurnCharacterTowardHeading(this, func_020051a8());
        mUnk_3dc = mUnk_630;
    }
    playRate = 0x1000;
    rideRate = playRate;
    if (mUnk_750 == 0 || mUnk_6b8.mBillboard == 0) {
        if (TryStartJump() == 0 && TryJumpDown() == 0 && TryStartFall() == 0 && TryUseLadder() == 0) {
            TryEnterState63();
        }
    }
    mUnk_60d = 0;
    s32 terrain = GetProbeTerrainAt(&mUnk_2fc, vfunc_130());
    s32 accelScale = GetTerrainAccelScale(&mUnk_2f8, terrain);
    decelOrSpeed = GetTerrainDecelScale(&mUnk_2f8, terrain);
    s32 prevState = mUnk_5f0;
    switch (prevState) {
        case 0:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            break;
        case 1:
        case 2:
            SetCharacterTurnEnabled(this, TRUE);
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            value = VEC_Mag(&mUnk_650);
            if (value > 0) {
                s32 decelAmount = (mUnk_63c * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mUnk_63c <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mUnk_650, value);
            }
            if (mUnk_750 != 0) {
                EnterState20();
            } else if (mUnk_5f4 != 0) {
                EnterState26();
            } else if (inputLength > 0x2aa) {
                EnterState3();
            }
            break;
        case 3:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            value = VEC_Mag(&mUnk_650);
            if (value > 0) {
                s32 decelAmount = (mUnk_63c * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mUnk_63c <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mUnk_650, value);
            }
            if (mUnk_750 != 0) {
                EnterState20();
            } else if (mUnk_5f4 != 0) {
                EnterState26();
            } else if (inputLength <= 0x2aa) {
                EnterRestState();
            } else {
                value = vfunc_138();
                if (value == func_020051a8()) {
                    EnterWalkState();
                }
            }
            break;
        case 4:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            CopyPlayerVecValue(&mUnk_650,
                               ComputeSteeredVelocity(this, &direction, mUnk_638, mUnk_63c, accelScale, decelOrSpeed));
            decelOrSpeed = VEC_Mag(&mUnk_650);
            if (decelOrSpeed > 0 && decelOrSpeed > mUnk_640) {
                decelOrSpeed = mUnk_640;
                ResizeVec(&mUnk_650, decelOrSpeed);
            }
            if (mUnk_750 != 0) {
                EnterState21();
            } else if (inputLength <= 0x2aa || mUnk_5f4 != 0) {
                EnterRestState();
            } else if (inputLength >= 0x1000 && decelOrSpeed == mUnk_640) {
                EnterState5();
            }
            break;
        case 5:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            if ((mUnk_60a & 15) == 0 && (mUnk_418 & 0xe000) == 0) {
                Map *map = mUnk_2f8;
                Vec3 *position = vfunc_130();
                SpawnStepEffects(map, position, vfunc_138());
            }
            CopyPlayerVecValue(&mUnk_650,
                               ComputeSteeredVelocity(this, &direction, mUnk_644, mUnk_648, accelScale, decelOrSpeed));
            if (mUnk_750 != 0) {
                EnterState21();
            } else if (inputLength < 0x1000 || mUnk_5f4 != 0) {
                EnterState6();
            } else {
                value = VEC_Mag(&mUnk_650);
                if (value > 0) {
                    s32 speedCap = (s32) (((s64) mUnk_64c * inputLength + 0x800) >> 12);
                    if (value > speedCap) {
                        ResizeVec(&mUnk_650, speedCap);
                    }
                }
            }
            break;
        case 6:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            if (inputLength < 0x1000 || mUnk_5f4 != 0) {
                value = VEC_Mag(&mUnk_650);
                if (value > 0) {
                    s32 decelAmount = (mUnk_648 * decelOrSpeed) >> 12;
                    if (decelAmount <= 0) {
                        if (mUnk_648 <= 0 || decelOrSpeed <= 0) {
                            decelAmount = 0;
                        } else {
                            decelAmount = 1;
                        }
                    }
                    value = value - decelAmount;
                    if (value < 0) {
                        value = 0;
                    }
                    ResizeVec(&mUnk_650, value);
                }
                if (value <= mUnk_640) {
                    EnterWalkState();
                }
            } else {
                EnterState5();
            }
            break;
        case 7:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            if (mUnk_5f4 != 0) {
                break;
            }
            if (IsAtLadderTop() != 0) {
                ClearVelocity();
                EnterLadderUpState();
                break;
            }
            if (IsOffLadder(this) != 0) {
                ClearVelocity();
                if (mUnk_390.z < vfunc_130()->z) {
                    SetCharacterHeading(this, 0);
                }
                if (mUnk_48c == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mUnk_558]);
                }
                EnterRestState();
                break;
            }
            if (inputLength <= 0x2aa) {
                ClearVelocity();
                playRate = 0;
                break;
            }
            value = (mUnk_62c->mUnk_84 << 9) / 60;
            CopyPlayerVecValue(&mUnk_650, *ScalePlayerVecValue(input, value));
            SetCharacterHeading(this, FX_Atan2(-input.x, -input.z));
            if (input.z > 0) {
                playRate = -((mUnk_62c->mUnk_86 << 12) / 100);
            } else {
                playRate = (mUnk_62c->mUnk_86 << 12) / 100;
            }
            break;
        case 34:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) != 0) {
                mUnk_384 = mUnk_738.x;
                mUnk_388 = mUnk_738.y;
                mUnk_38c = mUnk_738.z;
                if (mUnk_48c == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mUnk_558]);
                }
                EnterRestState();
            }
            break;
        case 35:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) != 0) {
                mUnk_384 = mUnk_738.x;
                mUnk_388 = mUnk_738.y;
                mUnk_38c = mUnk_738.z;
                EnterLadderState();
                mUnk_508[0].Play(GetLadderStepFgm(GetProbeTerrainAt(&mUnk_2fc, vfunc_130())));
            }
            break;
        case 30:
        case 31:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            break;
        case 38:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a > *(u16 *) ((u8 *) mUnk_62c + mUnk_704 * 12 + 0x66)) {
                mUnk_710 = 0;
                StartJumpFgm(mUnk_508);
                EnterState39();
            }
            break;
        case 39:
            mUnk_600 = FALSE;
            if (UpdateJump() != 0) {
                u32 waitFrames = *(u16 *) ((u8 *) mUnk_62c + mUnk_704 * 12 + 0x6c);
                if ((s32) waitFrames > 0) {
                    EnterStandLandingState(waitFrames);
                } else {
                    EnterRestState();
                }
            }
            break;
        case 41:
        case 42:
            mUnk_600 = FALSE;
            ClearVelocity();
            value = mUnk_65c + vfunc_130()->y;
            if (value > 0) {
                mUnk_65c = mUnk_65c - mUnk_70c;
                break;
            }
            mUnk_65c = 0;
            mUnk_384 = mUnk_724;
            mUnk_388 = mUnk_728;
            mUnk_38c = mUnk_72c;
            EnterLandingState(mUnk_62c->mUnk_68[1].mUnk_0a);
            break;
        case 43:
        case 44:
        case 45:
        case 47:
            mUnk_600 = FALSE;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) != 0) {
                SetMotion(PLAYER_MOTION_FLY);
            }
            value = mUnk_65c + vfunc_130()->y;
            if (value > 0) {
                mUnk_65c = mUnk_65c - mUnk_70c;
                break;
            }
            mUnk_65c = 0;
            if (mUnk_5f0 == 45) {
                break;
            }
            mUnk_384 = mUnk_724;
            mUnk_388 = mUnk_728;
            mUnk_38c = mUnk_72c;
            if (mUnk_5f0 == 47 && mUnk_48c == 1) {
                ReturnRecalledFollowers(&gGameData->mParties[mUnk_558]);
            }
            EnterLandingState(mUnk_62c->mUnk_68[1].mUnk_0a);
            break;
        case 40:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a == 1 && (mUnk_418 & 0xe000) == 0) {
                StartLandingFgm(mUnk_508);
                Map *map = mUnk_2f8;
                NopSpawnLandingEffects(map, vfunc_130());
            }
            if ((u32) mUnk_60a >= mUnk_730) {
                EnterRestState();
            }
            break;
        case 23:
        case 46:
        case 48:
        case 49:
        case 50:
            mUnk_600 = FALSE;
            mUnk_624 = mUnk_624 - mUnk_61c;
            mUnk_65c = mUnk_624;
            mUnk_650.x = mUnk_620;
            mUnk_650.y = 0;
            mUnk_650.z = mUnk_628;
            value = mUnk_604 & 0xf6;
            if (mUnk_65c + vfunc_130()->y > 0 && value == 0) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            ClearVelocity();
            mUnk_65c = 0;
            {
                Vec3 ground = *vfunc_130();
                ground.y = 0;
                mUnk_384 = ground.x;
                mUnk_388 = ground.y;
                mUnk_38c = ground.z;
            }
            if (value != 0) {
                if ((value & 64) != 0) {
                    SetupFall();
                    EnterState45();
                } else {
                    SetupFallPastCells();
                    EnterState47();
                }
            } else if (mUnk_5f0 == 50) {
                EnterState51();
            } else {
                EnterRestState();
            }
            break;
        case 51:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a > 60) {
                EnterRestState();
            }
            break;
        case 18: {
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            Unk02003260A *ridden = IsCharacterHandleValid(&mUnk_754) != 0 ? mUnk_754.mCharacter : NULL;
            if (ridden != NULL && ridden->vfunc_b0() == 0 && mUnk_60a <= 300) {
                break;
            }
            if (ridden != NULL) {
                ridden->vfunc_cc();
                ridden->mUnk_418 = ridden->mUnk_418 | 0x200000;
            }
            EnterState19();
            break;
        }
        case 24:
            mUnk_600 = FALSE;
            if (UpdateJump() != 0) {
                Unk02003260A *ridden = IsCharacterHandleValid(&mUnk_754) != 0 ? mUnk_754.mCharacter : NULL;
                if (ridden != NULL) {
                    ridden->vfunc_cc();
                    ridden->mUnk_418 = ridden->mUnk_418 | 0x200000;
                }
                EnterState19();
            }
            break;
        case 19:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) == 0 && mUnk_68c.mAnimId != 1) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            if (mUnk_760 != NULL) {
                ReleaseDataFileRef(mUnk_760);
                mUnk_760 = NULL;
            }
            if (mUnk_6e0 != NULL) {
                FreeBillboard(gBillboardPool, mUnk_6e0);
                mUnk_6e0 = NULL;
            }
            ResetBillboardAnimator(&mUnk_6b8);
            EnterState20();
            break;
        case 22:
            mUnk_600 = TRUE;
            if (UpdateJump() != 0) {
                EnterRestState();
            }
            break;
        case 25:
            mUnk_600 = TRUE;
            if (UpdateJump() != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        case 20:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if (mUnk_750 == 4) {
                if (IsAtScreenEdgeOrHit() != 0) {
                    EnterState28();
                    MapSpecial *special = mUnk_2f8->mUnk_1ae0;
                    if (special != NULL) {
                        special->SlowDownScroll(1);
                    }
                } else {
                    Unk02003260P *link = mUnk_2f8->mUnk_1a68;
                    s32 linkActive;
                    if (link != NULL) {
                        linkActive = link->mUnk_16 != 0 ? 1 : 0;
                    } else {
                        linkActive = 0;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            value = VEC_Mag(&mUnk_650);
            if (value > 0) {
                s32 decelAmount = (mUnk_63c * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mUnk_63c <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mUnk_650, value);
            }
            if (inputLength > 0x2aa) {
                EnterState21();
            }
            break;
        case 21:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if ((mUnk_60a & 15) == 0 && (mUnk_418 & 0xe000) == 0) {
                Map *map = mUnk_2f8;
                Vec3 *position = vfunc_130();
                SpawnStepEffects(map, position, vfunc_138());
            }
            CopyPlayerVecValue(&mUnk_650,
                               ComputeSteeredVelocity(this, &direction, mUnk_644, mUnk_648, accelScale, decelOrSpeed));
            if (mUnk_750 == 4) {
                if (IsAtScreenEdgeOrHit() != 0) {
                    EnterState28();
                } else {
                    Unk02003260P *link = mUnk_2f8->mUnk_1a68;
                    s32 linkActive;
                    if (link != NULL) {
                        linkActive = link->mUnk_16 != 0 ? 1 : 0;
                    } else {
                        linkActive = 0;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            if (inputLength >= 0x1000) {
                value = VEC_Mag(&mUnk_650);
                if (value > 0) {
                    s32 speedCap = (s32) (((s64) mUnk_64c * inputLength + 0x800) >> 12);
                    if (value > speedCap) {
                        ResizeVec(&mUnk_650, speedCap);
                        ResizeVec(&mUnk_650, speedCap);
                    }
                }
            } else if (inputLength > 0x2aa) {
                value = VEC_Mag(&mUnk_650);
                if (value > 0) {
                    s32 walkCap = mUnk_640;
                    if (value > walkCap) {
                        ResizeVec(&mUnk_650, walkCap);
                        ResizeVec(&mUnk_650, walkCap);
                    }
                }
            } else {
                EnterState20();
            }
            break;
        case 28:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            value = vfunc_138() + 0x359;
            if (value > 0x3244) {
                value = value - ((value + 0x3244) / 0x6488) * 0x6488;
            } else if (value < -0x3244) {
                value = ((((value < 0) ? -value : value) + 0x3244) / 0x6488) * 0x6488 + value;
            }
            SetCharacterHeading(this, value);
            if (mUnk_7fc != 0) {
                value = 120 - mUnk_60a;
                if (value < 1) {
                    EnterState20();
                    break;
                }
                Vec3 toGoal;
                toGoal.x = mUnk_7f0;
                toGoal.y = mUnk_7f4;
                toGoal.z = mUnk_7f8;
                SubtractPlayerVecValue(&toGoal, *vfunc_130());
                toGoal.x = toGoal.x / value;
                toGoal.y = toGoal.y / value;
                toGoal.z = toGoal.z / value;
                CopyVec(&mUnk_650, &toGoal);
            } else {
                ClearVelocity();
            }
            break;
        case 26:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_5f4 == 0) {
                EnterRestState();
            }
            break;
        case 9:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) != 0) {
                func_020082d4();
            }
            break;
        case 10:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (IsAnimEnding(mUnk_2a8, mUnk_38) != 0) {
                mUnk_2b7 = mUnk_2b7 | ANIM_FLAG_PAUSED;
            }
            break;
        case 52:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if ((mUnk_604 & 6) != 0) {
                StartFallPastCells();
                SetCharacterTurnEnabled(this, TRUE);
                EnterState43();
            } else if (mUnk_60a > 5) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        case 53: {
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            value = vfunc_138();
            CopyVec(&mUnk_650, &PlayerVec3(GetStateHeadingVector(value)));
            ScaleVec(&mUnk_650, 0x222);
            if (mUnk_60a > 60 || mUnk_5f4 != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                ClearVelocity();
                EnterState6();
            }
            break;
        }
        case 55:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a < 30) {
                func_02004204(TRUE);
            } else {
                func_02004204(FALSE);
                mUnk_734 -= 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
                mUnk_678 = -mUnk_734;
            }
            if (mUnk_734 == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterState6();
            }
            break;
        case 56:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a >= 0 && mUnk_60a <= 20) {
                mUnk_702 = (((mUnk_60a << 12) / 20) * 30) >> 12;
            }
            if (mUnk_60a >= 20 && mUnk_60a <= 40) {
                value = ((0x1000 - (((mUnk_60a - 20) << 12) / 20)) * 30) >> 12;
                if (value > 0) {
                    mUnk_41f = value;
                } else {
                    func_02004204(TRUE);
                }
            }
            break;
        case 57:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a < 30) {
                func_02004204(TRUE);
            } else {
                func_02004204(FALSE);
                if (mUnk_60a >= 50 && mUnk_60a <= 70) {
                    mUnk_702 = ((0x1000 - (((mUnk_60a - 50) << 12) / 20)) * 30) >> 12;
                }
                if (mUnk_60a >= 30 && mUnk_60a <= 50) {
                    value = ((((mUnk_60a - 30) << 12) / 20) * 30) >> 12;
                    if (value > 0) {
                        mUnk_41f = value;
                        func_02004204(FALSE);
                    } else {
                        func_02004204(TRUE);
                    }
                }
            }
            if (mUnk_60a > 70) {
                SetMotion(PLAYER_MOTION_WALK);
                mUnk_734 -= 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
            }
            mUnk_678 = -mUnk_734;
            if (mUnk_734 == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterState6();
            }
            break;
        case 58:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a < 120) {
                value = (s32) (((s64) DivideFixed(mUnk_60a, 120) * -1287 + 0x800) >> 12) + 0x6b3;
            } else {
                value = 428;
            }
            heading = heading - value;
            SetCharacterHeading(this, heading);
            if (mUnk_60a > 120) {
                value = heading - 0x3244;
                if (value > 0x3244) {
                    value = value - ((value + 0x3244) / 0x6488) * 0x6488;
                } else if (value < -0x3244) {
                    value = ((((value < 0) ? -value : value) + 0x3244) / 0x6488) * 0x6488 + value;
                }
                if (value < 0) {
                    value = -value;
                }
                if (value < 0xc91) {
                    SetCharacterTurnEnabled(this, TRUE);
                    SetCharacterHeading(this, 0x3244);
                    EnterRestState();
                }
            }
            break;
        case 59: {
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a < 60) {
                value = (s32) (((s64) DivideFixed(mUnk_60a, 60) * 0x507 + 0x800) >> 12) + 428;
            } else {
                value = 0x6b3;
            }
            SetCharacterHeading(this, heading - value);
            PlayerVec3 toTide(GetTidePointOrSame(mUnk_2f8, *vfunc_130()));
            SubtractPlayerVecValue(&toTide, *vfunc_130());
            if (GetVecLengthXZ(&toTide) > 0) {
                toTide.y = 0;
                ResizeVec(&toTide, 136);
                CopyVec(&mUnk_650, &toTide);
            }
            break;
        }
        case 60:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            SetCharacterHeading(this, 0);
            value = (mUnk_6fc << 9) + 10240;
            if (mUnk_6fe != 0) {
                mUnk_6fe = mUnk_6fe - 1;
                if (mUnk_6fe == 0) {
                    SetMotion(PLAYER_MOTION_WALK);
                }
                mUnk_60a = 0;
            } else if (mUnk_734 < value) {
                mUnk_734 = mUnk_734 + 0x155;
                if (mUnk_734 >= value) {
                    SetMotion(PLAYER_MOTION_STAND);
                }
            }
            if (mUnk_60a == mUnk_700 + 56) {
                func_02004204(TRUE);
            }
            mUnk_678 = -mUnk_734;
            value = mUnk_6f0 - vfunc_130()->x;
            if (value > mUnk_734) {
                mUnk_670 = mUnk_734;
            } else if (value < -mUnk_734) {
                mUnk_670 = -mUnk_734;
            } else {
                mUnk_670 = value;
            }
            break;
        case 61:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_700 != 0) {
                mUnk_700 = mUnk_700 - 1;
                mUnk_60a = 0;
            }
            if (mUnk_60a < 81) {
                func_02004204(TRUE);
            } else {
                func_02004204(FALSE);
                mUnk_734 -= 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
                mUnk_678 = -mUnk_734;
            }
            if (mUnk_734 == 0) {
                SetMotion(PLAYER_MOTION_STAND);
                if (mUnk_6fe != 0) {
                    mUnk_6fe = mUnk_6fe - 1;
                } else {
                    SetCharacterTurnEnabled(this, TRUE);
                    EnterState6();
                }
            }
            mUnk_678 = -mUnk_734;
            break;
        case 63: {
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            playRate = 0x2000;
            value = vfunc_138();
            if (value > 0) {
                if (value < 0x1c47) {
                    value = 0x1c47;
                }
            } else if (value > -0x1c47) {
                value = -0x1c47;
            }
            if (inputLength < 0x2aa) {
                if (value > 0) {
                    value = value + 214;
                } else {
                    value = value - 214;
                }
                if (value > 0x3244) {
                    value = 0x3244;
                } else if (value < -0x3244) {
                    value = -0x3244;
                }
            }
            SetCharacterHeading(this, value);
            CopyVec(&mUnk_650, &PlayerVec3(GetStateHeadingVector(value)));
            ScaleVec(&mUnk_650, (mUnk_62c->mUnk_0e << 9) / 60);
            mUnk_660 = mUnk_660 + 142;
            if (mUnk_660 > 1280) {
                mUnk_660 = 1280;
            }
            mUnk_650.z = mUnk_660;
            break;
        }
        case 17:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a == 30) {
                func_02004204(TRUE);
            }
            break;
        case 37:
            mUnk_600 = FALSE;
            mUnk_664 = mUnk_664 - (mUnk_62c->mUnk_be << 9) / 3600;
            if (mUnk_664 > 0) {
                CopyPlayerVecValue(&mUnk_650, *(Vec3 *) &mUnk_724);
                SubtractPlayerVecValue(&mUnk_650, *vfunc_130());
                mUnk_650.y = 0;
                ResizeVec(&mUnk_650, mUnk_664);
                if (mUnk_708 > 0) {
                    s32 leftRatio = DivideFixed(mUnk_664, (mUnk_62c->mUnk_be << 9) / 3600);
                    s32 riseRatio = DivideFixed(mUnk_708, mUnk_70c);
                    s32 lead = leftRatio - riseRatio;
                    if (lead < 0) {
                        mUnk_708 = mUnk_708 - mUnk_70c;
                        SetMotion(PLAYER_MOTION_FALL);
                    } else {
                        s32 gravity = mUnk_70c;
                        s32 halfGravity = gravity / 2;
                        s32 halfRise = mUnk_708 / 2;
                        s32 leadSquared = (s32) (((s64) lead * lead + 0x800) >> 12);
                        s32 fallDrop = (s32) (((s64) halfGravity * leadSquared + 0x800) >> 12);
                        s32 riseGain = (s32) (((s64) halfRise * riseRatio + 0x800) >> 12);
                        if (fallDrop <= mUnk_710 + riseGain) {
                            mUnk_708 = mUnk_708 - gravity;
                        }
                    }
                    if (mUnk_710 > 40960) {
                        SetMotion(PLAYER_MOTION_FALL);
                    }
                } else {
                    mUnk_708 = mUnk_708 - mUnk_70c;
                    if (mUnk_67c == PLAYER_MOTION_FALL) {
                        SetMotion(PLAYER_MOTION_FLY);
                    }
                }
                mUnk_710 = mUnk_710 + mUnk_708;
                if (mUnk_710 < 0) {
                    mUnk_710 = 0;
                }
                mUnk_65c = mUnk_710 - vfunc_130()->y;
                Vec3 travel;
                travel.x = mUnk_650.x;
                travel.y = mUnk_650.y;
                travel.z = mUnk_650.z;
                if (VEC_Mag(&travel) > 0) {
                    NormalizeVec(&travel);
                    if (mUnk_67c == PLAYER_MOTION_DAMAGE) {
                        vfunc_134(FX_Atan2(travel.x, travel.z));
                    } else {
                        vfunc_134(FX_Atan2(-travel.x, -travel.z));
                    }
                }
            } else {
                mUnk_65c = 0;
                ClearVelocity();
                mUnk_384 = mUnk_724;
                mUnk_388 = mUnk_728;
                mUnk_38c = mUnk_72c;
                s32 noHitFrames = mUnk_62c->mUnk_c6;
                mUnk_618 = noHitFrames;
                if (noHitFrames > 0) {
                    mUnk_615 = TRUE;
                } else {
                    mUnk_615 = FALSE;
                }
                EnterLandingState(mUnk_62c->mUnk_68[1].mUnk_0a);
            }
            break;
        case 12:
            mUnk_600 = FALSE;
            mUnk_65c = 0;
            ClearVelocity();
            break;
        case 11:
        case 13:
            mUnk_600 = FALSE;
            mUnk_65c = 0;
            ClearVelocity();
            break;
        case 14:
            mUnk_600 = FALSE;
            mUnk_65c = 0;
            ClearVelocity();
            if (vfunc_130()->y > 0) {
                EnterState15();
            }
            break;
        case 15:
            mUnk_600 = FALSE;
            value = mUnk_65c + vfunc_130()->y;
            if (value > 0) {
                mUnk_65c = mUnk_65c - (mUnk_62c->mUnk_68[1].mUnk_08 << 9) / 3600;
                break;
            }
            mUnk_65c = 0;
            {
                Vec3 ground = *vfunc_130();
                ground.y = 0;
                mUnk_384 = ground.x;
                mUnk_388 = ground.y;
                mUnk_38c = ground.z;
            }
            EnterState16(mUnk_62c->mUnk_68[1].mUnk_0a);
            break;
        case 16:
            mUnk_600 = TRUE;
            mUnk_65c = 0;
            ClearVelocity();
            if (mUnk_60a == 1 && (mUnk_418 & 0xe000) == 0) {
                StartLandingFgm(mUnk_508);
                Map *map = mUnk_2f8;
                NopSpawnLandingEffects(map, vfunc_130());
            }
            if ((u32) mUnk_60a >= mUnk_730) {
                EnterState14();
            }
            break;
        case 32:
            mUnk_600 = FALSE;
            mUnk_65c = 0;
            ClearVelocity();
            break;
    }
    mUnk_60a = mUnk_60a + 1;
    decelOrSpeed = VEC_Mag(&mUnk_650);
    if (mUnk_600 != 0) {
        value = GetTerrainSpeedScale(&mUnk_2f8, terrain);
        if (mUnk_5fc != 0) {
            value = (value * 25) / 100;
        }
        if (value == 0x1000 && mUnk_668 == 0) {
            mUnk_66c = decelOrSpeed;
        } else if (decelOrSpeed > 0) {
            s32 scaled = (s32) (((s64) decelOrSpeed * value + 0x800) >> 12);
            if (scaled < mUnk_634) {
                mUnk_66c = scaled;
            }
            s32 change = scaled - mUnk_66c;
            if (change > 85) {
                mUnk_66c = mUnk_66c + 85;
                mUnk_668 = TRUE;
            } else if (change < -85) {
                mUnk_66c = mUnk_66c - 85;
                mUnk_668 = TRUE;
            } else {
                mUnk_66c = scaled;
                mUnk_668 = FALSE;
            }
        } else {
            mUnk_66c = 0;
        }
    } else {
        mUnk_66c = decelOrSpeed;
    }
    mUnk_68c.mPlayRate = playRate;
    if (mUnk_750 != 0 && mUnk_6b8.mBillboard != 0) {
        mUnk_6b8.mPlayRate = rideRate;
    }
    UpdateSounds();
    UpdateStatusTimers();
    value = GetPartyIndex();
    if (value == -1) {
        return;
    }
    if (GetMemberCharacter(&gGameData->mParties[value], 0) != this) {
        return;
    }
    s32 isJumping = 1;
    if (gPlayerStateFlags[mUnk_5f0].mFlags[12] == 0 && gPlayerStateFlags[prevState].mFlags[12] == 0) {
        isJumping = 0;
    }
    s32 isOnLadder = 1;
    if (gPlayerStateFlags[(u32) mUnk_5f0].mFlags[13] == 0 && gPlayerStateFlags[prevState].mFlags[13] == 0) {
        isOnLadder = 0;
    }
    Vec3 trailPosition = *vfunc_130();
    if (mUnk_5f0 == 41 || mUnk_5f0 == 47) {
        if (trailPosition.y > 0) {
            trailPosition.z = trailPosition.z - trailPosition.y;
        }
    }
    trailPosition.y = 0;
    AddTrailPoint(&gGameData->mParties[value], &trailPosition, isJumping, isOnLadder, 0);
}
