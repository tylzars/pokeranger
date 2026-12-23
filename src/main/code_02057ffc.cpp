#include "main/code_02057ffc.h"
#include "main/code_02047210.h"
#include "main/code_020b132c.h"

#pragma thumb off

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos) {
    struct W {
        s32 g;
        s32 h;
        W() {}
        ~W() {}
    } w;
    Vec3 relative;
    Vec3 originCopy;

    relative = *pos;
    Vec3 origin = map->mUnk_19ec;
    originCopy = origin;

    SubtractFromVec(&relative, &originCopy);
    s32 g = relative.x >> 12;
    s32 h = relative.z >> 12;
    w.g = g;
    w.h = h;
    cell->mCollision = g;
    cell->mTerrain = h;
}
