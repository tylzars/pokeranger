#include "Collision/map_collision.h"
#include "Collision/probe_map_and_free_tests.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Collision/cell_collision_and_radius.h"
#include "Collision/probe_collision.h"
#include "Collision/map_cell_position.h"
#include "Collision/cell_terrain.h"
#include "Collision/probe_terrain.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Math/vector_arithmetic.h"

#pragma thumb off

BOOL SetProbeMap(MapColl &probe, Map *map) {
    probe.mMap = map;
    return probe.mMap->mCollHeader != NULL;
}

BOOL SetProbeCurrentMap(MapColl &probe) {
    return SetProbeMap(probe, gMapMgr->mCurrentMap);
}

void NopMapCollProbe(MapColl &probe) {}

BOOL IsProbePointFree(MapColl &probe, Vec3 *pos) {
    return IsProbeFreeAt(probe, pos, 0);
}

BOOL IsProbeAreaFree(MapColl &probe, Vec3 *pos) {
    return IsProbeFreeAt(probe, pos, probe.mRadius);
}

MapCellAttr MaskCellAttr(MapColl &probe, MapCellAttr attr) {
    MapCellAttr masked;
    s32 collision = attr.mCollision;
    if ((collision & 0x80000000) != 0) {
        collision = 0;
    }
    masked.mCollision = collision & probe.mCollisionMask.mCollision;
    masked.mTerrain = attr.mTerrain & probe.mCollisionMask.mTerrain;
    if (masked.mTerrain != 0) {
        masked.mCollision = masked.mCollision | 0x94;
    }
    return masked;
}

MapCellAttr GetMaskedCellAttr(MapColl &probe, s32 column, s32 row) {
    MapCellAttr none;
    Map *map = probe.mMap;
    if (map != NULL) {
        MapCollHeader *header = map->mCollHeader;
        MapCellAttr *attr;
        if (header != NULL && column >= 0 && column < header->mWidth && row >= 0 && row < header->mHeight) {
            u16 *cellRow = header->mCells + header->mWidth * row;
            u16 value = cellRow[column];
            if ((value & MAP_CELL_OVERRIDE) > 0) {
                attr = map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mAttr;
            } else {
                attr = &header->mAttrs[value & MAP_CELL_ATTR_INDEX];
            }
        } else {
            attr = &map->mDefaultCellAttr;
        }
        if (attr != NULL) {
            return MaskCellAttr(probe, *attr);
        }
    }
    none.mCollision = 0;
    none.mTerrain = 0;
    return none;
}

s32 AdjustProbeRadius(MapColl &probe, s32 value) {
    s32 fraction = value - (value & -0x1000);
    u32 snapped;
    if (((fraction < 0) ? (-fraction) : (fraction)) < 0x200) {
        snapped = value;
        snapped = (u32) (snapped & -0x1000);
        if (fraction > 0) {
            snapped += 0x200;
            value = snapped;
        } else {
            value = snapped - 0x200;
        }
    }
    return value;
}

// Here the cell argument holds a position: mCollision is the column and mTerrain the row.
s32 GetCellCollision(MapColl &probe, MapCellAttr *cell) {
    Map *map = probe.mMap;
    s32 collision;
    if (map != NULL) {
        MapCollHeader *header = map->mCollHeader;
        s32 y = cell->mTerrain;
        s32 x = cell->mCollision;
        MapCellAttr *attr;
        if (header != NULL && x >= 0 && x < header->mWidth && y >= 0 && y < header->mHeight) {
            u16 *row = header->mCells + header->mWidth * y;
            u16 value = row[x];
            if ((value & MAP_CELL_OVERRIDE) > 0) {
                attr = map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mAttr;
            } else {
                attr = &header->mAttrs[value & MAP_CELL_ATTR_INDEX];
            }
        } else {
            attr = &map->mDefaultCellAttr;
        }
        if (attr != NULL) {
            collision = attr->mCollision;
        } else {
            collision = map->mDefaultCellAttr.mCollision;
        }
    } else {
        collision = 0;
    }
    return collision;
}

s32 GetProbeCollisionAt(MapColl &probe, Vec3 *pos) {
    if (probe.mMap != NULL) {
        MapCellAttr cell;
        MapCellAttr result;
        ComputeMapCellPos(&result, probe.mMap, pos);
        cell = result;
        return GetCellCollision(probe, &cell);
    }
    return GetMapCollisionAt(pos);
}

