#pragma once

#include "types.h"
#include "main/code_020148d4.h"
// bits of the game's unlock flags
#define UNLOCK_FLAG_RENGER_NET 1
#define UNLOCK_FLAG_PASSWORD 2
// number of delivery mission slots
#define DELIVERY_MISSION_COUNT 7

// rows of the player character table
#define PLAYER_CHARACTER_HERO 0
#define PLAYER_CHARACTER_HEROINE 2
#define PLAYER_CHARACTER_HERO_ZERO1 45
#define PLAYER_CHARACTER_HEROINE_ZERO1 46
struct PlayerParams;
struct CharacterTableRow;

typedef struct PlayerData {
    PlayerData();
    ~PlayerData();

    /* 00 */ void *mPlayerFile;
    /* 04 */ void *mMyCharFile;
    /* 08 */ CharacterTableRow *mCharacterTable;
    /* 0c */ PlayerParams *mPlayerParams;
} PlayerData;
