#pragma once

#include "types.h"
#include "Collision/cell_terrain.h"

s32 GetProbeNonFlowCollisionBitsAt(MapColl &probe, Vec3 *pos, s32 mask);
s32 GetProbeNonFlowCollisionAt(MapColl &probe, Vec3 *pos);
s32 GetProbeCollisionBitsAt(MapColl &probe, Vec3 *pos, u32 mask);
s32 GetProbeCollisionAt(MapColl &probe, Vec3 *pos);

static inline s32 GetProbeFlowBits(MapColl &probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionBitsAt(probe, pos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
    if ((collision & MAP_ATTR_FLOW) == 0) {
        collision = 0;
    }
    return collision;
}
