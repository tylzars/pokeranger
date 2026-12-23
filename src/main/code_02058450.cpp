#include "main/code_02058450.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 GetCellTerrain(MapColl *probe, MapCellAttr *cell) {
    Map *map = probe->mMap;
    s32 terrain;
    if (map != NULL) {
        MapCollHeader *header = map->mUnk_0350;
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
            attr = &map->mUnk_0008;
        }
        if (attr != NULL) {
            terrain = attr->mTerrain;
        } else {
            terrain = map->mUnk_0008.mTerrain;
        }
    } else {
        terrain = 0;
    }
    return terrain;
}
