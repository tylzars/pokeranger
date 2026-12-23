#pragma once

#include "types.h"
#include "main/code_0201b854.h"

struct MissionState;

s32 IsPointInTrigger(MissionState *p0, AreaTrigger *trigger, Vec3 *origin, Vec3 *point);
