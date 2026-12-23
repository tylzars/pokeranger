#include "main/code_02058450.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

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
