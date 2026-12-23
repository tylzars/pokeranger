#include "main/code_0203fe8c.h"
#include "main/code_02040fe0.h"

// Resets the per-action flags and values to their starting values.
void UnkStruct_020346f0::ResetActionFields() {
    mUnk_2b6 = 1;
    SetTouchable(1);
    mRunning = FALSE;
    mFootstepsEnabled = 0;
    mVelocityY = 0;
    mFallAccel = mBaseFallAccel;
    mUnk_666 = 0;
    mUnk_668 = 0;
    mUnk_66a = 0;
    mUnk_675 = 0;
    mUnk_66f = 0;
    mRepeatsEffect = 0;
    mHoldRest = FALSE;
    mRepeatRemaining = mRecord->mUnk_28->mRepeatCount;
    if (mKind == 0) {
        mUnk_2be = 1;
        return;
    }
    if (mKind == 2) {
        if (mMoveKind == 0x22) {
            mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            mUnk_2be = 2;
        } else {
            mUnk_2be = 0;
        }
        mUnk_62c = mRecord->mUnk_24->mUnk_09;
        mUnk_628 = 1;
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
