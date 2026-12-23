#include "main/code_02058084.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"
#include "main/code_02057ffc.h"
#include "main/code_02047210.h"
#include "main/code_020585a8.h"
#include "main/code_020346f0.h"

#pragma thumb off

static inline s32 LookupProbeTerrainHeight(MapColl *probe, u32 terrain) {
    if (probe->mMap != NULL) {
        return GetMapTerrainHeight(probe->mMap, terrain);
    }
    if (gMapMgr->mCurrentMap == NULL) {
        return 0;
    }
    return GetMapTerrainHeight(gMapMgr->mCurrentMap, terrain);
}

s32 GetProbeTerrainAt(MapColl *probe, Vec3 *pos) {
    if (probe->mMap != NULL) {
        MapCellAttr cell;
        MapCellAttr result;
        ComputeMapCellPos(&result, probe->mMap, pos);
        cell = result;
        return GetCellTerrain(probe, &cell);
    }
    return GetMapTerrainAt(pos);
}

s32 GetProbeTerrainBitsAt(MapColl *probe, Vec3 *pos, s32 mask) {
    return mask & GetProbeTerrainAt(probe, pos);
}

static inline MapCellAttr GetProbeCellPos(Map *map, Vec3 *pos) {
    MapCellAttr cell;
    ComputeMapCellPos(&cell, map, pos);
    return cell;
}

s32 IsProbeCellOverridden(MapColl *probe, Vec3 *pos) {
    if (probe->mMap != NULL) {
        MapCellAttr cell = GetProbeCellPos(probe->mMap, pos);
        MapCollHeader *header;
        header = probe->mMap->mCollHeader;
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

enum Unk02058298A { Unk02058298A_0 };

void OverrideMapCell(void *probe, Map *map, MapCellAttr *cell, MapCellOverride *override) {
    MapCollHeader *header = map->mCollHeader;
    u16 *cellPtr;
    u16 *savedPtr;
    Unk02058298A row;
    if (header == NULL) {
        return;
    }
    row = (Unk02058298A) cell->mTerrain;
    {
        Unk02058298A column = (Unk02058298A) cell->mCollision;
        cellPtr = header->mCells + header->mWidth * (s32) row + (s32) column;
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

s32 RestoreMapCell(void *probe, Map *map, MapCellAttr *cell, MapCellOverride *override) {
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL) {
        if ((((const MapCellOverride *) override)->mSavedCell & MAP_CELL_OVERRIDE) <= 0) {
            Unk02058298A rowStart = (Unk02058298A) (header->mWidth * cell->mTerrain);
            Unk02058298A cells = (Unk02058298A) (u32) header->mCells;
            u32 address = cell->mCollision * 2;
            address += (u32) ((u16 *) (u32) cells + (s32) rowStart);
            *(u16 *) address = override->mSavedCell;
            return TRUE;
        }
    }
    return FALSE;
}

s32 GetRampedTerrainHeight(MapColl *probe, Vec3 *pos) {
    s32 maxHeight;
    s32 height = 0;
    u32 terrain = GetProbeTerrainAt(probe, pos);
    s32 i;
    s32 steps;
    if (probe->mMap != NULL) {
        maxHeight = GetMapTerrainHeight(probe->mMap, terrain);
    } else if (gMapMgr->mCurrentMap == NULL) {
        maxHeight = 0;
    } else {
        maxHeight = GetMapTerrainHeight(gMapMgr->mCurrentMap, terrain);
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

s32 GetProbeTerrainHeight(MapColl *probe, Vec3 *pos) {
    u32 terrain = GetProbeTerrainAt(probe, pos);
    return LookupProbeTerrainHeight(probe, terrain);
}

s32 IsAtFullTerrainHeight(MapColl *probe, Vec3 *pos) {
    s32 height = GetProbeTerrainHeight(probe, pos);
    if (height == 0) {
        return FALSE;
    }
    return height == GetRampedTerrainHeight(probe, pos);
}

s32 GetProbeTerrainDepth(MapColl *probe, Vec3 *pos) {
    u32 terrain = GetProbeTerrainAt(probe, pos);
    if (probe->mMap != NULL) {
        return GetMapTerrainDepth(probe->mMap, terrain);
    }
    if (gMapMgr->mCurrentMap == NULL) {
        return 0;
    }
    return GetMapTerrainDepth(gMapMgr->mCurrentMap, terrain);
}
