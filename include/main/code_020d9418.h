#pragma once

#include "types.h"
#include "main/code_020da798.h"
#include "main/code_020da1f4.h"
#include "main/code_020d9978.h"
#include "main/code_020da9a4.h"
#include "main/code_020da5a4.h"
#include "swi_runtime_support_4.h"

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

extern "C" void ReadFrameHeader(Unk020da588D *a, Unk020da588B *b);
extern "C" void RestoreSavedRegistersAndJump(Unk020da588D *a, Unk020da588B *b, u32 c);

void DispatchThrow(Unk020da588D *state);
void StoreCaughtException(Unk020da588D *state, s32 recordOffset, u32 baseOffset);
u8 *FindMatchingCatch(Unk020da588D *state, Unk020da588B *info, u32 *baseOffset);
void EnterUnexpectedBlock(Unk020da588D *state, Unk020da588B *info, ExceptionSpec *spec, u8 *action);
BOOL IsTypeListed(const u8 *typeName, ExceptionSpec *spec);
CatchRecord *FindActiveCatch(Unk020da588D *state, Unk020da588B *info);
