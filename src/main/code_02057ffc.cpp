#include "main/code_02057ffc.h"
#include "main/code_02047210.h"
#include "main/code_020b132c.h"

#pragma thumb off

void ComputeMapCellPos(MapCellAttr *cell, Map *map, Vec3 *pos) {
    struct W {
        s32 relativeX;
        s32 relativeZ;
        W() {}
        ~W() {}
    } relativeCell;
    Vec3 relative;
    Vec3 originCopy;

    relative = *pos;
    Vec3 origin = map->mOrigin;
    originCopy = origin;

    SubtractFromVec(&relative, originCopy);
    s32 relativeX = relative.x >> 12;
    s32 relativeZ = relative.z >> 12;
    relativeCell.relativeX = relativeX;
    relativeCell.relativeZ = relativeZ;
    cell->mCollision = relativeX;
    cell->mTerrain = relativeZ;
}
