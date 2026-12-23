#pragma once

#include "types.h"
#include "main/code_0201c9c4.h"

void FreeSubRegionBlock(RegionAllocator *allocator, HeapBlock **block);
void FreeMainRegionBlock(RegionAllocator *allocator, HeapBlock **block);
