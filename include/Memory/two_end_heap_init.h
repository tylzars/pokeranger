#pragma once

#include "types.h"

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
