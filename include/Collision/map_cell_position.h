#pragma once

#include "types.h"
#include "Character/character_mgr.h"
#include "Collision/cell_terrain.h"

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos);

static inline MapCellAttr GetMapCellPos(Map *map, Vec3 *pos) {
    MapCellAttr cell;
    ComputeMapCellPos(&cell, map, pos);
    return cell;
}
