#include "main/code_020567c4.h"
#include "main/code_02047210.h"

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
