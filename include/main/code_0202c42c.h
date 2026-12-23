#pragma once

#include "types.h"
#include "main/code_020346f0.h"

// Waza kind that heals.
#define WAZA_KIND_HEAL 7
struct PokemonRecord;
struct PokemonSpawnParams;
struct PokemonDataTable;

BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species);

typedef struct PokemonDataEntry {
    /* 00 */ PokemonRecord *mRecord;
    /* 04 */ const char *mDataFilePath;
} PokemonDataEntry;
