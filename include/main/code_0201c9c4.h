#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct RegionBlock {
    /* 0x00 */ HeapBlock *mNode;
    /* 0x04 */ u32 mOffset;
};

struct RegionAllocator {
    RegionAllocator();
    ~RegionAllocator();

    /* 0x000 */ u32 mRegionStarts[8];
    /* 0x020 */ signed char mRegionRanges[8];
    /* 0x028 */ u8 mRegionFromStart[8];
    /* 0x030 */ BlockHeap mRanges[8];
    /* 0x0b0 */ HeapBlock mNodes[128];
    /* 0xab0 */ BlockHeap mFreeNodes;
    /* 0xac0 */ RegionBlock mBlocks[128];
};

RegionBlock *AllocInRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
