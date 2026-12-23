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
#include "main/sin_cos.h"

// Input length that separates no movement from movement.
#define PLAYER_INPUT_MIN_LENGTH 0x2aa

struct PlayerVec3 : public Vec3 {
    PlayerVec3(const Vec3 &source) {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

// Adds acceleration along the direction, brakes backward and sideways motion, and returns the new velocity.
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

// Runs once a frame: carries out the current state, then updates speed, sounds and the follow trail.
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
    if (mControl != NULL) {
        mPlayerPad.mHeldInputIgnored = 1;
    }
    if (mControl != NULL && mKind == 1) {
        gModeMgr->SetHpGaugeEnabled(FALSE);
    }
    if (ShouldSkipUpdate(this) != FALSE) {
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
    // Turn the move input into a flat direction, ignoring input that is too small.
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
    // One kind of ride steers by the camera when the camera gives a heading, and by the input otherwise.
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        s32 moveHeading;
        if (TryGetCameraMoveHeading(&moveHeading) == FALSE) {
            moveHeading = GetMoveInputHeading();
        }
        TurnCharacterTowardHeading(this, moveHeading);
    }
    heading = mCharacterHeading;
    SetCharacterHeading(this, heading);
    if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
        SetRideHeading(heading);
    }
    if (mControl != NULL && inputLength < PLAYER_INPUT_MIN_LENGTH) {
        ClearVelocity();
    }
    // Face the input direction at once, then restore the normal turn rate.
    if ((mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) == 0 && inputLength > PLAYER_INPUT_MIN_LENGTH) {
        mTurnPerFrame = RADIANS_FULL_TURN;
        TurnCharacterTowardHeading(this, GetMoveInputHeading());
        mTurnPerFrame = mBaseTurnPerFrame;
    }
    playRate = 0x1000;
    rideRate = playRate;
    if (mRideKind == PLAYER_RIDE_KIND_NONE || mRideAnimator.mBillboard == 0) {
        // Try the ways of jumping, falling, climbing and sliding in turn; only the first that starts counts.
        if (TryStartJump() == FALSE && TryJumpDown() == FALSE && TryStartFall() == FALSE && TryUseLadder() == FALSE) {
            TryEnterAutoRunState();
        }
    }
    mSpawnedOnLadder = FALSE;
    s32 terrain = GetProbeTerrainAt(*this, GetPosition());
    s32 accelScale = GetTerrainAccelScale(&mAccessMap, terrain);
    decelOrSpeed = GetTerrainDecelScale(&mAccessMap, terrain);
    s32 prevState = mState;
    switch (prevState) {
        // Held still.
        case 0:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        // Standing: slow to a stop, then get on the ride, fall asleep or set off.
        case PLAYER_STATE_REST:
        case PLAYER_STATE_SECOND_POSE:
            SetCharacterTurnEnabled(this, TRUE);
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                // Braking that rounds to nothing still takes off the smallest step.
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
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideStandState();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterSleepState();
            } else if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                EnterTurnState();
            }
            break;
        // Setting off: walking starts once the character has turned to face the input.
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
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideStandState();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterSleepState();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH) {
                EnterRestState();
            } else {
                value = GetHeading();
                if (value == GetMoveInputHeading()) {
                    EnterWalkState();
                }
            }
            break;
        // Walking: a full push at top walking speed breaks into a run.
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
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideWalkState();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH || mStatusValues.mSleepStatus != 0) {
                EnterRestState();
            } else if (inputLength >= 0x1000 && decelOrSpeed == mWalkSpeedMax) {
                EnterRunState();
            }
            break;
        // Running: steps throw up effects at regular intervals; easing off the input slows down.
        case PLAYER_STATE_RUN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideWalkState();
            } else if (inputLength < 0x1000 || mStatusValues.mSleepStatus != 0) {
                EnterRunDecelState();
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
        // Slowing from a run: walk once slow enough, or run again on a full push.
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
                EnterRunState();
            }
            break;
        // On a ladder: climb, or step off at either end.
        case PLAYER_STATE_LADDER:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if (mStatusValues.mSleepStatus != 0) {
                break;
            }
            if (IsAtLadderTop() != FALSE) {
                ClearVelocity();
                EnterLadderUpState();
                break;
            }
            if (IsOffLadder(this) != FALSE) {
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
        // Getting off a ladder: move to the end spot once the animation finishes.
        case PLAYER_STATE_LADDER_UP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mPos.x = mLadderEndPos.x;
                mPos.y = mLadderEndPos.y;
                mPos.z = mLadderEndPos.z;
                if (mKind == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                }
                EnterRestState();
            }
            break;
        // Getting onto a ladder.
        case PLAYER_STATE_LADDER_DOWN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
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
        // Jump wind-up.
        case PLAYER_STATE_JUMP_START:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > mPlayerParams->mJumpData[mJumpKind].mStartDelayFrameCount) {
                mJumpHeight = 0;
                StartJumpFgm(mFgmHandles);
                EnterJumpState();
            }
            break;
        // In the air from a jump; some jumps pause on landing.
        case PLAYER_STATE_JUMP:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != FALSE) {
                s32 waitFrames = mPlayerParams->mJumpData[mJumpKind].mLandingFrameCount;
                if (waitFrames > 0) {
                    EnterStandLandingState(waitFrames);
                } else {
                    EnterRestState();
                }
            }
            break;
        // Jumping down: fall straight onto the landing spot.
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
        // Falling: one of these states stops at the ground without landing.
        case 43:
        case 44:
        case PLAYER_STATE_FALL:
        case PLAYER_STATE_DAMAGE_FALL:
            mTerrainEnabled = FALSE;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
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
        // Landing: wait out the landing frames.
        case PLAYER_STATE_LANDING:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterRestState();
            }
            break;
        // Thrown by a hit: fly until reaching the ground or running into something.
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
            // Keep only the collision bits that end the flight.
            value = mCollisionBits &
                    (MAP_ATTRS_BLOCKED | MAP_ATTR_LADDER | MAP_ATTR_JUMP_DOWN | MAP_ATTR_FALL | MAP_ATTR_RECALL_LADDER);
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
                    // Running into something starts a fall; which kind depends on what was hit.
                    SetupFall();
                    EnterFallState();
                } else {
                    SetupFallPastCells();
                    EnterDamageFallState();
                }
            } else if (mState == PLAYER_STATE_PUSH_BACK) {
                EnterPushBackWaitState();
            } else {
                EnterRestState();
            }
            break;
        // Recovering on the ground.
        case PLAYER_STATE_PUSH_BACK_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > 60) {
                EnterRestState();
            }
            break;
        // Wait for the ride to be ready, for five seconds at most.
        case PLAYER_STATE_RIDE_WAIT: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            Character *ridden = mRideHandle.GetCharacter();
            if (ridden != NULL && ridden->IsControlDone() == FALSE && mStateFrames <= 300) {
                break;
            }
            if (ridden != NULL) {
                ridden->EnterOutOfPlayState();
                ridden->mCharacterFlags = ridden->mCharacterFlags | CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
            }
            EnterRideMountState();
            break;
        }
        // Jumping onto the ride.
        case PLAYER_STATE_LAPLACE_JUMP_ON:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != FALSE) {
                Character *ridden = mRideHandle.GetCharacter();
                if (ridden != NULL) {
                    ridden->EnterOutOfPlayState();
                    ridden->mCharacterFlags = ridden->mCharacterFlags | CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
                }
                EnterRideMountState();
            }
            break;
        // Getting on: once the animation ends, free the mounting data and take over the ride.
        case PLAYER_STATE_RIDE_MOUNT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) == FALSE && mAnimator.mAnimId != 1) {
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
            EnterRideStandState();
            break;
        case PLAYER_STATE_RIDE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != FALSE) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_LAPLACE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != FALSE) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        // Riding, not steering: slow down.
        case PLAYER_STATE_RIDE_STAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                if (IsAtScreenEdgeOrHit() != FALSE) {
                    EnterRideSpinState();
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
                EnterRideWalkState();
            }
            break;
        // Riding and steering: top speed depends on whether the input is pushed all the way.
        case PLAYER_STATE_RIDE_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                if (IsAtScreenEdgeOrHit() != FALSE) {
                    EnterRideSpinState();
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
                EnterRideStandState();
            }
            break;
        // Spinning out: turn round and round, drifting back to where the camera looks for two seconds.
        case PLAYER_STATE_RIDE_SPIN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = WrapPlayerHeading(GetHeading() + 0x359);
            SetCharacterHeading(this, value);
            if (mCameraLookAtSet != 0) {
                value = 120 - mStateFrames;
                if (value < 1) {
                    EnterRideStandState();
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
        // Asleep.
        case PLAYER_STATE_SLEEP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStatusValues.mSleepStatus == 0) {
                EnterRestState();
            }
            break;
        // Striking a pose.
        case PLAYER_STATE_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                StopPose();
            }
            break;
        case PLAYER_STATE_HELD_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mAnim.mFlags = mAnim.mFlags | ANIM_FLAG_PAUSED;
            }
            break;
        // A short pause; with no ground underneath, the character falls instead.
        case PLAYER_STATE_ARRIVE_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if ((mCollisionBits & MAP_ATTRS_BLOCKED) != 0) {
                StartFallPastCells();
                SetCharacterTurnEnabled(this, TRUE);
                EnterState43();
            } else if (mStateFrames > 5) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        // Walking straight ahead on its own for a second.
        case PLAYER_STATE_WALK_IN: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = GetHeading();
            CopyVec(&mVelocity, &PlayerVec3(GetFacingVector(value)));
            ScaleVec(&mVelocity, 0x222);
            if (mStateFrames > 60 || mStatusValues.mSleepStatus != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                ClearVelocity();
                EnterRunDecelState();
            }
            break;
        }
        // Coming down into view after a short wait.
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
                EnterRunDecelState();
            }
            break;
        // Leaving: tint the character, then fade it out.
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
        // Arriving: fade in, lose the tint, then walk down into place.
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
                EnterRunDecelState();
            }
            break;
        // Spinning, ever more slowly, until facing down the screen.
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
                value = WrapPlayerHeading(heading - RADIANS_HALF_TURN);
                if (value < 0) {
                    value = -value;
                }
                if (value < RADIANS_EIGHTH_TURN) {
                    SetCharacterTurnEnabled(this, TRUE);
                    SetCharacterHeading(this, RADIANS_HALF_TURN);
                    EnterRestState();
                }
            }
            break;
        // Spinning ever faster while the tide draws the player in.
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
        // Rising up and away: wait, climb, then hide, while leaning toward the target spot.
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
        // Coming back down after a delay, with another short wait before control returns.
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
                    EnterRunDecelState();
                }
            }
            mDrawOffsetZ = -mRiseOffset;
            break;
        // Sliding: the heading is kept pointing down the screen and the slide picks up speed up to a limit.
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
            // Without input the heading eases back to straight down.
            if (inputLength < PLAYER_INPUT_MIN_LENGTH) {
                if (value > 0) {
                    value = value + 214;
                } else {
                    value = value - 214;
                }
                if (value > RADIANS_HALF_TURN) {
                    value = RADIANS_HALF_TURN;
                } else if (value < -RADIANS_HALF_TURN) {
                    value = -RADIANS_HALF_TURN;
                }
            }
            SetCharacterHeading(this, value);
            CopyVec(&mVelocity, &PlayerVec3(GetFacingVector(value)));
            ScaleVec(&mVelocity, (mPlayerParams->mRunSpeedMax << 9) / 60);
            mAutoRunVelocityZ = mAutoRunVelocityZ + 142;
            if (mAutoRunVelocityZ > 1280) {
                mAutoRunVelocityZ = 1280;
            }
            mVelocity.z = mAutoRunVelocityZ;
            break;
        }
        // Vanishes after half a second.
        case PLAYER_STATE_FALL_HIDE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 30) {
                SetHiddenByState(TRUE);
            }
            break;
        // Leaping to a set spot: speed drains away, and the arc is timed to end when the travel does.
        case PLAYER_STATE_LAUNCH:
            mTerrainEnabled = FALSE;
            mJumpMoveSpeed = mJumpMoveSpeed - (mPlayerParams->mJumpMoveDecel << 9) / 3600;
            if (mJumpMoveSpeed > 0) {
                CopyPlayerVecValue(&mVelocity, mLandingPos);
                SubtractPlayerVecValue(&mVelocity, *GetPosition());
                mVelocity.y = 0;
                ResizeVec(&mVelocity, mJumpMoveSpeed);
                // While rising, gravity is held back as long as the jump would land before the travel ends.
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
                // Arrived: land, with a short time of being safe from hits.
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
        // Held in place off the ground.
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
        // Wait to be lifted above the ground before falling.
        case PLAYER_STATE_DROP_WAIT:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (GetPosition()->y > 0) {
                EnterDropFallState();
            }
            break;
        // Fall back to the ground.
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
            EnterDropLandState(mPlayerParams->mLandingFrameCount);
            break;
        case PLAYER_STATE_DROP_LAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterDropWaitState();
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
    // Where terrain applies, scale the speed by it and ease toward the new value in steps.
    if (mTerrainEnabled != 0) {
        value = GetTerrainSpeedScale(&mAccessMap, terrain);
        // A slowed player moves at a quarter speed.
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
    if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
        mRideAnimator.mPlayRate = rideRate;
    }
    UpdateSounds();
    UpdateStatusTimers();
    value = GetPartyIndex();
    if (value == -1) {
        return;
    }
    // Only the party leader leaves a trail for the others to follow.
    if (GetMemberCharacter(&gGameData->mParties[value], 0) != this) {
        return;
    }
    // A jump or ladder counts if either this state or the one before it has the flag.
    BOOL isJumping = TRUE;
    if (gPlayerStateFlags[mState].mFlags[12] == 0 && gPlayerStateFlags[prevState].mFlags[12] == 0) {
        isJumping = FALSE;
    }
    BOOL isOnLadder = TRUE;
    if (gPlayerStateFlags[(u32) mState].mFlags[13] == 0 && gPlayerStateFlags[prevState].mFlags[13] == 0) {
        isOnLadder = FALSE;
    }
    Vec3 trailPosition = *GetPosition();
    // For two falling states the point is where the player is seen on screen, not straight below.
    if (mState == PLAYER_STATE_JUMP_DOWN || mState == PLAYER_STATE_DAMAGE_FALL) {
        if (trailPosition.y > 0) {
            trailPosition.z = trailPosition.z - trailPosition.y;
        }
    }
    trailPosition.y = 0;
    AddTrailPoint(&gGameData->mParties[value], &trailPosition, isJumping, isOnLadder, 0);
}
