#include "main/code_0204124c.h"

s32 Pokemon::GetMaxRestTime() {
    s32 kind = mKind;
    if (kind == 0) {
        PokemonFieldParams *kind0Data = mRecord->mFieldParams;
        return kind0Data->mRestTimeBase + kind0Data->mRestTimeRange;
    } else if (kind == 1) {
        PokemonFollowerParams *kind1Data = mRecord->mFollowerParams;
        return kind1Data->mRestTimeBase + kind1Data->mRestTimeRange;
    } else if (kind == 2) {
        PokemonCaptureParams *kind2Data = mRecord->mCaptureParams;
        return kind2Data->mRestTimeBase + kind2Data->mRestTimeRange;
    }
}

s32 Pokemon::GetHomeAreaExtent() {
    s32 kind = mKind;
    if (kind == 0) {
        return mRecord->mFieldParams->mHomeAreaExtent << 9;
    }
    if (kind == 1) {
        return mRecord->mFollowerParams->mHomeAreaExtent << 9;
    }
    return 0;
}
