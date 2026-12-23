#include "main/code_020567c4.h"
#include "main/code_02047210.h"

// World position to screen pixels; height moves a point up the screen.
Unk02040018F GetMapScreenPosition(Map **map, Vec3 *position) {
    Map *view = *map;
    Unk02040018F screen;
    s32 v1 = (position->z - view->mUnk_1a10.z - view->mUnk_19ec.z) >> 9;
    s32 v2 = (position->y - view->mUnk_1a10.y - view->mUnk_19ec.y) >> 9;
    s32 v3 = (position->x - view->mUnk_1a10.x - view->mUnk_19ec.x) >> 9;
    v1 = v1 - v2;
    screen.mUnk_00 = v3 + 128;
    screen.mUnk_04 = v1 + 96;
    return screen;
}
