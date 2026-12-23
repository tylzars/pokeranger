#pragma once

#include "types.h"
#include "main/code_02058450.h"

struct Unk02058084B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

s32 GetProbeTerrainDepth(MapColl *probe, Vec3 *pos);
s32 IsAtFullTerrainHeight(MapColl *probe, Vec3 *pos);
s32 GetProbeTerrainHeight(MapColl *probe, Vec3 *pos);
s32 GetRampedTerrainHeight(MapColl *probe, Vec3 *pos);
s32 RestoreMapCell(void *probe, Unk02003260C *map, MapCellAttr *cell, Unk0204fc00B *override);
void OverrideMapCell(void *probe, Unk02003260C *map, MapCellAttr *cell, Unk0204fc00B *override);
s32 GetMapCollEntryIndexAt(Vec3 *pos);
s32 IsProbeCellOverridden(MapColl *probe, Vec3 *pos);
s32 GetProbeTerrainBitsAt(MapColl *probe, Vec3 *pos, s32 mask);
s32 GetProbeTerrainAt(MapColl *probe, Vec3 *pos);
