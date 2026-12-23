#include "main/code_02039c4c.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203a91c.h"
#include "main/code_0204487c.h"

// One frame of walking in zigzags to the target; returns a rest state once there or stopped, else zero.
u16 Pokemon::AdvanceZigzagMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveValues[1] = nextState;
            mMoveValues[0] = RADIANS_EIGHTH_TURN;
        }
        mMoveStarting = FALSE;
        mSteersToTarget = FALSE;
        SetAnimation(POKEMON_ANIM_WALK);
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    // Each leg has a fixed length, after which the slant flips to the other side.
    if (mMoveValues[1] > 0x4000) {
        if (mNearTarget) {
            nextState = GetRestState();
        } else {
            mMoveValues[0] = -mMoveValues[0];
            mMoveValues[1] = 0;
        }
    }
    if (nextState == 0) {
        mMoveValues[1] += speed;
        if (distance < speed * 25 && (mKind == POKEMON_KIND_FOLLOWER || mState == POKEMON_STATE_MOVE_TO_POINT)) {
            mHeading = mTargetHeading;
            FaceHeading();
            AddHeadingStep(move, speed, mHeading);
            if (distance < speed * 4) {
                mNearTarget = TRUE;
                nextState = GetRestState();
            }
        } else {
            mHeading = WrapRadians(mTargetHeading + mMoveValues[0]);
            FaceHeading();
            AddHeadingStep(move, speed, mHeading);
            if (distance < speed * 8) {
                mNearTarget = TRUE;
            }
        }
        if (nextState == 0 && mHitWall) {
            nextState = GetRestState();
        }
    }
    return nextState;
}
