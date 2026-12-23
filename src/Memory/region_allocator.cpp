#include "Memory/region_allocator.h"
#include "Memory/region_block_offset.h"
#include "Memory/region_alloc.h"
#include "Memory/region_allocator_global.h"
#include "Memory/block_heap.h"
#include "Memory/region_ranges.h"
#include "Memory/new_and_delete.h"
#include "Memory/region_alloc_main_sub.h"
#include "Memory/region_block_free.h"

u32 GetBlockOffset(RegionBlock *block) {
    return block->mOffset;
}

RegionBlock::RegionBlock() {
    mNode = NULL;
}

#pragma thumb off

Range::Range() {}

#pragma thumb on

RegionAllocator *gRegionAllocator;

RegionAllocator::RegionAllocator() {
    s32 i;
    HeapBlock *node;
    gRegionAllocator = this;
    if (mFreeNodes.mHead != NULL) {
        NopBlockHeap(&mFreeNodes);
    }
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = REGION_BLOCK_COUNT;
    node = mNodes;
    for (i = 0; i < REGION_BLOCK_COUNT; i++) {
        AllocHeapBlockFromStart(&mFreeNodes, node, 1, 1);
        node++;
    }
}

RegionAllocator::~RegionAllocator() {
    gRegionAllocator = NULL;
}

RegionBlock::~RegionBlock() {}

#pragma thumb off

Range::~Range() {}

#pragma thumb on

void SetRegionRanges(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                     u32 start3, u32 end3) {
    SetRegionRangesEx(allocator, start0, end0, start1, end1, start2, end2, start3, end3, 0, 0, 0, 0, 0, 0, 0, 0);
}

