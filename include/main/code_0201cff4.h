#pragma once

#include "types.h"

struct RangeAllocator;

void ResetRanges(RangeAllocator *allocator);
void NopBlockSlotDestructor();
void ConstructBlockSlot(u32 *slot);

extern RangeAllocator *gRangeAllocator;
