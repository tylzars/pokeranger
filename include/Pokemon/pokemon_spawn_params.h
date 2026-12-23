#pragma once

#include "types.h"

class Pokemon;

struct MemberPosition {
    /* 0x00 */ Vec3 mVec;
};

struct PokemonSpawnParams {
    /* 0x00 */ s32 mSpecies;
    /* 0x04 */ s32 mKind;
    /* 0x08 */ s32 mPokemonFlags;
    /* 0x0c */ MemberPosition mPosition;
    /* 0x18 */ s32 mHeading;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s16 mSpawnMapId;
    /* 0x26 */ s16 mSpawnId;
    /* 0x28 */ s16 mPartyIndex;
    /* 0x2a */ u8 mUnk_2a;
    /* 0x2b */ u8 pad_2b;
    /* 0x2c */ Pokemon *mSourcePokemon;
};
