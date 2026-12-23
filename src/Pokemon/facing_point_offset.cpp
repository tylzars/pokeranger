#include "Pokemon/facing_point_offset.h"

// Facings 2 and 3 mirror the points of facings 1 and 0 in x.
Vec3 Pokemon::GetFacingPointOffset(u32 facing) {
    Vec3 offset;
    PokemonAttackParams *record;
    switch (facing) {
        case POKEMON_FACING_DOWN_LEFT:
        case POKEMON_FACING_UP_LEFT:
            offset.x = mRecord->mAttackParams->mFacingPointOffsets[facing].mX << 9;
            offset.y = mRecord->mAttackParams->mFacingPointOffsets[facing].mY << 9;
            offset.z = mRecord->mAttackParams->mFacingPointOffsets[facing].mZ << 9;
            break;
        case POKEMON_FACING_UP_RIGHT:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[1].mX << 9;
            offset.y = record->mFacingPointOffsets[1].mY << 9;
            offset.z = record->mFacingPointOffsets[1].mZ << 9;
            break;
        case POKEMON_FACING_DOWN_RIGHT:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[0].mX << 9;
            offset.y = record->mFacingPointOffsets[0].mY << 9;
            offset.z = record->mFacingPointOffsets[0].mZ << 9;
            break;
    }
    return offset;
}