s32 GetProbeCollisionBitsAt(MapColl &probe, Vec3 *pos, u32 mask) {
    return mask & GetProbeCollisionAt(probe, pos);
}

s32 GetProbeNonFlowCollisionAt(MapColl &probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionAt(probe, pos);
    if ((collision & MAP_ATTR_FLOW) != 0) {
        collision = 0;
    }
    return collision;
}

s32 GetProbeNonFlowCollisionBitsAt(MapColl &probe, Vec3 *pos, s32 mask) {
    return mask & GetProbeNonFlowCollisionAt(probe, pos);
}

// Here the cell argument holds a position: mCollision is the column and mTerrain the row.
s32 GetCellTerrain(MapColl &probe, MapCellAttr *cell) {
    Map *map = probe.mMap;
    s32 terrain;
    if (map != NULL) {
        MapCollHeader *header = map->mCollHeader;
        s32 y = cell->mTerrain;
        s32 x = cell->mCollision;
        MapCellAttr *attr;
        if (header != NULL && x >= 0 && x < header->mWidth && y >= 0 && y < header->mHeight) {
            u16 *row = header->mCells + header->mWidth * y;
            u16 value = row[x];
            if ((value & MAP_CELL_OVERRIDE) > 0) {
                attr = map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mAttr;
            } else {
                attr = &header->mAttrs[value & MAP_CELL_ATTR_INDEX];
            }
        } else {
            attr = &map->mDefaultCellAttr;
        }
        if (attr != NULL) {
            terrain = attr->mTerrain;
        } else {
            terrain = map->mDefaultCellAttr.mTerrain;
        }
    } else {
        terrain = 0;
    }
    return terrain;
}

static inline s32 LookupProbeTerrainHeight(MapColl &probe, u32 terrain) {
    if (probe.mMap != NULL) {
        return probe.mMap->GetMapTerrainHeight(terrain);
    }
    if (gMapMgr->mCurrentMap == NULL) {
        return 0;
    }
    return gMapMgr->mCurrentMap->GetMapTerrainHeight(terrain);
}

s32 GetProbeTerrainAt(MapColl &probe, Vec3 *pos) {
    if (probe.mMap != NULL) {
        MapCellAttr cell;
        MapCellAttr result;
        ComputeMapCellPos(&result, probe.mMap, pos);
        cell = result;
        return GetCellTerrain(probe, &cell);
    }
    return GetMapTerrainAt(pos);
}

s32 GetProbeTerrainBitsAt(MapColl &probe, Vec3 *pos, s32 mask) {
    return mask & GetProbeTerrainAt(probe, pos);
}

BOOL IsProbeCellOverridden(MapColl &probe, Vec3 *pos) {
    if (probe.mMap != NULL) {
        MapCellAttr cell = GetMapCellPos(probe.mMap, pos);
        MapCollHeader *header;
        header = probe.mMap->mCollHeader;
        if (header != NULL) {
            u16 *row = header->mCells + header->mWidth * cell.mTerrain;
            return (row[cell.mCollision] & MAP_CELL_OVERRIDE) > 0;
        }
        return FALSE;
    }
    return IsMapCellOverridden(pos);
}

s32 GetMapCollEntryIndexAt(Vec3 *pos) {
    u16 *cellPtr = FindBaseMapCell(pos);
    if (cellPtr != NULL) {
        return (*cellPtr & MAP_CELL_COLL_ENTRY) >> 8;
    }
    return 0;
}

void MapColl::OverrideMapCell(Map *map, MapCellAttr *cell, MapCellOverride *override) {
    MapCollHeader *header = map->mCollHeader;
    u16 *cellPtr;
    u16 *savedPtr;
    EnumInt row;
    if (header == NULL) {
        return;
    }
    row = (EnumInt) cell->mTerrain;
    {
        EnumInt column = (EnumInt) cell->mCollision;
        cellPtr = header->mCells + header->mWidth * row + column;
    }
    if (header != NULL) {
        u16 value = *cellPtr;
        savedPtr = cellPtr;
        if ((value & MAP_CELL_OVERRIDE) > 0) {
            savedPtr = &map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mSavedCell;
        }
    } else {
        savedPtr = NULL;
    }
    override->mSavedCell = *savedPtr;
    *cellPtr = (u16) (override - map->mCellOverrides) | MAP_CELL_OVERRIDE;
}

