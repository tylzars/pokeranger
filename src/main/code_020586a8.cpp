#include "main/code_020586a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"

#pragma thumb off

s32 SetProbeMap(MapColl *probe, Unk02003260C *map) {
    probe->mMap = map;
    return probe->mMap->mUnk_354 != NULL;
}

s32 SetProbeCurrentMap(MapColl *probe) {
    return SetProbeMap(probe, (Unk02003260C *) data_020f44bc->mUnk_6f2c);
}

void NopMapCollProbe(MapColl *probe) {}

s32 IsProbePointFree(MapColl *probe, Vec3 *pos) {
    return IsProbeFreeAt(probe, pos, 0);
}

s32 IsProbeAreaFree(MapColl *probe, Vec3 *pos) {
    return IsProbeFreeAt(probe, pos, probe->mRadius);
}

MapCellAttr MaskCellAttr(MapColl *probe, MapCellAttr attr) {
    MapCellAttr masked;
    s32 collision = attr.mCollision;
    if ((collision & 0x80000000) != 0) {
        collision = 0;
    }
    masked.mCollision = collision & probe->mCollisionMask.mCollision;
    masked.mTerrain = attr.mTerrain & probe->mCollisionMask.mTerrain;
    if (masked.mTerrain != 0) {
        masked.mCollision = masked.mCollision | 0x94;
    }
    return masked;
}

MapCellAttr GetMaskedCellAttr(MapColl *probe, s32 column, s32 row) {
    MapCellAttr none;
    Unk02003260C *map = probe->mMap;
    if (map != NULL) {
        MapCollHeader *header = map->mUnk_354;
        MapCellAttr *attr;
        if (header != NULL && column >= 0 && (u32) column < header->mWidth && row >= 0 && (u32) row < header->mHeight) {
            u16 *cellRow = header->mCells + header->mWidth * row;
            u16 value = cellRow[column];
            if ((value & 0x8000) > 0) {
                attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
            } else {
                attr = &header->mAttrs[value & 0xff];
            }
        } else {
            attr = &map->mUnk_0c;
        }
        if (attr != NULL) {
            return MaskCellAttr(probe, *attr);
        }
    }
    none.mCollision = 0;
    none.mTerrain = 0;
    return none;
}
