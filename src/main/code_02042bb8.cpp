#include "main/code_02042bb8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void Pokemon::GetMoveDistanceRange(s32 *minDistance, s32 *maxDistance) {
    if (mKind == 0) {
        *minDistance = mRecord->mUnk_2c->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mUnk_2c->mMoveDistanceMax << 9;
    } else if (mKind == 1) {
        *minDistance = mRecord->mUnk_34->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mUnk_34->mMoveDistanceMax << 9;
    } else if (mKind == 2) {
        *minDistance = mRecord->mUnk_30->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mUnk_30->mMoveDistanceMax << 9;
    }
}

u8 Pokemon::GetRandomTargetChance() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mRandomTargetChance;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mRandomTargetChance[0];
    }
    return 0;
}
