#include "main/code_0201cff4.h"
#include "main/code_020b51f8.h"
#include "main/code_0201cf54.h"

RangeAllocator *gRangeAllocator;

#pragma thumb on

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
    if (allocator->mFirstRange.mHead != NULL) {
        NopBlockHeap(&allocator->mFirstRange);
    }
    allocator->mFirstRange.mStart = 0;
    allocator->mFirstRange.mEnd = RANGE_SIZE;
    if (allocator->mSecondRange.mHead != NULL) {
        NopBlockHeap(&allocator->mSecondRange);
    }
    allocator->mSecondRange.mStart = 0;
    allocator->mSecondRange.mEnd = RANGE_SIZE;
}