BOOL MapColl::RestoreMapCell(Map *map, MapCellAttr *cell, MapCellOverride *override) {
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL) {
        if ((((const MapCellOverride *) override)->mSavedCell & MAP_CELL_OVERRIDE) <= 0) {
            EnumInt rowStart = (EnumInt) (header->mWidth * cell->mTerrain);
            EnumInt cells = (EnumInt) header->mCells;
            u32 address = cell->mCollision * 2;
            address += (u32) ((u16 *) cells + rowStart);
            *(u16 *) address = override->mSavedCell;
            return TRUE;
        }
    }
    return FALSE;
}

s32 GetRampedTerrainHeight(MapColl &probe, Vec3 *pos) {
    s32 maxHeight;
    s32 height = 0;
    u32 terrain = GetProbeTerrainAt(probe, pos);
    s32 i;
    s32 steps;
    if (probe.mMap != NULL) {
        maxHeight = probe.mMap->GetMapTerrainHeight(terrain);
    } else if (gMapMgr->mCurrentMap == NULL) {
        maxHeight = 0;
    } else {
        maxHeight = gMapMgr->mCurrentMap->GetMapTerrainHeight(terrain);
    }
    Vec3 point = *pos;
    i = 0;
    steps = maxHeight / 8 + 1;
    while (i < steps) {
        if ((terrain & GetProbeTerrainAt(probe, &point)) == 0) {
            break;
        }
        height += 8;
        point.z -= 0x1000;
        i++;
    }

    height -= 7 - (pos->z >> 9 & 7);
    if (height > maxHeight) {
        height = maxHeight;
    } else if (height < 0) {
        height = 0;
    }
    return height;
}

s32 GetProbeTerrainHeight(MapColl &probe, Vec3 *pos) {
    u32 terrain = GetProbeTerrainAt(probe, pos);
    return LookupProbeTerrainHeight(probe, terrain);
}

BOOL IsAtFullTerrainHeight(MapColl &probe, Vec3 *pos) {
    s32 height = GetProbeTerrainHeight(probe, pos);
    if (height == 0) {
        return FALSE;
    }
    return height == GetRampedTerrainHeight(probe, pos);
}

s32 GetProbeTerrainDepth(MapColl &probe, Vec3 *pos) {
    u32 terrain = GetProbeTerrainAt(probe, pos);
    if (probe.mMap != NULL) {
        return probe.mMap->GetMapTerrainDepth(terrain);
    }
    if (gMapMgr->mCurrentMap == NULL) {
        return 0;
    }
    return gMapMgr->mCurrentMap->GetMapTerrainDepth(terrain);
}

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos) {
    struct W {
        s32 relativeX;
        s32 relativeZ;
        W() {}
        ~W() {}
    } relativeCell;
    Vec3 relative;
    Vec3 originCopy;

    relative = *pos;
    Vec3 origin = map->mOrigin;
    originCopy = origin;

    SubtractFromVec(&relative, originCopy);
    s32 relativeX = relative.x >> 12;
    s32 relativeZ = relative.z >> 12;
    relativeCell.relativeX = relativeX;
    relativeCell.relativeZ = relativeZ;
    cell->mCollision = relativeX;
    cell->mTerrain = relativeZ;
}

#include "Collision/map_collision.h"
#include "Player/player_movement.h"
#include "Math/vector_arithmetic.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_resize.h"

