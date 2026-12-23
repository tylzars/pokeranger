#pragma once

#include "types.h"
#include "main/code_02058450.h"

s32 GetProbeNonFlowCollisionBitsAt(MapColl *probe, Vec3 *pos, s32 mask);
s32 GetProbeNonFlowCollisionAt(MapColl *probe, Vec3 *pos);
s32 GetProbeCollisionBitsAt(MapColl *probe, Vec3 *pos, u32 mask);
s32 GetProbeCollisionAt(MapColl *probe, Vec3 *pos);
