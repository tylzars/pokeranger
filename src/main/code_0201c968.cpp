#include "main/code_0201c968.h"
#include "main/code_0201c978.h"

void FreeMainRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    FreeRegionBlock(allocator, block);
}

void FreeSubRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    FreeRegionBlock(allocator, block);
}
