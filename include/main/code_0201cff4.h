#pragma once

#include "types.h"

struct RangeAllocator;

void ResetRanges(RangeAllocator *allocator);

extern RangeAllocator *gRangeAllocator;
