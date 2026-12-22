#include "main/code_0201c184.h"

#pragma thumb on

BOOL func_0201c184(void *a, Unk0201c184 *condition) {
    if (condition->mVariableId == 0) {
        return TRUE;
    }
    if (condition->mOperator == 0) {
        if (condition->mValue == func_0201c21c(a, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_NOT_EQUAL) {
        if (condition->mValue != func_0201c21c(a, condition->mVariableId)) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS) {
        if (func_0201c21c(a, condition->mVariableId) < condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER) {
        if (func_0201c21c(a, condition->mVariableId) > condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_LESS_EQUAL) {
        if (func_0201c21c(a, condition->mVariableId) <= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    if (condition->mOperator == CONDITION_GREATER_EQUAL) {
        if (func_0201c21c(a, condition->mVariableId) >= condition->mValue) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
