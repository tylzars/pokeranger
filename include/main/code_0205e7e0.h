#pragma once

#include "types.h"
#include "main/code_0205e7d4.h"

struct MapArrows;

extern const DragonFireEntry gDragonFireEntriesVolcanoL[];

s32 GetDragonFireEntryCountVolcanoL();
const DragonFireEntry *GetDragonFireEntriesVolcanoL();
u8 IsMapArrowsHidden(MapArrows *mapArrows);
void SetMapArrowsHidden(MapArrows *mapArrows, u8 hidden);
