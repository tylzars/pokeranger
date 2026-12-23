#include "main/code_0201c184.h"

#pragma thumb on

BOOL CheckCondition(void *a, Condition *condition) {
    if (condition->mVariableId == 0) {
        return TRUE;
    }
    if (condition->mOperator == CONDITION_EQUAL) {
        if (condition->mValue == GetVariable(a, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_NOT_EQUAL) {
        if (condition->mValue != GetVariable(a, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS) {
        if (GetVariable(a, condition->mVariableId) < condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER) {
        if (GetVariable(a, condition->mVariableId) > condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS_EQUAL) {
        if (GetVariable(a, condition->mVariableId) <= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER_EQUAL) {
        if (GetVariable(a, condition->mVariableId) >= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
