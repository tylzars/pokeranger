#pragma once

#include "types.h"
#include "Collision/wall_moves_and_map_bg.h"
#include "Character/character_mgr.h"
#include "Collision/cell_terrain.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Camera/map_camera.h"

BOOL IsFlowLockedAt(MapColl &probe, Vec3 *pos);
Vec3Result GetFlowPushAt(MapColl &probe, Vec3 *pos, BOOL applyAll);
BOOL MoveAndStopAtHit(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result);
BOOL MoveWithoutCollision(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result);
BOOL FindSidestepDirection(MapColl &probe, Vec3 *pos, Vec3 *move, Vec3 *direction);
BOOL IsAreaFreeAtCellOffset(MapColl &probe, Vec3 *pos, s32 cellsX, s32 cellsZ);
BOOL IsMapCellOverridden(Vec3 *pos);
s32 GetMapTerrainAt(Vec3 *pos);
s32 GetMapNonFlowCollisionBitsAt(Vec3 *pos, s32 mask);
s32 GetMapNonFlowCollisionAt(Vec3 *pos);
s32 GetMapCollisionAt(Vec3 *pos);
u16 *FindBaseMapCell(Vec3 *pos);

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos);

static inline MapCellAttr GetMapCellPos(Map *map, Vec3 *pos) {
    MapCellAttr cell;
    ComputeMapCellPos(&cell, map, pos);
    return cell;
}

s32 GetProbeTerrainDepth(MapColl &probe, Vec3 *pos);
BOOL IsAtFullTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetProbeTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetRampedTerrainHeight(MapColl &probe, Vec3 *pos);
s32 GetMapCollEntryIndexAt(Vec3 *pos);
BOOL IsProbeCellOverridden(MapColl &probe, Vec3 *pos);
s32 GetProbeTerrainBitsAt(MapColl &probe, Vec3 *pos, s32 mask);
s32 GetProbeTerrainAt(MapColl &probe, Vec3 *pos);

s32 GetProbeNonFlowCollisionBitsAt(MapColl &probe, Vec3 *pos, s32 mask);
s32 GetProbeNonFlowCollisionAt(MapColl &probe, Vec3 *pos);
s32 GetProbeCollisionBitsAt(MapColl &probe, Vec3 *pos, u32 mask);
s32 GetProbeCollisionAt(MapColl &probe, Vec3 *pos);

static inline s32 GetProbeFlowBits(MapColl &probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionBitsAt(probe, pos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
    if ((collision & MAP_ATTR_FLOW) == 0) {
        collision = 0;
    }
    return collision;
}

MapCellAttr GetMaskedCellAttr(MapColl &probe, s32 column, s32 row);
MapCellAttr MaskCellAttr(MapColl &probe, MapCellAttr attr);
BOOL IsProbeAreaFree(MapColl &probe, Vec3 *pos);
BOOL IsProbePointFree(MapColl &probe, Vec3 *pos);
void NopMapCollProbe(MapColl &probe);
BOOL SetProbeCurrentMap(MapColl &probe);
BOOL SetProbeMap(MapColl &probe, Map *map);
