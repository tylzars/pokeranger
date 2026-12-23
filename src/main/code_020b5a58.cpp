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

TextureVramMgr::TextureVramMgr()
    : mTextureRefs(0), mPaletteRefs(0), mFreeRefs(NULL), mReleasedRefs(NULL), mFreePendingRefs(NULL) {
    VramRef *ref;
    HeapBlock *node;
    s32 i;
    gTextureVramMgr = this;
    if (mFreeNodeHeap.mHead != NULL) {
        NopBlockHeap(&mFreeNodeHeap);
    }
    mFreeNodeHeap.mStart = 0;
    mFreeNodeHeap.mEnd = TEXTURE_VRAM_REF_COUNT;
    node = mFreeNodeBlocks;
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        AllocHeapBlockFromStart(&mFreeNodeHeap, node, 1, 1);
        node++;
    }
    ref = (VramRef *) ConstructArrayInBuffer((u8 *) AllocFromIndexedHeap(0x2808, 0), TEXTURE_VRAM_REF_COUNT, 0x14, 8,
                                             (void (*)(void *)) ConstructVramRef, (void (*)(void *)) DestructVramRef);
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        ref->mNext = mFreeRefs;
        if (ref->mNext != NULL) {
            ref->mNext->mPrev = ref;
        }
        ref->mPrev = NULL;
        mFreeRefs = ref;
        ref++;
    }
    ResetVramHeaps(this, 0x40000, 0x10000);
}
