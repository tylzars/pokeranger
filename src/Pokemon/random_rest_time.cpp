#include "Pokemon/random_rest_time.h"
#include "Pokemon/hit_rate.h"
#include "Math/map_random_below.h"

#pragma thumb on

s32 Pokemon::GetRandomRestTime() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mRestTimeBase + MapRandomBelow(mRecord->mFieldParams->mRestTimeRange);
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        return mRecord->mFollowerParams->mRestTimeBase + MapRandomBelow(mRecord->mFollowerParams->mRestTimeRange);
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mRestTimeBase + MapRandomBelow(mRecord->mCaptureParams->mRestTimeRange);
    }
}
