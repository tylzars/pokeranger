#pragma once

#include "types.h"
#include "main/code_020148d4.h"
// bits of the game's unlock flags
#define UNLOCK_FLAG_RENGER_NET 1
#define UNLOCK_FLAG_PASSWORD 2
// number of delivery mission slots
#define DELIVERY_MISSION_COUNT 7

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

PlayerData *LoadPlayerData(PlayerData *data);
PlayerData *DestructPlayerData(PlayerData *a);

inline PlayerData::PlayerData() {
    LoadPlayerData(this);
}

inline PlayerData::~PlayerData() {
    DestructPlayerData(this);
}
