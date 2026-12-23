#include "main/code_020567c4.h"
#include "main/code_02047210.h"

// World position to screen pixels; height moves a point up the screen.
Unk02040018F GetMapScreenPosition(Map **map, Vec3 *position) {
    Map *view = *map;
    Unk02040018F screen;
    s32 v1 = (position->z - view->mLookAtInMap.z - view->mOrigin.z) >> 9;
    s32 v2 = (position->y - view->mLookAtInMap.y - view->mOrigin.y) >> 9;
    s32 v3 = (position->x - view->mLookAtInMap.x - view->mOrigin.x) >> 9;
    v1 = v1 - v2;
    screen.mUnk_00 = v3 + 128;
    screen.mUnk_04 = v1 + 96;
    return screen;
}
