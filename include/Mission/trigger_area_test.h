#pragma once

#include "types.h"
#include "Mission/mission_data_and_triggers.h"

struct MissionState;

BOOL IsPointInTrigger(MissionState *missionState, AreaTrigger *trigger, Vec3 *origin, Vec3 *point);
