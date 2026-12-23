#pragma once

#include "types.h"
#include "Collision/cell_terrain.h"

s32 GetCellCollision(MapColl &probe, MapCellAttr *cell);
s32 AdjustProbeRadius(MapColl &probe, s32 value);
