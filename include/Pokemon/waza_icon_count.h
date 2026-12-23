#pragma once

#include "types.h"

struct PokemonDataTable;

s32 GetWazaIconCount(PokemonDataTable *table, s32 species);

// Waza kind that heals.
#define WAZA_KIND_HEAL 7
struct PokemonRecord;
struct PokemonSpawnParams;

BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species);

typedef struct PokemonDataEntry {
    /* 00 */ PokemonRecord *mRecord;
    /* 04 */ const char *mDataFilePath;
} PokemonDataEntry;
