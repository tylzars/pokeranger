#pragma once

#include "types.h"
#include "Memory/block_heap.h"

#define RANGE_BLOCK_COUNT 32
#define RANGE_SIZE 0x200

struct BlockSlot {
    BlockSlot();
    ~BlockSlot();

    /* 0x00 */ HeapBlock *mBlock;
};

struct RangeAllocator {
    RangeAllocator();
    ~RangeAllocator();

    /* 0x000 */ BlockHeap mFirstRange;
    /* 0x010 */ BlockHeap mSecondRange;
    /* 0x020 */ BlockHeap mFreeNodes;
    /* 0x030 */ HeapBlock mNodes[RANGE_BLOCK_COUNT];
    /* 0x2b0 */ BlockSlot mBlocks[RANGE_BLOCK_COUNT];
};

void FreeRangeBlock(RangeAllocator *allocator, HeapBlock **block);
HeapBlock **AllocInRange(RangeAllocator *allocator, u32 size, BOOL useFirst);

struct RangeAllocator;

void ResetRanges(RangeAllocator *allocator);

extern RangeAllocator *gRangeAllocator;
