#include "main/code_02042ab4.h"

s32 Pokemon::GetEffectHeight() {
    PokemonDrawParams *record = mRecord->mDrawParams;
    return (record->mRingHeight + record->mRingRadius) << 9;
}
