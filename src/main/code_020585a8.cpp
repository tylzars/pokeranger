#include "main/code_020585a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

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
