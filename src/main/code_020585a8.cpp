#include "main/code_020585a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 AdjustProbeRadius(MapColl *probe, s32 value) {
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

s32 GetCellCollision(MapColl *probe, MapCellAttr *cell) {
    Unk02003260C *map = probe->mMap;
    s32 collision;
    if (map != NULL) {
        MapCollHeader *header = map->mUnk_354;
        s32 y = cell->mTerrain;
        s32 x = cell->mCollision;
        MapCellAttr *attr;
        if (header != NULL && x >= 0 && (u32) x < header->mWidth && y >= 0 && (u32) y < header->mHeight) {
            u16 *row = header->mCells + header->mWidth * y;
            u16 value = row[x];
            if ((value & 0x8000) > 0) {
                attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
            } else {
                attr = &header->mAttrs[value & 0xff];
            }
        } else {
            attr = &map->mUnk_0c;
        }
        if (attr != NULL) {
            collision = attr->mCollision;
        } else {
            collision = map->mUnk_0c.mCollision;
        }
    } else {
        collision = 0;
    }
    return collision;
}
