#pragma once

#include "types.h"

struct HeapBlockView {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ HeapBlockView *mNext;
};

struct Unk020b51f8 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ HeapBlockView *mUnk_08;
};

void NopBlockHeap(Unk020b51f8 *heap);

struct BlockHeap;

struct Unk020b5214B {
    Unk020b5214B() {}
    static void *operator new(unsigned long a, void *b) {
        return b;
    }
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b5214B *mUnk_08;
    /* 0x0c */ Unk020b5214B *mUnk_0c;
    /* 0x10 */ BlockHeap *mUnk_10;
};

// First-fit allocator over an address range.
struct BlockHeap {
    /* 0x00 */ u32 mStart;
    /* 0x04 */ u32 mEnd;
    /* 0x08 */ Unk020b5214B *mHead;
    /* 0x0c */ Unk020b5214B *mTail;
};

Unk020b5214B *AllocHeapBlockFromEnd(BlockHeap *heap, Unk020b5214B *node, u32 size, u32 alignment);
Unk020b5214B *AllocHeapBlockFromStart(BlockHeap *heap, Unk020b5214B *node, u32 size, u32 alignment);

Unk020b5214B *RemoveHeapBlock(Unk020b5214B *block);
