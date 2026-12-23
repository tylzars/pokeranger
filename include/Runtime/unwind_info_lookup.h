#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

extern "C" void LookupUnwindInfo(u32 address, UnwindInfo *info);
