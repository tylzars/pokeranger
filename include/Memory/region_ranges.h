#pragma once

#include "types.h"
#include "Memory/region_alloc.h"

void SetRegionRangesEx(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                       u32 start3, u32 end3, u32 start4, u32 end4, u32 start5, u32 end5, u32 start6, u32 end6,
                       u32 start7, u32 end7);
void SetRegionRanges(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                     u32 start3, u32 end3);
