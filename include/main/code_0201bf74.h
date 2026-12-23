#pragma once

#include "types.h"
#include "main/code_0201b854.h"

struct MissionState;

BOOL IsPointInTrigger(MissionState *missionState, AreaTrigger *trigger, Vec3 *origin, Vec3 *point);
