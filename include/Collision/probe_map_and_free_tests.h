#pragma once

#include "types.h"
#include "Collision/cell_terrain.h"

MapCellAttr GetMaskedCellAttr(MapColl &probe, s32 column, s32 row);
MapCellAttr MaskCellAttr(MapColl &probe, MapCellAttr attr);
BOOL IsProbeAreaFree(MapColl &probe, Vec3 *pos);
BOOL IsProbePointFree(MapColl &probe, Vec3 *pos);
void NopMapCollProbe(MapColl &probe);
BOOL SetProbeCurrentMap(MapColl &probe);
BOOL SetProbeMap(MapColl &probe, Map *map);
