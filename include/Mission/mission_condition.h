#pragma once

#include "types.h"
#include "Mission/mission_variables.h"

#define CONDITION_NOT_EQUAL 1
#define CONDITION_LESS 2
#define CONDITION_GREATER 3
#define CONDITION_LESS_EQUAL 4
#define CONDITION_GREATER_EQUAL 5
// mOperator values of a condition
#define CONDITION_EQUAL 0
struct MissionState;

struct Condition {
    /* 0x00 */ u32 mVariableId;
    /* 0x04 */ u32 mOperator;
    /* 0x08 */ u32 mValue;
};

BOOL IsConditionMet(MissionState *missionState, Condition *condition);
