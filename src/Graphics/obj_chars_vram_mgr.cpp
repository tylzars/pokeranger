#include "Graphics/obj_chars_vram_mgr.h"
#include "Memory/block_heap.h"

#pragma thumb off

CharsVramRef *FreeCharsVramRef(CharsVramRef *ref) {
    if (ref->mBlock != NULL) {
        FreeCharsVramBlock(ref->mMgr, &ref->mBlock);
    }
    return ref;
}
#pragma thumb on

#pragma thumb off

static inline void InitBlockHeap(BlockHeap *heap, u32 size) {
    if (heap->mHead != NULL) {
        NopBlockHeap(heap);
    }
    heap->mStart = 0;
    heap->mEnd = size;
}

ObjCharsVramMgr::ObjCharsVramMgr(u32 vramSize) {
    InitBlockHeap(&mVramHeap, vramSize);
    InitBlockHeap(&mNodeHeap, CHARS_VRAM_BLOCK_COUNT);
    HeapBlock *node = mNodes;
    for (s32 i = 0; i < CHARS_VRAM_BLOCK_COUNT; i++, node++) {
        AllocHeapBlockFromStart(&mNodeHeap, node, 1, 1);
    }
    CharsVramRef *ref = mRefs;
    for (s32 i = 0; i < CHARS_VRAM_BLOCK_COUNT; i++, ref++) {
        if (ref != NULL) {
            ref->mBlock = NULL;
            ref->mMgr = this;
        }
    }
}
#pragma thumb on

#pragma thumb off

CharsVramRef *AllocCharsVram(ObjCharsVramMgr *mgr, u32 size, u32 alignment) {
    HeapBlock *node = mgr->mNodeHeap.mHead;
    HeapBlock *block;
    CharsVramRef *ref;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&mgr->mVramHeap, node, size, alignment);
    if (block != NULL) {
        ref = mgr->mRefs;
        for (i = 0; i < CHARS_VRAM_BLOCK_COUNT; i++) {
            if (ref->mBlock == NULL) {
                ref->mBlock = block;
                return ref;
            }
            ref++;
        }
    } else {
        NopBlockHeapWrapper(&mgr->mVramHeap);
    }
    AllocHeapBlockFromStart(&mgr->mNodeHeap, node, 1, 1);
    return NULL;
}

void FreeCharsVramBlock(ObjCharsVramMgr *mgr, HeapBlock **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&mgr->mNodeHeap, *block, 1, 1);
        }
        *block = NULL;
    }
}
#pragma thumb on

#pragma thumb off

void ResetVramHeap(BlockHeap *heap, u32 size) {
    if (heap->mHead != NULL) {
        NopBlockHeap(heap);
    }
    heap->mStart = 0;
    heap->mEnd = size;
}
#pragma thumb on

#pragma thumb off

void NopBlockHeapWrapper(BlockHeap *heap) {
    NopBlockHeap(heap);
}
#pragma thumb on
