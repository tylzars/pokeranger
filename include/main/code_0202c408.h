#pragma once

#include "types.h"

struct PokemonDataTable;

u32 GetWazaIconCount(PokemonDataTable *table, s32 species);

typedef struct Unk020f398cD {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u8 mWazaKind;
    /* 09 */ u8 mWazaLevel;
} Unk020f398cD;
