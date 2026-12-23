#include "main/code_02041324.h"
#include "main/code_020413cc.h"

int Pokemon::GetWalkSpeed() {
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

int Pokemon::GetRunSpeed() {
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
