#include "main/code_0209b054.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "main/code_0209af3c.h"
#include "main/code_02047210.h"

#pragma thumb on

enum Unk0209b054C { Unk0209b054C_0 };
#define MAP_POINT_ID_BASE 0x1000

static inline Map *func_0209b054_inline(MapMgr *mapMgr, Unk0209b054C mapId) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map && mapId == map->mMapId) {
            return map;
        }
    }
    return NULL;
}

Vec3 GetMapPointPosition(ScriptMgr *mgr, s32 pointId) {
    Vec3 pos;
    Map *map;
    MapMgr *mapMgr;
    MapPoint *point;
    Unk0209b054C mapId;
    s32 index;
    if (pointId < MAP_POINT_ID_BASE) {
        return GetMapMgrPointPosition(gMapMgr, pointId);
    }
    index = pointId - MAP_POINT_ID_BASE;
    SetVec(&pos, 0, 0, 0);
    mapMgr = gMapMgr;
    point = &mgr->mUnk_30[index];
    mapId = (Unk0209b054C) point->mMapId;
    map = func_0209b054_inline(mapMgr, mapId);
    if (map) {
        Vec3 origin;
        Vec3 mapPos = map->mOrigin;
        origin.x = mapPos.x;
        origin.y = mapPos.y;
        origin.z = mapPos.z;
        CopyVec(&pos, &origin);
        pos.x += mgr->mUnk_30[index].mX << 9;
        pos.z += mgr->mUnk_30[index].mZ << 9;
    }
    return pos;
}
