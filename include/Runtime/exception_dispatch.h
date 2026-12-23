#pragma once

#include "types.h"
#include "Runtime/catch_type_match.h"
#include "Runtime/unwind_action_step.h"
#include "Runtime/unwind_actions.h"
#include "Runtime/array_runtime.h"
#include "Runtime/unwind_info_lookup.h"
#include "unwind_action_code_read.h"

typedef struct ExceptionSpec {
    /* 00 */ u32 mTypeCount;
    /* 04 */ u32 mCodeOffset;
    /* 08 */ s32 mRecordOffset;
    /* 0c */ u8 *mTypes;
} ExceptionSpec;

typedef struct ListedType {
    /* 00 */ u32 mName;
    /* 04 */ u32 mBaseOffset;
} ListedType;

extern "C" void ReadFrameHeader(ThrowState *state, UnwindInfo *info);
extern "C" void RestoreSavedRegistersAndJump(ThrowState *state, UnwindInfo *info, u32 continueAddress);

void DispatchThrow(ThrowState *state);
void StoreCaughtException(ThrowState *state, s32 recordOffset, u32 baseOffset);
u8 *FindMatchingCatch(ThrowState *state, UnwindInfo *info, u32 *baseOffset);
void EnterUnexpectedBlock(ThrowState *state, UnwindInfo *info, ExceptionSpec *spec, u8 *action);
BOOL IsTypeListed(const u8 *typeName, ExceptionSpec *spec);
CatchRecord *FindActiveCatch(ThrowState *state, UnwindInfo *info);
