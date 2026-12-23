#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct RangeAllocator {
    RangeAllocator();
    ~RangeAllocator();

    /* 0x000 */ BlockHeap mFirstRange;
    /* 0x010 */ BlockHeap mSecondRange;
    /* 0x020 */ BlockHeap mFreeNodes;
    /* 0x030 */ HeapBlock mNodes[32];
    /* 0x2b0 */ HeapBlock *mBlocks[32];
};

void FreeRangeBlock(RangeAllocator *allocator, HeapBlock **block);
HeapBlock **AllocInRange(RangeAllocator *allocator, u32 size, s32 useFirst);
