#include "main/code_0209b054.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "main/code_0209af3c.h"
#include "main/code_02047210.h"

#pragma thumb on

enum Unk0209b054C { Unk0209b054C_0 };
#define MAP_POINT_ID_BASE 0x1000

Vec3 func_0209b054(Unk020f475c *mgr, s32 pointId) {
    Vec3 pos;
    Unk02003260C *map;
    MapMgr *mapMgr;
    Unk0209b054B *point;
    Unk0209b054C mapId;
    s32 i;
    s32 index;
    if (pointId < MAP_POINT_ID_BASE) {
        return func_02047acc((int) data_020f44bc, pointId);
    }
    index = pointId - MAP_POINT_ID_BASE;
    func_020b1468(&pos, 0, 0, 0);
    mapMgr = data_020f44bc;
    point = &mgr->mUnk_030[index];
    mapId = (Unk0209b054C) point->mUnk_00;
    for (i = 0; i < 4; i++) {
        map = mapMgr->mUnk_6f1c[i];
        if (map && mapId == map->mUnk_08) {
            goto found;
        }
    }
    map = NULL;
found:
    if (map) {
        Vec3 origin;
        Vec3 mapPos = map->mUnk_19ec;
        origin.x = mapPos.x;
        origin.y = mapPos.y;
        origin.z = mapPos.z;
        func_020b144c(&pos, &origin);
        pos.x += mgr->mUnk_030[index].mUnk_02 << 9;
        pos.z += mgr->mUnk_030[index].mUnk_04 << 9;
    }
    return pos;
}
