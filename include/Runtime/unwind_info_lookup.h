#pragma once

#include "types.h"
#include "unwind_action_code_read.h"

extern "C" void LookupUnwindInfo(u32 address, UnwindInfo *info);
