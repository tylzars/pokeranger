#pragma once

#include "types.h"
#include "main/code_02058450.h"

MapCellAttr GetMaskedCellAttr(MapColl *probe, s32 column, s32 row);
MapCellAttr MaskCellAttr(MapColl *probe, MapCellAttr attr);
s32 IsProbeAreaFree(MapColl *probe, Vec3 *pos);
s32 IsProbePointFree(MapColl *probe, Vec3 *pos);
void NopMapCollProbe(MapColl *probe);
s32 SetProbeCurrentMap(MapColl *probe);
s32 SetProbeMap(MapColl *probe, Unk02003260C *map);
