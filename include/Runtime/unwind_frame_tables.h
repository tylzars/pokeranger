#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

extern "C" s32 __FindExceptionTable(UnwindInfo *info, u32 address);

extern "C" u8 *SkipFrameHeader(u8 *data);
extern "C" void ReadFrameHeader(ThrowState *state, UnwindInfo *info);
extern "C" u32 UnwindFrame(ThrowState *state, UnwindInfo *info);
