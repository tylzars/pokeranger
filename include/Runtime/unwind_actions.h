#pragma once

#include "types.h"
#include "unwind_action_code_read.h"
// Exception action codes, the low five bits of an action byte
#define EXCEPTION_ACTION_BRANCH 1
#define EXCEPTION_ACTION_DESTROY_LOCAL 2
#define EXCEPTION_ACTION_DESTROY_LOCAL_IF 3
#define EXCEPTION_ACTION_DESTROY_POINTEE 4
#define EXCEPTION_ACTION_DESTROY_ARRAY 5
#define EXCEPTION_ACTION_DESTROY_FLAG_ZERO 6
#define EXCEPTION_ACTION_DESTROY_PART 7
#define EXCEPTION_ACTION_DESTROY_PART_IF 8
#define EXCEPTION_ACTION_DESTROY_PART_ARRAY 9
#define EXCEPTION_ACTION_CALL_ON_POINTER 10
#define EXCEPTION_ACTION_CALL_ON_POINTER_IF 11
#define EXCEPTION_ACTION_CATCH_BLOCK 12
#define EXCEPTION_ACTION_ACTIVE_CATCH 13
#define EXCEPTION_ACTION_SPEC 15
// Flag bits of an action byte: the last one of its list, where the operands are
#define EXCEPTION_ACTION_LAST 128
#define EXCEPTION_CONDITION_IN_REGISTER 64
#define EXCEPTION_VALUE_IN_REGISTER 32
#define EXCEPTION_ACTION_CODE_MASK 31

typedef struct CatchRecord {
    /* 0x00 */ u8 *mObject;
    /* 0x04 */ const u8 *mTypeName;
    /* 0x08 */ void (*mDestructor)(void *, s32);
    /* 0x0c */ void *mObjectPointer;
    /* 0x10 */ u8 *mAdjustedPointer;
    /* 0x14 */ u8 *mAction;
} CatchRecord;

void RunUnwindActions(ThrowState *state, UnwindInfo *info, u8 *target);
