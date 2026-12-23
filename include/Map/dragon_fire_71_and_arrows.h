#pragma once

#include "types.h"
#include "Map/dragon_fire_entries_106.h"

struct MapArrows;

extern const DragonFireEntry gDragonFireEntriesVolcanoL[];

s32 GetDragonFireEntryCountVolcanoL();
const DragonFireEntry *GetDragonFireEntriesVolcanoL();
BOOL IsMapArrowsHidden(MapArrows *mapArrows);
void SetMapArrowsHidden(MapArrows *mapArrows, u8 hidden);
