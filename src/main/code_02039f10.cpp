#include "main/code_02039f10.h"
#include "main/code_02041324.h"
#include "main/code_020411d0.h"
#include "main/code_02041714.h"
#include "main/code_02042b4c.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"

// Hops one frame toward the target; returns a rest state once it has arrived or hit a wall.
u16 Pokemon::AdvanceJumpMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(1);
        mTargetHeading = GetTargetHeading();
        if (GetPosition()->y <= 0) {
            mVelocityY = GetJumpVelocity();
            // One kind of move now and then jumps twice as high.
            if (mMoveKind == 8) {
                if (mKind == 0 || mKind == 2) {
                    if (MapRandomBelow(100) < GetIdleActionChance()) {
                        mVelocityY <<= 1;
                    }
                }
            }
        }
    } else if (GetAnimation() == 1) {
        mVelocityY += mBaseFallAccel;
        move->y = mVelocityY;
        AddHeadingStep(move, speed, mHeading);
        if (distance < 0x1000) {
            mNearTarget = TRUE;
        }
        // A party Pokemon slows as it closes in, so it does not overshoot.
        if (mKind == 1 && mNearTarget != 0) {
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
                SetAnimation(0);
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
u16 Pokemon::AdvanceSlowingMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 currentSpeed;
    if (DecrementRetargetTimer()) {
        mMoveStarting = FALSE;
        mMoveValues[0] = GetRunSpeed();
        mMoveValues[1] = mMoveValues[0] / 30;
        mTargetHeading = GetTargetHeading();
        if (mState == POKEMON_STATE_CHASE) {
            SetAnimation(1);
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
        if (mKind == 1 && mNearTarget != 0) {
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
u16 Pokemon::AdvanceSwerveMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 heading;
    mVelocityY = 0x200;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (mState != POKEMON_STATE_RUN_AHEAD && GetAnimation() != 13) {
            if (mAnimData15 != 0) {
                SetAnimation(15);
            } else {
                SetAnimation(13);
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
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mAnim, mData)) {
            SetAnimation(13);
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