static inline Map *FindCollMapAtPosition(Vec3 *pos) {
    MapMgr *mapMgr = gMapMgr;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(pos) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

u16 *FindBaseMapCell(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    if (map != NULL) {
        MapCellAttr cell = GetMapCellPos(map, pos);
        MapCollHeader *header;
        header = map->mCollHeader;
        if (header != NULL) {
            u16 *row = header->mCells + header->mWidth * cell.mTerrain;
            u16 value = row[cell.mCollision];
            u16 *cellPtr = row + cell.mCollision;
            if ((value & MAP_CELL_OVERRIDE) > 0) {
                cellPtr = &map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mSavedCell;
            }
            return cellPtr;
        }
        return NULL;
    }
    return NULL;
}

static inline MapCellAttr *GetMapCellAttr(Map *map, Vec3 *pos) {
    MapCellAttr cell = GetMapCellPos(map, pos);
    MapCollHeader *header;
    MapCellAttr *attr;
    header = map->mCollHeader;
    if (header != NULL && cell.mCollision >= 0 && cell.mCollision < header->mWidth && cell.mTerrain >= 0 &&
        cell.mTerrain < header->mHeight) {
        u16 *row = header->mCells + header->mWidth * cell.mTerrain;
        u16 value = row[cell.mCollision];
        if ((value & MAP_CELL_OVERRIDE) > 0) {
            attr = map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mAttr;
        } else {
            attr = &header->mAttrs[value & MAP_CELL_ATTR_INDEX];
        }
    } else {
        attr = &map->mDefaultCellAttr;
    }
    return attr;
}

s32 GetMapCollisionAt(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = GetMapCellAttr(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mCollision;
    }
    return 0;
}

static inline Vec3 GetMapSpecialBaseFlow(MapSpecial *mapSpecial, Vec3 *pos) {
    Vec3 zero;
    if (mapSpecial != NULL) {
        return mapSpecial->GetBaseFlowVelocity(pos);
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

s32 GetMapNonFlowCollisionAt(Vec3 *pos) {
    s32 collision = GetMapCollisionAt(pos);
    if ((collision & MAP_ATTR_FLOW) != 0) {
        collision = 0;
    }
    return collision;
}

s32 GetMapNonFlowCollisionBitsAt(Vec3 *pos, s32 mask) {
    return mask & GetMapNonFlowCollisionAt(pos);
}

s32 GetMapTerrainAt(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = GetMapCellAttr(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mTerrain;
    }
    return 0;
}

static inline BOOL IsCellPosOverridden(Map *map, MapCellAttr *cell) {
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL) {
        u16 *row = header->mCells + header->mWidth * cell->mTerrain;
        return (row[cell->mCollision] & MAP_CELL_OVERRIDE) > 0;
    }
    return FALSE;
}

BOOL IsMapCellOverridden(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    if (map != NULL) {
        MapCellAttr cell = GetMapCellPos(map, pos);
        return IsCellPosOverridden(map, &cell);
    }
    return FALSE;
}

BOOL IsAreaFreeAtCellOffset(MapColl &probe, Vec3 *pos, s32 cellsX, s32 cellsZ) {
    Vec3 target;
    target.x = pos->x + (cellsX << 12);
    target.y = pos->y;
    target.z = pos->z + (cellsZ << 12);
    return IsProbeAreaFree(probe, &target);
}

// Finds a free diagonal way around an obstacle in the way of a movement; TRUE with that direction.
BOOL FindSidestepDirection(MapColl &probe, Vec3 *pos, Vec3 *move, Vec3 *direction) {
    s32 stepX;
    s32 stepZ;
    Vec3 dir;
    // Try cells ahead and to both sides, nearest first; sideways movement decides before up or down.
    do {
        if (move->x > 0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 2) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -2) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 3) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -3) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
        } else if (move->x < -0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 2) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -2) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 3) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -3) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
        } else if (move->z > 0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 2, 1) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -2, 1) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 3, 1) != FALSE) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -3, 1) != FALSE) {
                stepX = -1;
                stepZ = 1;
                break;
            }
        } else if (move->z < -0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 2, -1) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -2, -1) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 3, -1) != FALSE) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -3, -1) != FALSE) {
                stepX = -1;
                stepZ = -1;
                break;
            }
        }
        return FALSE;
    } while (0);
    SetVec(&dir, stepX << 12, 0, stepZ << 12);
    NormalizeVec(&dir);
    *direction = dir;
    return TRUE;
}

BOOL MoveWithoutCollision(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    if (SetProbeCurrentMap(probe) != FALSE) {
        NopMapCollProbe(probe);
    }
    *result = *target;
    return FALSE;
}

