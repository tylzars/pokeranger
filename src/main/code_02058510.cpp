#include "main/code_02058510.h"
#include "main/code_02057ffc.h"
#include "main/code_02057214.h"
#include "main/code_020585a8.h"

#pragma thumb off

s32 GetProbeCollisionAt(MapColl *probe, Vec3 *pos) {
    if (probe->mMap != NULL) {
        MapCellAttr cell;
        MapCellAttr result;
        ComputeMapCellPos(&result, probe->mMap, pos);
        cell = result;
        return GetCellCollision(probe, &cell);
    }
    return GetMapCollisionAt(pos);
}

s32 GetProbeCollisionBitsAt(MapColl *probe, Vec3 *pos, u32 mask) {
    return mask & GetProbeCollisionAt(probe, pos);
}

s32 GetProbeNonFlowCollisionAt(MapColl *probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionAt(probe, pos);
    if ((collision & MAP_ATTR_FLOW) != 0) {
        collision = 0;
    }
    return collision;
}

s32 GetProbeNonFlowCollisionBitsAt(MapColl *probe, Vec3 *pos, s32 mask) {
    return mask & GetProbeNonFlowCollisionAt(probe, pos);
}
