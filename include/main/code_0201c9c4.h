#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

// Regions 0 to 3 serve the main screen, 4 to 7 the sub screen.
#define REGION_COUNT 8
#define SUB_REGION_FIRST 4
#define REGION_BLOCK_COUNT 128

struct Range : public BlockHeap {
    Range();
    ~Range();
};

struct RegionBlock {
    RegionBlock();
    ~RegionBlock();

    /* 0x00 */ HeapBlock *mNode;
    /* 0x04 */ u32 mOffset;
};

struct RegionAllocator {
    RegionAllocator();
    ~RegionAllocator();

    /* 0x000 */ u32 mRegionStarts[REGION_COUNT];
    /* 0x020 */ signed char mRegionRanges[REGION_COUNT];
    /* 0x028 */ u8 mRegionFromStart[REGION_COUNT];
    /* 0x030 */ Range mRanges[REGION_COUNT];
    /* 0x0b0 */ HeapBlock mNodes[REGION_BLOCK_COUNT];
    /* 0xab0 */ BlockHeap mFreeNodes;
    /* 0xac0 */ RegionBlock mBlocks[REGION_BLOCK_COUNT];
};

RegionBlock *AllocInRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
