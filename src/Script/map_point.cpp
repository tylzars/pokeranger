#include "Script/map_point.h"
#include "Script/map_point_position.h"
#include "Math/vector_arithmetic.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Map/map_base_and_mgr_parts.h"

#define MAP_POINT_ID_BASE 0x1000

static inline Map *FindMapPointMapById(MapMgr *mapMgr, s32 mapId) {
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
    s32 mapId;
    s32 index;
    if (pointId < MAP_POINT_ID_BASE) {
        return GetMapMgrPointPosition(gMapMgr, pointId);
    }
    index = pointId - MAP_POINT_ID_BASE;
    SetVec(&pos, 0, 0, 0);
    mapMgr = gMapMgr;
    point = &mgr->mPoints[index];
    mapId = point->mMapId;
    map = FindMapPointMapById(mapMgr, mapId);
    if (map) {
        Vec3 origin;
        Vec3 mapPos = map->mOrigin;
        origin.x = mapPos.x;
        origin.y = mapPos.y;
        origin.z = mapPos.z;
        CopyVec(&pos, &origin);
        pos.x += mgr->mPoints[index].mX << 9;
        pos.z += mgr->mPoints[index].mZ << 9;
    }
    return pos;
}

// Script-made map points go into a ring of 128; the returned id is 0x1000 plus the ring index
s32 PushMapPoint(ScriptMgr *mgr, s32 mapX, s32 mapZ, s32 mapId, s32 threadNo) {
    s32 pointId;
    mgr->mPoints[mgr->mNextPointIndex].mX = mapX;
    mgr->mPoints[mgr->mNextPointIndex].mZ = mapZ;
    mgr->mPoints[mgr->mNextPointIndex].mMapId = mapId;
    mgr->mPoints[mgr->mNextPointIndex].mThreadNo = (u8) threadNo;
    pointId = mgr->mNextPointIndex + 0x1000;
    IncrementMapPointIndex(mgr);
    return pointId;
}

static inline Map *FindMapById(s32 mapId, MapMgr *mapMgr) {
    s32 i;
    Map *map;
    for (i = 0; i < 4; i++) {
        map = mapMgr->mMaps[i];
        if (map != NULL && mapId == map->mMapId) {
            return map;
        }
    }
    return NULL;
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
    if (map != NULL) {
        Vec3 mapPos = map->mOrigin;
        originCopy = mapPos;
        CopyVec(&mapOrigin, &originCopy);
    }
    return PushMapPoint(mgr, offsetX + (position.x - mapOrigin.x >> 9), offsetZ + (positionZ - mapOrigin.z >> 9), mapId,
                        threadNo);
}

void ClearMapPoints(ScriptMgr *mgr) {
    s32 i;
    for (i = 0; i < 128; i++) {
        mgr->mPoints[i].mThreadNo = 0;
    }
    mgr->mNextPointIndex = 0;
}

void IncrementMapPointIndex(ScriptMgr *mgr) {
    mgr->mNextPointIndex = mgr->mNextPointIndex + 1;
    if (mgr->mNextPointIndex >= 128) {
        mgr->mNextPointIndex = 0;
    }
}
