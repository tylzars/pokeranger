#pragma once

#include "types.h"
#include "main/code_0201c21c.h"

#define CONDITION_NOT_EQUAL 1
#define CONDITION_LESS 2
#define CONDITION_GREATER 3
#define CONDITION_LESS_EQUAL 4
#define CONDITION_GREATER_EQUAL 5
struct Unk0201c184 {
    /* 0x00 */ u32 mVariableId;
    /* 0x04 */ u32 mOperator;
    /* 0x08 */ u32 mValue;
};

BOOL func_0201c184(void *a, Unk0201c184 *condition);
