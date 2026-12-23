#pragma once

#include "types.h"

struct BlockHeap;

struct HeapBlock {
    HeapBlock() {}
    static void *operator new(unsigned long size, void *place) {
        return place;
    }
    /* 0x00 */ u32 mStart;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ HeapBlock *mPrev;
    /* 0x0c */ HeapBlock *mNext;
    /* 0x10 */ BlockHeap *mHeap;
};

// First-fit allocator over an address range.
struct BlockHeap {
    BlockHeap() : mStart(0), mEnd(0), mHead(0), mTail(0) {}

    /* 0x00 */ u32 mStart;
    /* 0x04 */ u32 mEnd;
    /* 0x08 */ HeapBlock *mHead;
    /* 0x0c */ HeapBlock *mTail;
};

HeapBlock *AllocHeapBlockFromEnd(BlockHeap *heap, HeapBlock *node, u32 size, u32 alignment);
HeapBlock *AllocHeapBlockFromStart(BlockHeap *heap, HeapBlock *node, u32 size, u32 alignment);

HeapBlock *RemoveHeapBlock(HeapBlock *block);

void NopBlockHeap(BlockHeap *heap);
