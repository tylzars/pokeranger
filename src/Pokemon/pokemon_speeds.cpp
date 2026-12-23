#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Pokemon/pokemon.h"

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
