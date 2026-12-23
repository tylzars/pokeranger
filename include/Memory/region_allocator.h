#pragma once

#include "types.h"
#include "Memory/block_heap.h"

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

    /* 0x00 */ HeapBlock *mBlock;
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

void FreeSubRegionBlock(RegionAllocator *allocator, HeapBlock **block);
void FreeMainRegionBlock(RegionAllocator *allocator, HeapBlock **block);

void FreeRegionBlock(RegionAllocator *allocator, HeapBlock **block);

RegionBlock *AllocInSubRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);
RegionBlock *AllocInMainRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment);

void SetRegionRangesEx(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                       u32 start3, u32 end3, u32 start4, u32 end4, u32 start5, u32 end5, u32 start6, u32 end6,
                       u32 start7, u32 end7);
void SetRegionRanges(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                     u32 start3, u32 end3);

struct RegionAllocator;

extern RegionAllocator *gRegionAllocator;

u32 GetBlockOffset(RegionBlock *block);
