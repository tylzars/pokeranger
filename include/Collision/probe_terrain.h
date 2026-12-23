#pragma once

#include "types.h"
#include "Collision/cell_terrain.h"

s32 GetProbeTerrainDepth(MapColl &probe, Vec3 *pos);
BOOL IsAtFullTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetProbeTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetRampedTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetMapCollEntryIndexAt(Vec3 *pos);
BOOL IsProbeCellOverridden(MapColl &probe, Vec3 *pos);
s32 GetProbeTerrainBitsAt(MapColl &probe, Vec3 *pos, s32 mask);
s32 GetProbeTerrainAt(MapColl &probe, Vec3 *pos);
