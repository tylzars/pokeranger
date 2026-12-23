#pragma thumb off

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
#include "main/code_0201dba4.h"

// Input length that separates no movement from movement.
#define PLAYER_INPUT_MIN_LENGTH 0x2aa

struct PlayerVec3 : public Vec3 {
    PlayerVec3(const Vec3 &a) {
        x = a.x;
        y = a.y;
        z = a.z;
    }
};

static inline Vec3 ComputeSteeredVelocity(Player *character, Vec3 *direction, const s32 &accel, const s32 &decel,
                                          s32 accelScale, s32 decelScale) {
    Vec3 velocity;
    Vec3 forward;
    Vec3 sideways;
    Vec3 axis;
    Vec3 velocityCopy;
    Vec3 along;
    Vec3 axisAgain;
    s32 addition = MUL_FIXED12_ROUNDED(accel, accelScale);
    s32 brake = (decel * decelScale) >> 12;
    if (brake <= 0) {
        if (decel <= 0 || decelScale <= 0) {
            brake = 0;
        } else {
            brake = 1;
        }
    }
    CopyPlayerVelocity(&velocity, &character->mVelocity);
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
    AddToVec(&forward, sideways);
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
    CopyVec(dest, &source);
}

static inline void SubtractPlayerVecValue(Vec3 *vector, const PlayerVec3 &amount) {
    SubtractFromVec(vector, amount);
}

static inline Vec3 *ScalePlayerVecValue(const PlayerVec3 &vector, s32 scale) {
    return ScaleVec((Vec3 *) &vector, scale);
}

static inline Vec3 GetTidePointOrSame(Map *map, const Vec3 &position) {
    MapSpecial *special = map->mSpecial;
    return special == NULL ? position : special->GetTidePoint(&position);
}

static inline Vec3 GetStateHeadingVector(s32 heading) {
    s32 sine;
    sine = LookupSin(heading);
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    direction.z = -LookupCos(heading);
    return direction;
}

