#pragma once

#include "types.h"
#include "Memory/block_heap.h"

void NopBlockHeapWrapper(BlockHeap *heap);

// blocks and block records of one tile VRAM manager
#define CHARS_VRAM_BLOCK_COUNT 512
void ResetVramHeap(BlockHeap *heap, u32 size);

struct ObjCharsVramMgr;

struct CharsVramRef {
    /* 0x00 */ HeapBlock *mBlock;
    /* 0x04 */ ObjCharsVramMgr *mMgr;
};

struct ObjCharsVramMgr {
    ObjCharsVramMgr(u32 vramSize);

    /* 0x0000 */ BlockHeap mVramHeap;
    /* 0x0010 */ BlockHeap mNodeHeap;
    /* 0x0020 */ HeapBlock mNodes[CHARS_VRAM_BLOCK_COUNT];
    /* 0x2820 */ CharsVramRef mRefs[CHARS_VRAM_BLOCK_COUNT];
};

void FreeCharsVramBlockAndClearPointer(ObjCharsVramMgr *mgr, HeapBlock **block);
CharsVramRef *AllocCharsVram(ObjCharsVramMgr *mgr, u32 size, u32 alignment);

CharsVramRef *FreeCharsVramRef(CharsVramRef *ref);
