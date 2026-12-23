#include "Map/map_access_queries.h"
#include "Map/map.h"

Vec3 GetMapOrigin(Map **map) {
    return (*map)->mOrigin;
}

Vec3 GetMapSize(Map **map) {
    return (*map)->mSize;
}

// World position to screen pixels; height moves a point up the screen.
ScreenPoint GetMapScreenPosition(Map **map, Vec3 *position) {
    Map *view = *map;
    ScreenPoint screen;
    s32 flatZ = (position->z - view->mLookAtInMap.z - view->mOrigin.z) >> 9;
    s32 relativeY = (position->y - view->mLookAtInMap.y - view->mOrigin.y) >> 9;
    s32 relativeX = (position->x - view->mLookAtInMap.x - view->mOrigin.x) >> 9;
    flatZ = flatZ - relativeY;
    screen.mX = relativeX + 128;
    screen.mY = flatZ + 96;
    return screen;
}

s32 GetTerrainSpeedScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainSpeedScale(terrain);
}

s32 GetTerrainAccelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainAccelScale(terrain);
}

s32 GetTerrainDecelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainDecelScale(terrain);
}

u32 GetMapTintColor0(Map **map) {
    if (*map != NULL) {
        return GetMapDarkTintColor(*map);
    }
    return 0x7fff;
}

u32 GetMapTintColor3(Map **map) {
    if (*map != NULL) {
        return GetMapExtraTintColor(*map);
    }
    return 0x7fff;
}

Vec3 GetMapRecordOrCenter(Map **map, s32 unused) {
    return ComputeMapRecordOrCenter(*map);
}

s32 GetTerrainStepFgm(Map **map, u32 mask) {
    return GetMapTerrainStepFgm(*map, mask);
}
