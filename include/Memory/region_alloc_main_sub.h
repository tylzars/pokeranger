#pragma once

#include "types.h"
#include "Memory/region_alloc.h"

RegionBlock *AllocInSubRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
RegionBlock *AllocInMainRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
