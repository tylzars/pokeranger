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
