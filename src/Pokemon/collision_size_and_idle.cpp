#include "Pokemon/collision_size_and_idle.h"
#include "Collision/coll_common.h"
#include "types.h"
#include "Pokemon/pokemon.h"

void Pokemon::SetCollisionEnabled(BOOL enable) {
    if (mKind == POKEMON_KIND_FOLLOWER) {
        mFlags &= ~COLLISION_FLAG_ENABLED;
    } else if (enable != 0) {
        mFlags |= COLLISION_FLAG_ENABLED;
    } else {
        mFlags &= ~COLLISION_FLAG_ENABLED;
    }
}

BOOL Pokemon::IsSmallSize() {
    s32 size = mRecord->mSize;
    if (size < 12) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::IsLargeSize() {
    s32 size = mRecord->mSize;
    if (size >= 18) {
        return TRUE;
    }
    return FALSE;
}

u8 Pokemon::GetIdleAction() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mIdleAction;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mIdleAction;
    }
    return 0;
}

u8 Pokemon::GetIdleActionChance() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mIdleActionChance;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mIdleActionChance;
    }
    return 0;
}

s16 Pokemon::GetIdleActionValue() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mIdleActionValue;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mIdleActionValue;
    }
    return 0;
}
