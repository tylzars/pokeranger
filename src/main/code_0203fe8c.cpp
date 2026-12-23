#include "main/code_0203fe8c.h"
#include "main/code_02040fe0.h"

// Resets the per-action flags and values to their starting values.
void Pokemon::ResetActionFields() {
    mAnim.mStepsPerCall = 1;
    SetTouchable(TRUE);
    mRunning = FALSE;
    mFootstepsEnabled = 0;
    mVelocityY = 0;
    mFallAccel = mBaseFallAccel;
    mSpawnsEffect7a = 0;
    mLineHitIgnored = 0;
    mIgnoresHits = 0;
    mSightedLineEnd = 0;
    mStopFollowingRequested = 0;
    mRepeatsEffect = 0;
    mHoldRest = FALSE;
    mRepeatRemaining = mRecord->mAttackParams->mRepeatCount;
    if (mKind == 0) {
        mHitKind = 1;
        return;
    }
    if (mKind == 2) {
        if (mMoveKind == 0x22) {
            mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            mHitKind = 2;
        } else {
            mHitKind = 0;
        }
        mAfterimageSpacing = mRecord->mDrawParams->mAfterimageSpacing;
        mCapturable = 1;
        return;
    }
    if (mKind == 1) {
        mClaimed = 0;
        if (mApproachActionRequested != 0) {
            mApproachActionRequested = 0;
            mApproachActionDone = 1;
        }
    }
}
