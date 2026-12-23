#include "main/code_020412c0.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"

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
