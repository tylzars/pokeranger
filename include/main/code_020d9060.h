#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

extern "C" s32 __FindExceptionTable(UnwindInfo *a, u32 b);

extern "C" u8 *SkipFrameHeader(u8 *a);
extern "C" void ReadFrameHeader(ThrowState *a, UnwindInfo *b);
extern "C" u32 UnwindFrame(ThrowState *a, UnwindInfo *b);
