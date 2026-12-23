#pragma once

#include "types.h"
#include "Collision/map_coll_types.h"

extern "C" {
s32 GetWallOverlapSides(MapColl &probe, s32 *pos, s32 *bounds, s32 *cell, s32 radius);
s32 GetProbePushSides(MapColl &probe, s32 *pos, s32 *bounds, s32 *cell);
}
