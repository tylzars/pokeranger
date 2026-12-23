#include "main/code_02041078.h"

Vec3 Pokemon::GetFacingPointOffset(u32 facing) {
    Vec3 offset;
    PokemonAttackParams *record;
    switch (facing) {
        case 0:
        case 1:
            offset.x = mRecord->mAttackParams->mFacingPointOffsets[facing].mX << 9;
            offset.y = mRecord->mAttackParams->mFacingPointOffsets[facing].mY << 9;
            offset.z = mRecord->mAttackParams->mFacingPointOffsets[facing].mZ << 9;
            break;
        case 2:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[1].mX << 9;
            offset.y = record->mFacingPointOffsets[1].mY << 9;
            offset.z = record->mFacingPointOffsets[1].mZ << 9;
            break;
        case 3:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[0].mX << 9;
            offset.y = record->mFacingPointOffsets[0].mY << 9;
            offset.z = record->mFacingPointOffsets[0].mZ << 9;
            break;
    }
    return offset;
}
