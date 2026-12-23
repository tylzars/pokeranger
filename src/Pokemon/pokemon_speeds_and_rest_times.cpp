#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Math/map_random.h"

s32 Pokemon::ComputeFallAccel(s32 value) {
    return (value * -409) >> 12;
}

// Scales a step length by the global speed rate.
s32 Pokemon::ScaleBySpeedRate(s32 speed) {
    return (speed * gGameData->mTuningValues.mSpeedRate) >> 12;
}

s32 Pokemon::GetWalkSpeed() {
    s32 speed;
    s32 kind;

    kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        speed = mRecord->mFieldParams->mWalkSpeed;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        speed = mRecord->mFollowerParams->mWalkSpeed;
    } else if (kind == POKEMON_KIND_CAPTURE || kind == POKEMON_KIND_ASSIST) {
        speed = mRecord->mCaptureParams->mWalkSpeed;
    }
    speed = ScaleBySpeedRate(speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}

s32 Pokemon::GetRunSpeed() {
    s32 speed;
    s32 kind;

    kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        speed = mRecord->mFieldParams->mRunSpeed;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        speed = mRecord->mFollowerParams->mRunSpeed;
    } else if (kind == POKEMON_KIND_CAPTURE || kind == POKEMON_KIND_ASSIST) {
        speed = mRecord->mCaptureParams->mRunSpeed;
    }
    speed = ScaleBySpeedRate(speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}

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
