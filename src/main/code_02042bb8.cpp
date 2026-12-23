#include "main/code_02042bb8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void Pokemon::GetMoveDistanceRange(s32 *minDistance, s32 *maxDistance) {
    if (mKind == 0) {
        *minDistance = mRecord->mFieldParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mFieldParams->mMoveDistanceMax << 9;
    } else if (mKind == 1) {
        *minDistance = mRecord->mFollowerParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mFollowerParams->mMoveDistanceMax << 9;
    } else if (mKind == 2) {
        *minDistance = mRecord->mCaptureParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mCaptureParams->mMoveDistanceMax << 9;
    }
}

u8 Pokemon::GetRandomTargetChance() {
    if (mKind == 0) {
        return mRecord->mFieldParams->mRandomTargetChance;
    }
    if (mKind == 2) {
        return mRecord->mCaptureParams->mRandomTargetChance[0];
    }
    return 0;
}
