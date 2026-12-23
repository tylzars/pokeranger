#include "main/code_0201c9c4.h"
#include "main/code_020b51f8.h"
#include "main/code_020b20b0.h"

#pragma thumb on

// Allocates a block in a region and returns its record, or NULL when the region has no room for it.
RegionBlock *AllocInRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment) {
    HeapBlock *node = allocator->mFreeNodes.mHead;
    HeapBlock *block;
    u32 start;
    u32 position;
    RegionBlock *record;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    // One node is taken off the free list to describe the new block.
    RemoveHeapBlock(node);
    if (allocator->mRegionFromStart[region] != 0) {
        block = AllocHeapBlockFromStart(&allocator->mRanges[allocator->mRegionRanges[region]], node, size, alignment);
    } else {
        block = AllocHeapBlockFromEnd(&allocator->mRanges[allocator->mRegionRanges[region]], node, size, alignment);
    }
    if (block == NULL) {
        AllocHeapBlockFromStart(&allocator->mFreeNodes, node, 1, 1);
        return NULL;
    }
    start = allocator->mRegionStarts[region];
    position = block->mStart;
    if (position < start) {
        if (block != NULL) {
            RemoveHeapBlock(block);
            ::operator delete(block);
        }
        return NULL;
    }
    record = NULL;
    for (i = 0; i < REGION_BLOCK_COUNT; i++) {
        if (allocator->mBlocks[i].mNode == NULL) {
            record = &allocator->mBlocks[i];
            break;
        }
    }
    record->mOffset = position - start;
    record->mNode = block;
    return record;
}
