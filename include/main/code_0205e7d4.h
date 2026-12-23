#pragma once

#include "types.h"

struct DragonFireEntry {
    /* 00 */ u16 mSpawnCharacterId;
    /* 02 */ u16 mGroup;
};

extern const DragonFireEntry gDragonFireEntries106[];

s32 GetDragonFireEntryCount106();
const DragonFireEntry *GetDragonFireEntries106();