// Takes a start and end per region, merges overlapping ones of a screen and picks which end each region allocates from.
void SetRegionRangesEx(RegionAllocator *allocator, u32 start0, u32 end0, u32 start1, u32 end1, u32 start2, u32 end2,
                       u32 start3, u32 end3, u32 start4, u32 end4, u32 start5, u32 end5, u32 start6, u32 end6,
                       u32 start7, u32 end7) {
    allocator->mRegionStarts[0] = start0;
    allocator->mRegionStarts[1] = start1;
    allocator->mRegionStarts[2] = start2;
    allocator->mRegionStarts[3] = start3;
    allocator->mRegionStarts[4] = start4;
    allocator->mRegionStarts[5] = start5;
    allocator->mRegionStarts[6] = start6;
    allocator->mRegionStarts[7] = start7;
    u32 starts[REGION_COUNT];
    u32 ends[REGION_COUNT];
    u32 rangeStarts[REGION_COUNT];
    u32 rangeEnds[REGION_COUNT];
    u8 rangeUsed[REGION_COUNT];
    starts[0] = start0;
    ends[0] = end0;
    starts[1] = start1;
    ends[1] = end1;
    starts[2] = start2;
    ends[2] = end2;
    starts[3] = start3;
    ends[3] = end3;
    starts[4] = start4;
    ends[4] = end4;
    starts[5] = start5;
    ends[5] = end5;
    starts[6] = start6;
    ends[6] = end6;
    starts[7] = start7;
    ends[7] = end7;
    s32 rangeCount = 0;
    for (s32 x = 0; x < REGION_COUNT; x++) {
        allocator->mRegionRanges[x] = -1;
        if (starts[x] != ends[x]) {
            for (s32 other = 0; other < x; other++) {
                if (allocator->mRegionRanges[other] == -1) {
                    continue;
                }
                BOOL isMain = x < SUB_REGION_FIRST ? TRUE : FALSE;
                BOOL isOtherMain = other < SUB_REGION_FIRST ? TRUE : FALSE;
                if (isMain == isOtherMain) {
                    if ((starts[x] <= starts[other] && starts[other] < ends[x]) ||
                        (starts[other] <= starts[x] && starts[x] < ends[other])) {
                        allocator->mRegionRanges[x] = allocator->mRegionRanges[other];
                        s32 range = allocator->mRegionRanges[x];
                        if (rangeStarts[range] > starts[x]) {
                            rangeStarts[range] = starts[x];
                        }
                        if (rangeEnds[range] < ends[x]) {
                            rangeEnds[range] = ends[x];
                        }
                        break;
                    }
                }
            }
            if (allocator->mRegionRanges[x] == -1) {
                allocator->mRegionRanges[x] = rangeCount;
                s32 newRange = allocator->mRegionRanges[x];
                rangeStarts[newRange] = starts[x];
                rangeEnds[newRange] = ends[x];
                rangeUsed[newRange] = TRUE;
                rangeCount++;
            }
        }
    }
    for (s32 x = 0; x < rangeCount - 1; x++) {
        if (rangeUsed[x] != FALSE) {
            for (s32 other = x + 1; other < rangeCount; other++) {
                if (rangeUsed[other] == FALSE) {
                    continue;
                }
                BOOL isLow = x < 4 ? TRUE : FALSE;
                BOOL isOtherLow = other < 4 ? TRUE : FALSE;
                if (isLow == isOtherLow) {
                    if ((rangeStarts[x] <= rangeStarts[other] && rangeStarts[other] < rangeEnds[x]) ||
                        (rangeStarts[other] <= rangeStarts[x] && rangeStarts[x] < rangeEnds[other])) {
                        rangeStarts[x] = rangeStarts[x] < rangeStarts[other] ? rangeStarts[x] : rangeStarts[other];
                        rangeEnds[x] = rangeEnds[x] > rangeEnds[other] ? rangeEnds[x] : rangeEnds[other];
                        for (s32 region = 0; region < REGION_COUNT; region++) {
                            if (other == allocator->mRegionRanges[region]) {
                                allocator->mRegionRanges[region] = x;
                            }
                        }
                        rangeUsed[other] = FALSE;
                    }
                }
            }
        }
    }
    for (s32 range = 0; range < rangeCount; range++) {
        if (rangeUsed[range] != FALSE) {
            s32 fromStartCount = 0;
            s32 fromEndCount = 0;
            s32 wholeCount = 0;
            for (s32 y = 0; y < REGION_COUNT; y++) {
                if (range == allocator->mRegionRanges[y]) {
                    BOOL atStart = starts[y] == rangeStarts[range] ? TRUE : FALSE;
                    BOOL atEnd = ends[y] == rangeEnds[range] ? TRUE : FALSE;
                    if (atStart != FALSE && atEnd != FALSE) {
                        wholeCount++;
                    } else if (atStart != FALSE) {
                        allocator->mRegionFromStart[y] = TRUE;
                        fromStartCount++;
                    } else if (atEnd != FALSE) {
                        allocator->mRegionFromStart[y] = FALSE;
                        fromEndCount++;
                    }
                }
            }
            if (wholeCount > 0) {
                for (s32 y = 0; y < REGION_COUNT; y++) {
                    if (range == allocator->mRegionRanges[y]) {
                        BOOL atStart = starts[y] == rangeStarts[range] ? TRUE : FALSE;
                        BOOL atEnd = ends[y] == rangeEnds[range] ? TRUE : FALSE;
                        if (y >= SUB_REGION_FIRST) {
                            if (y == SUB_REGION_FIRST) {
                                allocator->mRegionFromStart[y] = FALSE;
                                fromEndCount++;
                            } else {
                                allocator->mRegionFromStart[y] = TRUE;
                                fromStartCount++;
                            }
                        } else if (atStart != FALSE && atEnd != FALSE) {
                            if (fromEndCount > 0 || (fromStartCount == 0 && fromEndCount == 0)) {
                                allocator->mRegionFromStart[y] = TRUE;
                                fromStartCount++;
                            } else {
                                allocator->mRegionFromStart[y] = FALSE;
                                fromEndCount++;
                            }
                        }
                    }
                }
            }
        }
    }
    for (s32 x = 0; x < rangeCount; x++) {
        if (rangeUsed[x] != FALSE) {
            u32 rangeStart;
            u32 rangeEnd;
            rangeEnd = rangeEnds[x];
            rangeStart = rangeStarts[x];
            if (allocator->mRanges[x].mHead != 0) {
                NopBlockHeap(&allocator->mRanges[x]);
            }
            allocator->mRanges[x].mStart = rangeStart;
            allocator->mRanges[x].mEnd = rangeEnd;
        }
    }
}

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

RegionBlock *AllocInMainRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment) {
    return AllocInRegion(allocator, region, size, alignment);
}

RegionBlock *AllocInSubRegion(RegionAllocator *allocator, s32 region, u32 size, u32 alignment) {
    return AllocInRegion(allocator, region + SUB_REGION_FIRST, size, alignment);
}

void FreeRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}

void FreeMainRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    FreeRegionBlock(allocator, block);
}

void FreeSubRegionBlock(RegionAllocator *allocator, HeapBlock **block) {
    FreeRegionBlock(allocator, block);
}
