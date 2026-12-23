#pragma once

#include "types.h"
#include "unwind_action_code_read.h"

UnwindEntry *SearchUnwindTable(UnwindEntry *table, s32 count, u32 address);
