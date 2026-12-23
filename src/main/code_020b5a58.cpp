#include "main/code_020b5a58.h"
#include "main/code_020b20b0.h"
#include "main/code_020b51f8.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_020b62ac.h"
#include "main/code_02001184.h"
#define TEXTURE_VRAM_REF_COUNT 0x200

#pragma thumb off

TextureVramMgr *gTextureVramMgr;

void ConstructVramRef(VramRef *ref) {
    InitVramRef(ref, NULL);
}

VramRef *DestructVramRef(VramRef *ref) {
    HeapBlock *block = ref->mBlock;
    if (block != NULL) {
        RemoveHeapBlock(block);
        ::operator delete(block);
    }
    return ref;
}

TextureVramMgr::TextureVramMgr() {
    VramRef *q;
    HeapBlock *p;
    s32 i;
    mTextureRefs = 0;
    mPaletteRefs = 0;
    mFreeRefs = NULL;
    mReleasedRefs = NULL;
    mFreePendingRefs = NULL;
    mFreeNodeHeap.mStart = 0;
    mFreeNodeHeap.mEnd = 0;
    mFreeNodeHeap.mHead = NULL;
    mFreeNodeHeap.mTail = NULL;
    mTextureHeap.mStart = 0;
    mTextureHeap.mEnd = 0;
    mTextureHeap.mHead = NULL;
    mTextureHeap.mTail = NULL;
    mPaletteHeap.mStart = 0;
    mPaletteHeap.mEnd = 0;
    mPaletteHeap.mHead = NULL;
    mPaletteHeap.mTail = NULL;
    gTextureVramMgr = this;
    if (mFreeNodeHeap.mHead != NULL) {
        NopBlockHeap(&mFreeNodeHeap);
    }
    mFreeNodeHeap.mStart = 0;
    mFreeNodeHeap.mEnd = TEXTURE_VRAM_REF_COUNT;
    p = (HeapBlock *) ((u8 *) this + 0x14);
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        AllocHeapBlockFromStart(&mFreeNodeHeap, p, 1, 1);
        p++;
    }
    q = (VramRef *) ConstructArrayInBuffer((u8 *) AllocFromIndexedHeap(0x2808, 0), TEXTURE_VRAM_REF_COUNT, 0x14, 8,
                                           (void (*)(void *)) ConstructVramRef, (void (*)(void *)) DestructVramRef);
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        q->mNext = mFreeRefs;
        if (q->mNext != NULL) {
            q->mNext->mPrev = q;
        }
        q->mPrev = NULL;
        mFreeRefs = q;
        q++;
    }
    ResetVramHeaps(this, 0x40000, 0x10000);
}
