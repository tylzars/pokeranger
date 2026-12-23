#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct PokemonRecord;
struct PokemonSpawnParams;
struct PokemonDataTable;
struct Unk020f398cC;

PokemonDataTable *LoadPokemonDataTable(PokemonDataTable *table);
PokemonDataTable *ReleasePokemonDataTable(PokemonDataTable *table);
BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species);
BOOL IsExcludedSpecies(void *table, s32 species);

typedef struct PokemonDataEntry {
    /* 00 */ Unk020f398cC *mRecord;
    /* 04 */ const void *mDataFilePath;
} PokemonDataEntry;
