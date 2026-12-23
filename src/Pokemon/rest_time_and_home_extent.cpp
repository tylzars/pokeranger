#include "Pokemon/rest_time_and_home_extent.h"

s32 Pokemon::GetMaxRestTime() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        PokemonFieldParams *kind0Data = mRecord->mFieldParams;
        return kind0Data->mRestTimeBase + kind0Data->mRestTimeRange;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        PokemonFollowerParams *kind1Data = mRecord->mFollowerParams;
        return kind1Data->mRestTimeBase + kind1Data->mRestTimeRange;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        PokemonCaptureParams *kind2Data = mRecord->mCaptureParams;
        return kind2Data->mRestTimeBase + kind2Data->mRestTimeRange;
    }
}

s32 Pokemon::GetHomeAreaExtent() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mHomeAreaExtent << 9;
    }
    if (kind == POKEMON_KIND_FOLLOWER) {
        return mRecord->mFollowerParams->mHomeAreaExtent << 9;
    }
    return 0;
}