BOOL MoveAndStopAtHit(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    Vec3 moved = *target;
    s32 height = moved.y;
    BOOL blocked = FALSE;
    if (SetProbeCurrentMap(probe) != FALSE) {
        if (SweepProbeAgainstWalls(probe, pos, &moved) != FALSE) {
            Vec3 hitPos = probe.mHitPos;
            moved = hitPos;
            blocked = TRUE;
        }
        NopMapCollProbe(probe);
    }
    moved.y = height;
    *result = moved;
    return blocked;
}

// Returns the push of the flow at a point: what covers the whole map plus what the cell itself has.
Vec3Result GetFlowPushAt(MapColl &probe, Vec3 *pos, BOOL applyAll) {
    Vec3 push;
    Vec3 cellPush;
    Vec3 center;
    Vec3 basePush;
    SetVec(&push, 0, 0, 0);
    if (probe.mMap != NULL) {
        MapSpecial *mapSpecial = probe.mMap->mSpecial;
        s32 mode;
        s32 attr;
        s32 kind;
        s32 direction;
        s32 value;
        if (mapSpecial == NULL) {
            mode = 0;
        } else {
            mode = mapSpecial->GetBaseFlowMode();
        }
        if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
            mapSpecial = probe.mMap->mSpecial;
            basePush = GetMapSpecialBaseFlow(mapSpecial, pos);
            AddToVec(&push, basePush);
        }
        if ((GetProbeFlowBits(probe, pos) & MAP_ATTR_FLOW) != 0) {
            attr = GetProbeFlowBits(probe, pos);
            kind = attr & MAP_ATTR_FLOW_KIND;
            direction = attr & MAP_ATTR_FLOW_DIR;
            mapSpecial = probe.mMap->mSpecial;
            if (mapSpecial == NULL) {
                mode = 0;
            } else {
                mode = mapSpecial->GetFlowKindMode(kind);
            }
            if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
                mapSpecial = probe.mMap->mSpecial;
                if (mapSpecial == NULL) {
                    value = 0;
                } else {
                    value = mapSpecial->GetFlowKindSpeed(kind);
                }
                if (value != 0) {
                    cellPush.z = 0;
                    cellPush.y = 0;
                    cellPush.x = 0;
                    if (direction == FLOW_DIR_NEG_Z) {
                        cellPush.z = -value;
                    } else if (direction == FLOW_DIR_POS_Z) {
                        cellPush.z = value;
                    } else if (direction == FLOW_DIR_NEG_X) {
                        cellPush.x = -value;
                    } else if (direction == FLOW_DIR_POS_X) {
                        cellPush.x = value;
                    }
                    mapSpecial = probe.mMap->mSpecial;
                    if (mapSpecial == NULL) {
                        value = 0;
                    } else {
                        value = mapSpecial->GetFlowKindCentering(kind);
                    }
                    // A centring flow also draws toward its middle line.
                    if (value != 0) {
                        center = *pos;
                        if (direction == FLOW_DIR_NEG_Z || direction == FLOW_DIR_POS_Z) {
                            center.x = (center.x / 0x2000) << 13;
                            center.x += 0x1000;
                        } else if (direction == FLOW_DIR_NEG_X || direction == FLOW_DIR_POS_X) {
                            center.z = (center.z / 0x2000) << 13;
                            center.z += 0x1000;
                        }
                        SubtractVec(&center, pos);
                        center.y = 0;
                        if (GetVecLengthXZ(&center) > 0x200) {
                            ResizeVec(&center, 0x200);
                        }
                        AddToVec(&cellPush, center);
                    }
                    AddToVec(&push, cellPush);
                }
            }
        }
    }
    return (Vec3Result &) push;
}

BOOL IsFlowLockedAt(MapColl &probe, Vec3 *pos) {
    s32 kind;
    s32 locked;
    Map *map;
    if ((GetProbeFlowBits(probe, pos) & MAP_ATTR_FLOW) != 0) {
        kind = GetProbeFlowBits(probe, pos) & 3;
        map = probe.mMap;
        if (map != NULL) {
            map = FindCollMapAtPosition(pos);
        }
        if (map != NULL) {
            MapSpecial *mapSpecial = map->mSpecial;
            if (mapSpecial == NULL) {
                locked = 0;
            } else {
                locked = mapSpecial->GetFlowKindLock(kind);
            }
        } else {
            locked = 0;
        }
    } else {
        locked = 0;
    }
    return locked;
}

#pragma thumb on
