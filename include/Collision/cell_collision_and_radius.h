#pragma once

#include "types.h"
#include "Collision/map_coll_types.h"

s32 GetCellCollision(MapColl &probe, MapCellAttr *cell);
s32 AdjustProbeRadius(MapColl &probe, s32 value);
