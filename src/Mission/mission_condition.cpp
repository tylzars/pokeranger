#include "Mission/mission_condition.h"

#pragma thumb on

// Whether a mission condition holds; a condition without a variable always does.
BOOL CheckCondition(MissionState *missionState, Condition *condition) {
    if (condition->mVariableId == 0) {
        return TRUE;
    }
    if (condition->mOperator == CONDITION_EQUAL) {
        if (condition->mValue == GetVariable(missionState, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_NOT_EQUAL) {
        if (condition->mValue != GetVariable(missionState, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS) {
        if (GetVariable(missionState, condition->mVariableId) < condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER) {
        if (GetVariable(missionState, condition->mVariableId) > condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS_EQUAL) {
        if (GetVariable(missionState, condition->mVariableId) <= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER_EQUAL) {
        if (GetVariable(missionState, condition->mVariableId) >= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
