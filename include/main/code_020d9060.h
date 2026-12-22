#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

extern "C" s32 __FindExceptionTable(Unk020da588B *a, u32 b);

extern "C" u8 *SkipFrameHeader(u8 *a);
extern "C" void ReadFrameHeader(Unk020da588D *a, Unk020da588B *b);
extern "C" u32 UnwindFrame(Unk020da588D *a, Unk020da588B *b);
