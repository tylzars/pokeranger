#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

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
