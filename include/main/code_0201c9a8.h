#pragma once

#include "types.h"
#include "main/code_0201c9c4.h"

RegionBlock *AllocInSubRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
RegionBlock *AllocInMainRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
