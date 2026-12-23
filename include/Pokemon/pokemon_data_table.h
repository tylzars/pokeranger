#pragma once

#include "types.h"

struct PokemonDataTable;

s32 GetWazaIconCount(PokemonDataTable *table, s32 species);

// Waza kind that heals.
#define WAZA_KIND_HEAL 7
// Waza kind: one member jumps to the object
#define WAZA_KIND_JUMP_ONE 13
// Waza kind: member and player jump
#define WAZA_KIND_JUMP_TWO 14
#define WAZA_KIND_TINT_AND_DIM 17
// Waza kind: line scroll wave
#define WAZA_KIND_LINE_WAVE 18
// Waza kind: white circle from the member
#define WAZA_KIND_WHITE_CIRCLE 23
// Waza kind: take the player to another map
#define WAZA_KIND_CARRY 29
// Waza kind: fill the HP to the maximum
#define WAZA_KIND_HEAL_FULL 30
#define WAZA_KIND_SPEED_UP_SCROLL 49
struct PokemonRecord;

BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species);

typedef struct PokemonDataEntry {
    /* 00 */ PokemonRecord *mRecord;
    /* 04 */ const char *mDataFilePath;
} PokemonDataEntry;
