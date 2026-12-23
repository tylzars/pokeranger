#include "Pokemon/height_change_chance.h"
#include "Pokemon/pokemon.h"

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
