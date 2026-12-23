#pragma once

#include "types.h"
#include "Memory/region_alloc.h"

void FreeRegionBlock(RegionAllocator *allocator, HeapBlock **block);
