#include "Pokemon/move_distance_range.h"
#include "Pokemon/hit_rate.h"

#pragma thumb on

void Pokemon::GetMoveDistanceRange(s32 *minDistance, s32 *maxDistance) {
    if (mKind == POKEMON_KIND_FIELD) {
        *minDistance = mRecord->mFieldParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mFieldParams->mMoveDistanceMax << 9;
    } else if (mKind == POKEMON_KIND_FOLLOWER) {
        *minDistance = mRecord->mFollowerParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mFollowerParams->mMoveDistanceMax << 9;
    } else if (mKind == POKEMON_KIND_CAPTURE) {
        *minDistance = mRecord->mCaptureParams->mMoveDistanceMin << 9;
        *maxDistance = mRecord->mCaptureParams->mMoveDistanceMax << 9;
    }
}

u8 Pokemon::GetRandomTargetChance() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mRandomTargetChance;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mRandomTargetChance[0];
    }
    return 0;
}
