#include "main/code_0201c9a8.h"

#pragma thumb on

RegionBlock *AllocInMainRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment) {
    return AllocInRegion(allocator, region, size, alignment);
}

RegionBlock *AllocInSubRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment) {
    return AllocInRegion(allocator, region + SUB_REGION_FIRST, size, alignment);
}
