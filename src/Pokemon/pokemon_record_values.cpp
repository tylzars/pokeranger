#include "Pokemon/pokemon_record_values.h"
#include "Collision/coll_common.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Math/map_random.h"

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

s32 Pokemon::GetRandomHeight() {
    u32 kind = mKind;
    u32 base;
    u32 range;
    PokemonCaptureParams *record;

    if (kind == POKEMON_KIND_FIELD) {
        base = mRecord->mFieldParams->mHeightBase;
        range = mRecord->mFieldParams->mHeightRange;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        base = mRecord->mFollowerParams->mHeightBase;
        range = mRecord->mFollowerParams->mHeightRange;
    } else if (kind - 2 <= 1) {
        record = mRecord->mCaptureParams;
        base = record->mHeightBase;
        range = record->mHeightRange;
    }
    if (range != 0) {
        range = MapRandomBelow(range);
    }
    return (base + range) << 9;
}

u8 Pokemon::GetHeightChangeChance() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mHeightChangeChance;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        return mRecord->mFollowerParams->mHeightChangeChance;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mHeightChangeChance;
    }
    return mRecord->mFollowerParams->mHeightChangeChance;
}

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

u8 Pokemon::GetTimeLimitSeconds() {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mTimeLimit;
    }
    return 0;
}

u16 Pokemon::GetNoActionTime() {
    return mRecord->mNoActionTime;
}

s32 Pokemon::GetTurnSpeed() {
    s32 speed = mRecord->mTurnSpeed;
    if (mRunning != 0) {
        speed <<= 1;
        if (speed < 200) {
            speed = 200;
        }
    }
    return speed;
}

BOOL Pokemon::ShouldTurnFirst() {
    return mRecord->mTurnsFirst;
}

s32 Pokemon::GetJumpVelocity() {
    return mRecord->mJumpVelocity;
}
