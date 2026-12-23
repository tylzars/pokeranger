#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02058450.h"

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos);

static inline MapCellAttr GetMapCellPos(Map *map, Vec3 *pos) {
    MapCellAttr cell;
    ComputeMapCellPos(&cell, map, pos);
    return cell;
}
