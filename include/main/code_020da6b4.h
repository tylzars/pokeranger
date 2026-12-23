#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

UnwindEntry *SearchUnwindTable(UnwindEntry *table, s32 count, u32 address);
