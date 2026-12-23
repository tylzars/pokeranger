#include "main/code_0203a5a4.h"

void Pokemon::ResetMoveState() {
    mMoveStarting = TRUE;
    mNearTarget = FALSE;
    mReachedTargetHeading = FALSE;
    mSteersToTarget = TRUE;
    mNeedsHeightToArrive = FALSE;
    mRetargetTimer = 1;
    mTurnInPlaceTimer = 0;
    mFacingHoldTimer = 0;
}

BOOL Pokemon::DecrementRetargetTimer() {
    BOOL due = FALSE;
    if (mMoveStarting != 0) {
        due = TRUE;
    }
    if (mRetargetTimer > 0) {
        mRetargetTimer--;
        if (mRetargetTimer == 0) {
            due = TRUE;
        }
    }
    return due;
}
