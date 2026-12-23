#pragma once

#include "types.h"
#include "main/code_020148d4.h"

struct Unk02003260L;

typedef struct PlayerData {
    /* 00 */ void *mPlayerFile;
    /* 04 */ void *mMyCharFile;
    /* 08 */ void *mCharacterTable;
    /* 0c */ Unk02003260L *mPlayerParams;
} PlayerData;

PlayerData *LoadPlayerData(PlayerData *a);
