#pragma once

#include "types.h"

struct DragonFireEntry {
    /* 00 */ u16 mSpawnCharacterId;
    /* 02 */ u16 mGroup;
};

extern const DragonFireEntry gDragonFireEntriesDragonN[];

s32 GetDragonFireEntryCountDragonN();
const DragonFireEntry *GetDragonFireEntriesDragonN();

extern const DragonFireEntry gDragonFireEntriesVolcanoL[];

s32 GetDragonFireEntryCountVolcanoL();
const DragonFireEntry *GetDragonFireEntriesVolcanoL();
