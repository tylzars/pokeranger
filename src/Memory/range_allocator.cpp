#include "Memory/range_allocator.h"

RangeAllocator *gRangeAllocator;

BlockSlot::BlockSlot() {
    mBlock = NULL;
}

RangeAllocator::RangeAllocator() {
    s32 i;
    HeapBlock *node;
    gRangeAllocator = this;
    if (mFreeNodes.mHead != NULL) {
        NopBlockHeap(&mFreeNodes);
    }
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = RANGE_BLOCK_COUNT;
    node = mNodes;
    for (i = 0; i < RANGE_BLOCK_COUNT; i++) {
        AllocHeapBlockFromStart(&mFreeNodes, node, 1, 1);
        node++;
    }
}

RangeAllocator::~RangeAllocator() {
    gRangeAllocator = NULL;
}

BlockSlot::~BlockSlot() {}

void ResetRanges(RangeAllocator *allocator) {
    if (allocator->mMainRange.mHead != NULL) {
        NopBlockHeap(&allocator->mMainRange);
    }
    allocator->mMainRange.mStart = 0;
    allocator->mMainRange.mEnd = RANGE_SIZE;
    if (allocator->mSubRange.mHead != NULL) {
        NopBlockHeap(&allocator->mSubRange);
    }
    allocator->mSubRange.mStart = 0;
    allocator->mSubRange.mEnd = RANGE_SIZE;
}

HeapBlock **AllocInRange(RangeAllocator *allocator, u32 size, BOOL useMain) {
    HeapBlock *node = allocator->mFreeNodes.mHead;
    HeapBlock *block;
    HeapBlock **slot;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    if (useMain != 0) {
        block = AllocHeapBlockFromStart(&allocator->mMainRange, node, size, 0x20);
    } else {
        block = AllocHeapBlockFromStart(&allocator->mSubRange, node, size, 0x20);
    }
    if (block != NULL) {
        slot = &allocator->mBlocks[0].mBlock;
        for (i = 0; i < RANGE_BLOCK_COUNT; i++) {
            if (*slot == NULL) {
                *slot = block;
                return slot;
            }
            slot++;
        }
    }
    AllocHeapBlockFromStart(&allocator->mFreeNodes, node, 1, 1);
    return NULL;
}

void FreeRangeBlock(RangeAllocator *allocator, HeapBlock **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
