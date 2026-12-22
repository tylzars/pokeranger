#include "main/code_02095b14.h"
#include "main/code_020b51f8.h"

#pragma thumb off

Unk02095d20 *func_02095d20(Unk02095d20 *ref) {
    if (ref->mUnk_00 != 0) {
        FreeCharsVramBlock(ref->mUnk_04, (Unk020b5214B **) ref);
    }
    return ref;
}
#pragma thumb on

#pragma thumb off

static inline void InitBlockHeap(Unk020b51f8 *heap, u32 size) {
    if (heap->mUnk_08 != NULL) {
        NopBlockHeap(heap);
    }
    heap->mUnk_00 = 0;
    heap->mUnk_04 = size;
}

Unk02095b54 *func_02095c48(Unk02095b54 *mgr, u32 vramSize) {
    *(s32 *) &mgr->mUnk_0000.mStart = 0;
    mgr->mUnk_0000.mEnd = 0;
    mgr->mUnk_0000.mHead = NULL;
    mgr->mUnk_0000.mTail = NULL;
    mgr->mUnk_0010.mStart = 0;
    mgr->mUnk_0010.mEnd = 0;
    mgr->mUnk_0010.mHead = NULL;
    mgr->mUnk_0010.mTail = NULL;
    InitBlockHeap((Unk020b51f8 *) &mgr->mUnk_0000, vramSize);
    InitBlockHeap((Unk020b51f8 *) &mgr->mUnk_0010, 512);
    Unk020b5214B *node = mgr->mUnk_0020;
    for (s32 i = 0; i < 512; i++, node++) {
        AllocHeapBlockFromStart(&mgr->mUnk_0010, node, 1, 1);
    }
    CharsVramRef *ref = mgr->mUnk_2820;
    for (s32 i = 0; i < 512; i++, ref++) {
        if (ref != NULL) {
            ref->mBlock = NULL;
            ref->mMgr = (u32) mgr;
        }
    }
    return mgr;
}
#pragma thumb on

#pragma thumb off

CharsVramRef *func_02095b9c(Unk02095b54 *mgr, u32 size, u32 alignment) {
    Unk020b5214B *node = mgr->mUnk_0010.mHead;
    Unk020b5214B *block;
    CharsVramRef *ref;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&mgr->mUnk_0000, node, size, alignment);
    if (block != NULL) {
        ref = mgr->mUnk_2820;
        for (i = 0; i < 512; i++) {
            if (ref->mBlock == NULL) {
                ref->mBlock = block;
                return ref;
            }
            ref++;
        }
    } else {
        NopBlockHeapWrapper((Unk020b51f8 *) mgr);
    }
    AllocHeapBlockFromStart(&mgr->mUnk_0010, node, 1, 1);
    return NULL;
}

void FreeCharsVramBlock(Unk02095b54 *mgr, Unk020b5214B **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&mgr->mUnk_0010, *block, 1, 1);
        }
        *block = NULL;
    }
}
#pragma thumb on

#pragma thumb off

void func_02095b20(Unk020b51f8 *heap, u32 size) {
    if (heap->mUnk_08 != NULL) {
        NopBlockHeap(heap);
    }
    heap->mUnk_00 = 0;
    heap->mUnk_04 = size;
}
#pragma thumb on

#pragma thumb off

void NopBlockHeapWrapper(Unk020b51f8 *heap) {
    NopBlockHeap(heap);
}
#pragma thumb on
