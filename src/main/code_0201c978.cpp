#include "main/code_0201c978.h"
#include "main/code_020b51f8.h"

#pragma thumb on

void FreeRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
