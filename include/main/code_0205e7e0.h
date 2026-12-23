#pragma once

#include "types.h"
#include "main/code_0205e7d4.h"

struct MapArrows;

extern const DragonFireEntry gDragonFireEntries71[];

s32 GetDragonFireEntryCount71();
const DragonFireEntry *GetDragonFireEntries71();
u8 IsMapArrowsHidden(MapArrows *a);
void SetMapArrowsHidden(MapArrows *a, u8 b);
