#pragma once

#include "types.h"
#define VARIABLE_SCOPE_MASK 0xffff0000
#define VARIABLE_SCOPE_MISSION 0x00010000
#define VARIABLE_SCOPE_PLAYER 0x00020000
#define VARIABLE_SCOPE_FIRST_PLAYER 0x00040000
#define VARIABLE_SCOPE_SECONDARY 0x00200000
#define VARIABLE_SCOPE_RECORD 0x00100000

struct MissionState;

s32 GetVariable(MissionState *missionState, u32 variableId);
void SetVariable(MissionState *missionState, u32 variableId, u32 value);
