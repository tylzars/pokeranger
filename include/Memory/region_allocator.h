#pragma once

#include "types.h"
#include "Memory/region_alloc.h"

void FreeSubRegionBlock(RegionAllocator *allocator, HeapBlock **block);
void FreeMainRegionBlock(RegionAllocator *allocator, HeapBlock **block);