void Player::UpdateCurrentState() {
    s32 rideRate;
    s32 value;
    Vec3 input;
    s32 inputLength;
    s32 heading;
    s32 playRate;
    s32 decelOrSpeed;
    if (mKind == 1) {
        NopPlayerUpdate();
    }
    if (mControl != 0) {
        mPlayerPad.mHeldInputIgnored = 1;
    }
    if (mControl != 0 && mKind == 1) {
        gModeMgr->SetHpGaugeEnabled(0);
    }
    if (ShouldSkipUpdate(this) != 0) {
        return;
    }
    UpdateCharacterTintAndEffects(this);
    mUpdateFrames = mUpdateFrames + 1;
    UpdateNpcCollision();
    UpdateNoHitTimers();
    ClearToonShaded();
    UpdateHoldTimer();
    if (mUpdateHeld != 0) {
        return;
    }
    UpdateOccasionalMotion();
    mCollisionPush.z = 0;
    mCollisionPush.y = mCollisionPush.z;
    mCollisionPush.x = mCollisionPush.y;
    GetHeading();
    mCollisionBits = GetProbeNonFlowCollisionAt(*this, GetPosition());
    Character::UpdateVelocity();
    s32 moveX = GetCharacterMoveX(this);
    SetVec(&input, moveX, 0, -GetCharacterMoveY(this));
    inputLength = GetVecLengthXZ(&input);
    Vec3 direction;
    direction.x = direction.y = direction.z = 0;
    if (inputLength < PLAYER_INPUT_MIN_LENGTH) {
        direction.x = direction.y = direction.z = 0;
    } else {
        CopyVec(&direction, &input);
        NormalizeVecXZ(&direction);
    }
    if (mKind == 1) {
        mKindBits = 1;
    } else if (mKind == 2 && mPartyIndex != -1) {
        mKindBits = 4;
    } else {
        mKindBits = 2;
    }
    if (mRideKind == 4) {
        s32 moveHeading;
        if (TryGetCameraMoveHeading(&moveHeading) == 0) {
            moveHeading = GetMoveInputHeading();
        }
        TurnCharacterTowardHeading(this, moveHeading);
    }
    heading = mCharacterHeading;
    SetCharacterHeading(this, heading);
    if (mRideKind != 0 && mRideAnimator.mBillboard != 0) {
        SetRideHeading(heading);
    }
    if (mControl != 0 && inputLength < PLAYER_INPUT_MIN_LENGTH) {
        ClearVelocity();
    }
    if ((mCharacterFlags & 0x800) == 0 && inputLength > PLAYER_INPUT_MIN_LENGTH) {
        mTurnPerFrame = 0x6488;
        TurnCharacterTowardHeading(this, GetMoveInputHeading());
        mTurnPerFrame = mBaseTurnPerFrame;
    }
    playRate = 0x1000;
    rideRate = playRate;
    if (mRideKind == 0 || mRideAnimator.mBillboard == 0) {
        if (TryStartJump() == 0 && TryJumpDown() == 0 && TryStartFall() == 0 && TryUseLadder() == 0) {
            TryEnterState63();
        }
    }
    mSpawnedOnLadder = FALSE;
    s32 terrain = GetProbeTerrainAt(*this, GetPosition());
    s32 accelScale = GetTerrainAccelScale(&mAccessMap, terrain);
    decelOrSpeed = GetTerrainDecelScale(&mAccessMap, terrain);
    s32 prevState = mState;
    switch (prevState) {
        case 0:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        case PLAYER_STATE_REST:
        case PLAYER_STATE_SECOND_POSE:
            SetCharacterTurnEnabled(this, TRUE);
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (mRideKind != 0) {
                EnterState20();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterState26();
            } else if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                EnterState3();
            }
            break;
        case PLAYER_STATE_TURN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (mRideKind != 0) {
                EnterState20();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterState26();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH) {
                EnterRestState();
            } else {
                value = GetHeading();
                if (value == GetMoveInputHeading()) {
                    EnterWalkState();
                }
            }
            break;
        case PLAYER_STATE_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mWalkAccel, mWalkDecel, accelScale, decelOrSpeed));
            decelOrSpeed = VEC_Mag(&mVelocity);
            if (decelOrSpeed > 0 && decelOrSpeed > mWalkSpeedMax) {
                decelOrSpeed = mWalkSpeedMax;
                ResizeVec(&mVelocity, decelOrSpeed);
            }
            if (mRideKind != 0) {
                EnterState21();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH || mStatusValues.mSleepStatus != 0) {
                EnterRestState();
            } else if (inputLength >= 0x1000 && decelOrSpeed == mWalkSpeedMax) {
                EnterState5();
            }
            break;
        case PLAYER_STATE_RUN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & 0xe000) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind != 0) {
                EnterState21();
            } else if (inputLength < 0x1000 || mStatusValues.mSleepStatus != 0) {
                EnterState6();
            } else {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 speedCap = MUL_FIXED12_ROUNDED(mRunSpeedMax, inputLength);
                    if (value > speedCap) {
                        ResizeVec(&mVelocity, speedCap);
                    }
                }
            }
            break;
        case PLAYER_STATE_RUN_DECEL:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if (inputLength < 0x1000 || mStatusValues.mSleepStatus != 0) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 decelAmount = (mRunDecel * decelOrSpeed) >> 12;
                    if (decelAmount <= 0) {
                        if (mRunDecel <= 0 || decelOrSpeed <= 0) {
                            decelAmount = 0;
                        } else {
                            decelAmount = 1;
                        }
                    }
                    value = value - decelAmount;
                    if (value < 0) {
                        value = 0;
                    }
                    ResizeVec(&mVelocity, value);
                }
                if (value <= mWalkSpeedMax) {
                    EnterWalkState();
                }
            } else {
                EnterState5();
            }
            break;
        case PLAYER_STATE_LADDER:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if (mStatusValues.mSleepStatus != 0) {
                break;
            }
            if (IsAtLadderTop() != 0) {
                ClearVelocity();
                EnterLadderUpState();
                break;
            }
            if (IsOffLadder(this) != 0) {
                ClearVelocity();
                if (mPrevPos.z < GetPosition()->z) {
                    SetCharacterHeading(this, 0);
                }
                if (mKind == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                }
                EnterRestState();
                break;
            }
            if (inputLength <= PLAYER_INPUT_MIN_LENGTH) {
                ClearVelocity();
                playRate = 0;
                break;
            }
            value = (mPlayerParams->mLadderSpeed << 9) / 60;
            CopyPlayerVecValue(&mVelocity, *ScalePlayerVecValue(input, value));
            SetCharacterHeading(this, FX_Atan2(-input.x, -input.z));
            if (input.z > 0) {
                playRate = -((mPlayerParams->mLadderAnimRatePercent << 12) / 100);
            } else {
                playRate = (mPlayerParams->mLadderAnimRatePercent << 12) / 100;
            }
            break;
        case PLAYER_STATE_LADDER_UP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mPos.x = mLadderEndPos.x;
                mPos.y = mLadderEndPos.y;
                mPos.z = mLadderEndPos.z;
                if (mKind == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                }
                EnterRestState();
            }
            break;
        case PLAYER_STATE_LADDER_DOWN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mPos.x = mLadderEndPos.x;
                mPos.y = mLadderEndPos.y;
                mPos.z = mLadderEndPos.z;
                EnterLadderState();
                mFgmHandles[0].Play(GetLadderStepFgm(GetProbeTerrainAt(*this, GetPosition())));
            }
            break;
        case PLAYER_STATE_LADDER_WAIT:
        case PLAYER_STATE_LADDER_DOWN_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        case PLAYER_STATE_JUMP_START:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > mPlayerParams->mJumpData[mJumpKind].mStartDelayFrameCount) {
                mJumpHeight = 0;
                StartJumpFgm(mFgmHandles);
                EnterState39();
            }
            break;
        case PLAYER_STATE_JUMP:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != 0) {
                s32 waitFrames = mPlayerParams->mJumpData[mJumpKind].mUnk_08;
                if (waitFrames > 0) {
                    EnterStandLandingState(waitFrames);
                } else {
                    EnterRestState();
                }
            }
            break;
        case PLAYER_STATE_JUMP_DOWN:
        case 42:
            mTerrainEnabled = FALSE;
            ClearVelocity();
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - mJumpGravity;
                break;
            }
            mVerticalVelocity = 0;
            mPos.x = mLandingPos.x;
            mPos.y = mLandingPos.y;
            mPos.z = mLandingPos.z;
            EnterLandingState(mPlayerParams->mLandingFrameCount);
            break;
        case 43:
        case 44:
        case PLAYER_STATE_FALL:
        case PLAYER_STATE_DAMAGE_FALL:
            mTerrainEnabled = FALSE;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) != 0) {
                SetMotion(PLAYER_MOTION_FLY);
            }
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - mJumpGravity;
                break;
            }
            mVerticalVelocity = 0;
            if (mState == PLAYER_STATE_FALL) {
                break;
            }
            mPos.x = mLandingPos.x;
            mPos.y = mLandingPos.y;
            mPos.z = mLandingPos.z;
            if (mState == PLAYER_STATE_DAMAGE_FALL && mKind == 1) {
                ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
            }
            EnterLandingState(mPlayerParams->mLandingFrameCount);
            break;
        case PLAYER_STATE_LANDING:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & 0xe000) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_RIDE_DAMAGE:
        case PLAYER_STATE_DAMAGE:
        case 48:
        case 49:
        case PLAYER_STATE_PUSH_BACK:
            mTerrainEnabled = FALSE;
            mPushVelocityY = mPushVelocityY - mPushGravity;
            mVerticalVelocity = mPushVelocityY;
            mVelocity.x = mPushVelocityX;
            mVelocity.y = 0;
            mVelocity.z = mPushVelocityZ;
            value = mCollisionBits & 0xf6;
            if (mVerticalVelocity + GetPosition()->y > 0 && value == 0) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            ClearVelocity();
            mVerticalVelocity = 0;
            {
                Vec3 ground = *GetPosition();
                ground.y = 0;
                mPos.x = ground.x;
                mPos.y = ground.y;
                mPos.z = ground.z;
            }
            if (value != 0) {
                if ((value & 64) != 0) {
                    SetupFall();
                    EnterState45();
                } else {
                    SetupFallPastCells();
                    EnterState47();
                }
            } else if (mState == PLAYER_STATE_PUSH_BACK) {
                EnterState51();
            } else {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_PUSH_BACK_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > 60) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_RIDE_WAIT: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            Character *ridden = mRideHandle.GetCharacter();
            if (ridden != NULL && ridden->IsControlDone() == 0 && mStateFrames <= 300) {
                break;
            }
            if (ridden != NULL) {
                ridden->EnterState115();
                ridden->mCharacterFlags = ridden->mCharacterFlags | 0x200000;
            }
            EnterState19();
            break;
        }
        case PLAYER_STATE_LAPLACE_JUMP_ON:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != 0) {
                Character *ridden = mRideHandle.GetCharacter();
                if (ridden != NULL) {
                    ridden->EnterState115();
                    ridden->mCharacterFlags = ridden->mCharacterFlags | 0x200000;
                }
                EnterState19();
            }
            break;
        case PLAYER_STATE_RIDE_MOUNT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) == 0 && mAnimator.mAnimId != 1) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            if (mRideDataFile != NULL) {
                ReleaseDataFileRef(mRideDataFile);
                mRideDataFile = NULL;
            }
            if (mExtraBillboard != NULL) {
                FreeBillboard(gBillboardPool, mExtraBillboard);
                mExtraBillboard = NULL;
            }
            ResetBillboardAnimator(&mRideAnimator);
            EnterState20();
            break;
        case PLAYER_STATE_RIDE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != 0) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_LAPLACE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        case PLAYER_STATE_RIDE_STAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if (mRideKind == 4) {
                if (IsAtScreenEdgeOrHit() != 0) {
                    EnterState28();
                    MapSpecial *special = mAccessMap->mSpecial;
                    if (special != NULL) {
                        special->SlowDownScroll(1);
                    }
                } else {
                    MapParams *link = mAccessMap->mParams;
                    BOOL linkActive;
                    if (link != NULL) {
                        linkActive = link->mUseRide4 != 0 ? TRUE : FALSE;
                    } else {
                        linkActive = FALSE;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                EnterState21();
            }
            break;
        case PLAYER_STATE_RIDE_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & 0xe000) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind == 4) {
                if (IsAtScreenEdgeOrHit() != 0) {
                    EnterState28();
                } else {
                    MapParams *link = mAccessMap->mParams;
                    BOOL linkActive;
                    if (link != NULL) {
                        linkActive = link->mUseRide4 != 0 ? TRUE : FALSE;
                    } else {
                        linkActive = FALSE;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            if (inputLength >= 0x1000) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 speedCap = MUL_FIXED12_ROUNDED(mRunSpeedMax, inputLength);
                    if (value > speedCap) {
                        ResizeVec(&mVelocity, speedCap);
                        ResizeVec(&mVelocity, speedCap);
                    }
                }
            } else if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 walkCap = mWalkSpeedMax;
                    if (value > walkCap) {
                        ResizeVec(&mVelocity, walkCap);
                        ResizeVec(&mVelocity, walkCap);
                    }
                }
            } else {
                EnterState20();
            }
            break;
        case PLAYER_STATE_RIDE_SPIN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = WrapPlayerHeading(GetHeading() + 0x359);
            SetCharacterHeading(this, value);
            if (mCameraLookAtSet != 0) {
                value = 120 - mStateFrames;
                if (value < 1) {
                    EnterState20();
                    break;
                }
                Vec3 toGoal;
                toGoal.x = mCameraLookAtX;
                toGoal.y = mCameraLookAtY;
                toGoal.z = mCameraLookAtZ;
                SubtractPlayerVecValue(&toGoal, *GetPosition());
                toGoal.x = toGoal.x / value;
                toGoal.y = toGoal.y / value;
                toGoal.z = toGoal.z / value;
                CopyVec(&mVelocity, &toGoal);
            } else {
                ClearVelocity();
            }
            break;
        case PLAYER_STATE_SLEEP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStatusValues.mSleepStatus == 0) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) != 0) {
                StopPose();
            }
            break;
        case PLAYER_STATE_HELD_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mAnim.mFlags = mAnim.mFlags | ANIM_FLAG_PAUSED;
            }
            break;
        case PLAYER_STATE_ARRIVE_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if ((mCollisionBits & 6) != 0) {
                StartFallPastCells();
                SetCharacterTurnEnabled(this, TRUE);
                EnterState43();
            } else if (mStateFrames > 5) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        case PLAYER_STATE_WALK_IN: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = GetHeading();
            CopyVec(&mVelocity, &PlayerVec3(GetStateHeadingVector(value)));
            ScaleVec(&mVelocity, 0x222);
            if (mStateFrames > 60 || mStatusValues.mSleepStatus != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                ClearVelocity();
                EnterState6();
            }
            break;
        }
        case PLAYER_STATE_SLIDE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 30) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
                mDrawOffsetZ = -mRiseOffset;
            }
            if (mRiseOffset == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterState6();
            }
            break;
        case PLAYER_STATE_FADE_OUT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames >= 0 && mStateFrames <= 20) {
                mColorBlend = (((mStateFrames << 12) / 20) * 30) >> 12;
            }
            if (mStateFrames >= 20 && mStateFrames <= 40) {
                value = ((0x1000 - (((mStateFrames - 20) << 12) / 20)) * 30) >> 12;
                if (value > 0) {
                    mAlpha = value;
                } else {
                    SetHiddenByState(TRUE);
                }
            }
            break;
        case PLAYER_STATE_FADE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 30) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                if (mStateFrames >= 50 && mStateFrames <= 70) {
                    mColorBlend = ((0x1000 - (((mStateFrames - 50) << 12) / 20)) * 30) >> 12;
                }
                if (mStateFrames >= 30 && mStateFrames <= 50) {
                    value = ((((mStateFrames - 30) << 12) / 20) * 30) >> 12;
                    if (value > 0) {
                        mAlpha = value;
                        SetHiddenByState(FALSE);
                    } else {
                        SetHiddenByState(TRUE);
                    }
                }
            }
            if (mStateFrames > 70) {
                SetMotion(PLAYER_MOTION_WALK);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
            }
            mDrawOffsetZ = -mRiseOffset;
            if (mRiseOffset == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterState6();
            }
            break;
        case PLAYER_STATE_SPIN_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 120) {
                value = MUL_FIXED12_ROUNDED(DivideFixed(mStateFrames, 120), -1287) + 0x6b3;
            } else {
                value = 428;
            }
            heading = heading - value;
            SetCharacterHeading(this, heading);
            if (mStateFrames > 120) {
                value = WrapPlayerHeading(heading - 0x3244);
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
        case PLAYER_STATE_SPIN_OUT: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 60) {
                value = MUL_FIXED12_ROUNDED(DivideFixed(mStateFrames, 60), 0x507) + 428;
            } else {
                value = 0x6b3;
            }
            SetCharacterHeading(this, heading - value);
            PlayerVec3 toTide(GetTidePointOrSame(mAccessMap, *GetPosition()));
            SubtractPlayerVecValue(&toTide, *GetPosition());
            if (GetVecLengthXZ(&toTide) > 0) {
                toTide.y = 0;
                ResizeVec(&toTide, 136);
                CopyVec(&mVelocity, &toTide);
            }
            break;
        }
        case PLAYER_STATE_EXIT_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            SetCharacterHeading(this, 0);
            value = (mRiseHeight << 9) + 10240;
            if (mRiseOrEndDelayTimer != 0) {
                mRiseOrEndDelayTimer = mRiseOrEndDelayTimer - 1;
                if (mRiseOrEndDelayTimer == 0) {
                    SetMotion(PLAYER_MOTION_WALK);
                }
                mStateFrames = 0;
            } else if (mRiseOffset < value) {
                mRiseOffset = mRiseOffset + 0x155;
                if (mRiseOffset >= value) {
                    SetMotion(PLAYER_MOTION_STAND);
                }
            }
            if (mStateFrames == mHideOrStartDelay + 56) {
                SetHiddenByState(TRUE);
            }
            mDrawOffsetZ = -mRiseOffset;
            value = mTargetX - GetPosition()->x;
            if (value > mRiseOffset) {
                mDrawOffsetX = mRiseOffset;
            } else if (value < -mRiseOffset) {
                mDrawOffsetX = -mRiseOffset;
            } else {
                mDrawOffsetX = value;
            }
            break;
        case PLAYER_STATE_DELAYED_SLIDE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mHideOrStartDelay != 0) {
                mHideOrStartDelay = mHideOrStartDelay - 1;
                mStateFrames = 0;
            }
            if (mStateFrames < 81) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
                mDrawOffsetZ = -mRiseOffset;
            }
            if (mRiseOffset == 0) {
                SetMotion(PLAYER_MOTION_STAND);
                if (mRiseOrEndDelayTimer != 0) {
                    mRiseOrEndDelayTimer = mRiseOrEndDelayTimer - 1;
                } else {
                    SetCharacterTurnEnabled(this, TRUE);
                    EnterState6();
                }
            }
            mDrawOffsetZ = -mRiseOffset;
            break;
        case PLAYER_STATE_AUTO_RUN: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x2000;
            value = GetHeading();
            if (value > 0) {
                if (value < 0x1c47) {
                    value = 0x1c47;
                }
            } else if (value > -0x1c47) {
                value = -0x1c47;
            }
            if (inputLength < PLAYER_INPUT_MIN_LENGTH) {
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
            CopyVec(&mVelocity, &PlayerVec3(GetStateHeadingVector(value)));
            ScaleVec(&mVelocity, (mPlayerParams->mRunSpeedMax << 9) / 60);
            mState63VelocityZ = mState63VelocityZ + 142;
            if (mState63VelocityZ > 1280) {
                mState63VelocityZ = 1280;
            }
            mVelocity.z = mState63VelocityZ;
            break;
        }
        case PLAYER_STATE_FALL_HIDE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 30) {
                SetHiddenByState(TRUE);
            }
            break;
        case PLAYER_STATE_LAUNCH:
            mTerrainEnabled = FALSE;
            mJumpMoveSpeed = mJumpMoveSpeed - (mPlayerParams->mJumpMoveDecel << 9) / 3600;
            if (mJumpMoveSpeed > 0) {
                CopyPlayerVecValue(&mVelocity, mLandingPos);
                SubtractPlayerVecValue(&mVelocity, *GetPosition());
                mVelocity.y = 0;
                ResizeVec(&mVelocity, mJumpMoveSpeed);
                if (mJumpRiseSpeed > 0) {
                    s32 leftRatio = DivideFixed(mJumpMoveSpeed, (mPlayerParams->mJumpMoveDecel << 9) / 3600);
                    s32 riseRatio = DivideFixed(mJumpRiseSpeed, mJumpGravity);
                    s32 lead = leftRatio - riseRatio;
                    if (lead < 0) {
                        mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
                        SetMotion(PLAYER_MOTION_FALL);
                    } else {
                        s32 gravity = mJumpGravity;
                        s32 halfGravity = gravity / 2;
                        s32 halfRise = mJumpRiseSpeed / 2;
                        s32 leadSquared = MUL_FIXED12_ROUNDED(lead, lead);
                        s32 fallDrop = MUL_FIXED12_ROUNDED(halfGravity, leadSquared);
                        s32 riseGain = MUL_FIXED12_ROUNDED(halfRise, riseRatio);
                        if (fallDrop <= mJumpHeight + riseGain) {
                            mJumpRiseSpeed = mJumpRiseSpeed - gravity;
                        }
                    }
                    if (mJumpHeight > 40960) {
                        SetMotion(PLAYER_MOTION_FALL);
                    }
                } else {
                    mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
                    if (mMotion == PLAYER_MOTION_FALL) {
                        SetMotion(PLAYER_MOTION_FLY);
                    }
                }
                mJumpHeight = mJumpHeight + mJumpRiseSpeed;
                if (mJumpHeight < 0) {
                    mJumpHeight = 0;
                }
                mVerticalVelocity = mJumpHeight - GetPosition()->y;
                Vec3 travel;
                travel.x = mVelocity.x;
                travel.y = mVelocity.y;
                travel.z = mVelocity.z;
                if (VEC_Mag(&travel) > 0) {
                    NormalizeVec(&travel);
                    if (mMotion == PLAYER_MOTION_DAMAGE) {
                        SetHeading(FX_Atan2(travel.x, travel.z));
                    } else {
                        SetHeading(FX_Atan2(-travel.x, -travel.z));
                    }
                }
            } else {
                mVerticalVelocity = 0;
                ClearVelocity();
                mPos.x = mLandingPos.x;
                mPos.y = mLandingPos.y;
                mPos.z = mLandingPos.z;
                s32 noHitFrames = mPlayerParams->mJumpMoveInvincibleFrameCount;
                mInvincibleTimer = noHitFrames;
                if (noHitFrames > 0) {
                    mInvincible = TRUE;
                } else {
                    mInvincible = FALSE;
                }
                EnterLandingState(mPlayerParams->mLandingFrameCount);
            }
            break;
        case PLAYER_STATE_STAND_HOLD:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        case 11:
        case PLAYER_STATE_CATCH_HOLD:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        case PLAYER_STATE_DROP_WAIT:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (GetPosition()->y > 0) {
                EnterState15();
            }
            break;
        case PLAYER_STATE_DROP_FALL:
            mTerrainEnabled = FALSE;
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - (mPlayerParams->mGravity << 9) / 3600;
                break;
            }
            mVerticalVelocity = 0;
            {
                Vec3 ground = *GetPosition();
                ground.y = 0;
                mPos.x = ground.x;
                mPos.y = ground.y;
                mPos.z = ground.z;
            }
            EnterState16(mPlayerParams->mLandingFrameCount);
            break;
        case PLAYER_STATE_DROP_LAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & 0xe000) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterState14();
            }
            break;
        case PLAYER_STATE_CHARACTER_JUMP:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
    }
    mStateFrames = mStateFrames + 1;
    decelOrSpeed = VEC_Mag(&mVelocity);
    if (mTerrainEnabled != 0) {
        value = GetTerrainSpeedScale(&mAccessMap, terrain);
        if (mStatusValues.mSlowTimer != 0) {
            value = (value * 25) / 100;
        }
        if (value == 0x1000 && mMoveSpeedEasing == 0) {
            mMoveSpeed = decelOrSpeed;
        } else if (decelOrSpeed > 0) {
            s32 scaled = MUL_FIXED12_ROUNDED(decelOrSpeed, value);
            if (scaled < mSpeedEaseLimit) {
                mMoveSpeed = scaled;
            }
            s32 change = scaled - mMoveSpeed;
            if (change > 85) {
                mMoveSpeed = mMoveSpeed + 85;
                mMoveSpeedEasing = TRUE;
            } else if (change < -85) {
                mMoveSpeed = mMoveSpeed - 85;
                mMoveSpeedEasing = TRUE;
            } else {
                mMoveSpeed = scaled;
                mMoveSpeedEasing = FALSE;
            }
        } else {
            mMoveSpeed = 0;
        }
    } else {
        mMoveSpeed = decelOrSpeed;
    }
    mAnimator.mPlayRate = playRate;
    if (mRideKind != 0 && mRideAnimator.mBillboard != 0) {
        mRideAnimator.mPlayRate = rideRate;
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
    BOOL isJumping = TRUE;
    if (gPlayerStateFlags[mState].mFlags[12] == 0 && gPlayerStateFlags[prevState].mFlags[12] == 0) {
        isJumping = FALSE;
    }
    BOOL isOnLadder = TRUE;
    if (gPlayerStateFlags[(u32) mState].mFlags[13] == 0 && gPlayerStateFlags[prevState].mFlags[13] == 0) {
        isOnLadder = FALSE;
    }
    Vec3 trailPosition = *GetPosition();
    if (mState == PLAYER_STATE_JUMP_DOWN || mState == PLAYER_STATE_DAMAGE_FALL) {
        if (trailPosition.y > 0) {
            trailPosition.z = trailPosition.z - trailPosition.y;
        }
    }
    trailPosition.y = 0;
    AddTrailPoint(&gGameData->mParties[value], &trailPosition, isJumping, isOnLadder, 0);
}
