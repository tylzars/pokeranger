#include "Pokemon/action_fields_reset.h"
#include "Pokemon/pokemon_touchable.h"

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
    if (mKind == POKEMON_KIND_FIELD) {
        mHitKind = HIT_KIND_CAPTURE;
        return;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        if (mMoveKind == POKEMON_MOVE_KIND_HARMFUL_BODY) {
            mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            mHitKind = HIT_KIND_KNOCKBACK;
        } else {
            mHitKind = HIT_KIND_NONE;
        }
        mAfterimageSpacing = mRecord->mDrawParams->mAfterimageSpacing;
        mCapturable = 1;
        return;
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        mClaimed = 0;
        if (mApproachActionRequested != 0) {
            mApproachActionRequested = 0;
            mApproachActionDone = 1;
        }
    }
}
