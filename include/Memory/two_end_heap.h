#pragma once

#include "types.h"
#include "Memory/initialize_class_and_arena_heap.h"

// Low bits of a block header word; the rest links to the neighbouring header
#define BLOCK_FREE 1
#define BLOCK_MARKED 2
#define BLOCK_TAG_MASK 3
// Block heap that hands out memory from both ends of one buffer
struct TwoEndHeap {
    /* 0x00 */ u32 *mLowEnd;
    /* 0x04 */ u32 *mHighEnd;
};

TwoEndHeap *InitTwoEndHeap(TwoEndHeap *heap, u32 *buffer, s32 size);

void FreeTwoEndBlock(TwoEndHeap *heap, u32 *block);
u32 *AllocTwoEndBlock(TwoEndHeap *heap, u32 size, s32 fromLow, u32 alignment, u8 reuseFreed, u8 mark);
u32 WalkTwoEndHeap(TwoEndHeap *heap);

BOOL IsInUsedBlock(TwoEndHeap *heap, u32 *address);
BOOL IsEndBlock(TwoEndHeap *heap, u32 *block);
BOOL HasBlockOfSpan(TwoEndHeap *heap, u32 span);
BOOL HasFreedBlock(TwoEndHeap *heap);
s32 GetTwoEndFreeSize(TwoEndHeap *heap, s32 alignment);
s32 CountTwoEndBlocks(TwoEndHeap *heap);
