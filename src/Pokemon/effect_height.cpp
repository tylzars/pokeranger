#include "Pokemon/effect_height.h"

s32 Pokemon::GetEffectHeight() {
    PokemonDrawParams *record = mRecord->mDrawParams;
    return (record->mRingHeight + record->mRingRadius) << 9;
}
