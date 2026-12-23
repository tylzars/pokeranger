#include "main/code_0209af3c.h"
#include "main/code_02048acc.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

// Script-made map points go into a ring of 128; the returned id is 0x1000 plus the ring index
s32 PushMapPoint(ScriptMgr *mgr, s32 mapX, s32 mapZ, s32 mapId, s32 threadNo) {
    s32 pointId;
    mgr->mUnk_30[mgr->mUnk_430].mX = mapX;
    mgr->mUnk_30[mgr->mUnk_430].mZ = mapZ;
    mgr->mUnk_30[mgr->mUnk_430].mMapId = mapId;
    mgr->mUnk_30[mgr->mUnk_430].mThreadNo = (u8) threadNo;
    pointId = mgr->mUnk_430 + 0x1000;
    IncrementMapPointIndex(mgr);
    return pointId;
}

static inline Map *FindMapById(s32 mapId, MapMgr *mapMgr) {
    s32 i;
    Map *map;
    for (i = 0; i < 4; i++) {
        map = mapMgr->mUnk_6f1c[i];
        if (map != 0 && mapId == map->mUnk_04) {
            return map;
        }
    }
    return 0;
}

static inline MapMgr *GetMapPointMapMgr(void) {
    return gMapMgr;
}

s32 PushMapPointAtPosition(ScriptMgr *mgr, Vec3 position, s32 offsetX, s32 offsetZ, s32 mapId, s32 threadNo) {
    Vec3 mapOrigin;
    Vec3 originCopy;
    Map *map;
    s32 positionZ = position.z;
    SetVec(&mapOrigin, 0, 0, 0);
    map = FindMapById((s64) mapId, GetMapPointMapMgr());
    if (map != 0) {
        Vec3 mapPos = map->mUnk_19ec;
        originCopy = mapPos;
        CopyVec(&mapOrigin, &originCopy);
    }
    return PushMapPoint(mgr, offsetX + (position.x - mapOrigin.x >> 9), offsetZ + (positionZ - mapOrigin.z >> 9), mapId,
                        threadNo);
}

void ClearMapPoints(ScriptMgr *mgr) {
    s32 i;
    for (i = 0; i < 128; i++) {
        mgr->mUnk_30[i].mThreadNo = 0;
    }
    mgr->mUnk_430 = 0;
}

void IncrementMapPointIndex(ScriptMgr *mgr) {
    mgr->mUnk_430 = mgr->mUnk_430 + 1;
    if (mgr->mUnk_430 >= 128) {
        mgr->mUnk_430 = 0;
    }
}

#pragma thumb off
