#include "Pokemon/sight_capture_actions.h"
#include "Pokemon/hit_rate.h"

#pragma thumb on

u32 Pokemon::GetSightAction() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mSightAction;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mSightAction;
    }
    return 0;
}

s32 Pokemon::GetSightActionTime() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mSightActionTime;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mSightActionTime;
    }
    return 0;
}

s32 Pokemon::GetCaptureAction() {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mCaptureAction;
    }
    return 0;
}

u32 Pokemon::GetCaptureActionTime() {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mCaptureActionTime;
    }
    return 0;
}
