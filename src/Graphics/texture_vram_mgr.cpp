#include "Graphics/texture_vram_mgr.h"
#include "Graphics/texture_vram_mgr_ctor.h"
#include "Memory/new_and_delete.h"
#include "Memory/block_heap.h"
#include "Graphics/call_queue.h"
#include "Graphics/texture_vram.h"
#include "Mode/sound_mgr_and_game.h"
#include "Graphics/texture_vram_mgr_dtor.h"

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

TextureVramMgr::~TextureVramMgr() {
    while (mReleasedRefs != NULL || mFreePendingRefs != NULL) {
        FreeDelayedVramRefs(this);
    }
    gTextureVramMgr = NULL;
}

VramRef *AllocTextureRefFromStart(TextureVramMgr *manager, u32 size) {
    HeapBlock *node = manager->mFreeNodeHeap.mHead;
    HeapBlock *block;
    VramRef *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&manager->mTextureHeap, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mFreeNodeHeap, node, 1, 1);
        return NULL;
    }
    ref = manager->mFreeRefs;
    manager->mFreeRefs = ref->mNext;
    if (manager->mFreeRefs != NULL) {
        manager->mFreeRefs->mPrev = NULL;
    }
    InitVramRef(ref, block);
    ref->mNext = manager->mTextureRefs;
    if (manager->mTextureRefs != NULL) {
        manager->mTextureRefs->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mTextureRefs = ref;
    return ref;
}

VramRef *AllocTextureRefFromEnd(TextureVramMgr *manager, u32 size) {
    HeapBlock *node = manager->mFreeNodeHeap.mHead;
    HeapBlock *block;
    VramRef *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromEnd(&manager->mTextureHeap, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mFreeNodeHeap, node, 1, 1);
        return NULL;
    }
    ref = manager->mFreeRefs;
    manager->mFreeRefs = ref->mNext;
    if (manager->mFreeRefs != NULL) {
        manager->mFreeRefs->mPrev = NULL;
    }
    InitVramRef(ref, block);
    ref->mNext = manager->mTextureRefs;
    if (manager->mTextureRefs != NULL) {
        manager->mTextureRefs->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mTextureRefs = ref;
    return ref;
}

void ReleaseTextureRef(TextureVramMgr *manager, VramRef *ref) {
    VramRef *neighbor = ref->mNext;
    if (neighbor != NULL) {
        neighbor->mPrev = ref->mPrev;
    }
    neighbor = ref->mPrev;
    if (neighbor != NULL) {
        neighbor->mNext = ref->mNext;
    }
    if (manager->mTextureRefs == ref) {
        manager->mTextureRefs = ref->mNext;
    }
    ref->mNext = manager->mReleasedRefs;
    if (ref->mNext != NULL) {
        ref->mNext->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mReleasedRefs = ref;
}

VramRef *AllocPaletteRefFromStart(TextureVramMgr *manager, u32 size) {
    HeapBlock *node = manager->mFreeNodeHeap.mHead;
    HeapBlock *block;
    VramRef *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&manager->mPaletteHeap, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mFreeNodeHeap, node, 1, 1);
        return NULL;
    }
    ref = manager->mFreeRefs;
    manager->mFreeRefs = ref->mNext;
    if (manager->mFreeRefs != NULL) {
        manager->mFreeRefs->mPrev = NULL;
    }
    InitVramRef(ref, block);
    ref->mNext = manager->mPaletteRefs;
    if (manager->mPaletteRefs != NULL) {
        manager->mPaletteRefs->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mPaletteRefs = ref;
    return ref;
}

VramRef *AllocPaletteRefFromEnd(TextureVramMgr *manager, u32 size) {
    HeapBlock *node = manager->mFreeNodeHeap.mHead;
    HeapBlock *block;
    VramRef *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromEnd(&manager->mPaletteHeap, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mFreeNodeHeap, node, 1, 1);
        return NULL;
    }
    ref = manager->mFreeRefs;
    manager->mFreeRefs = ref->mNext;
    if (manager->mFreeRefs != NULL) {
        manager->mFreeRefs->mPrev = NULL;
    }
    InitVramRef(ref, block);
    ref->mNext = manager->mPaletteRefs;
    if (manager->mPaletteRefs != NULL) {
        manager->mPaletteRefs->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mPaletteRefs = ref;
    return ref;
}

void ReleasePaletteRef(TextureVramMgr *manager, VramRef *ref) {
    VramRef *neighbor = ref->mNext;
    if (neighbor != NULL) {
        neighbor->mPrev = ref->mPrev;
    }
    neighbor = ref->mPrev;
    if (neighbor != NULL) {
        neighbor->mNext = ref->mNext;
    }
    if (manager->mPaletteRefs == ref) {
        manager->mPaletteRefs = ref->mNext;
    }
    ref->mNext = manager->mReleasedRefs;
    if (ref->mNext != NULL) {
        ref->mNext->mPrev = ref;
    }
    ref->mPrev = NULL;
    manager->mReleasedRefs = ref;
}

void ResetVramHeaps(TextureVramMgr *manager, u32 textureSize, u32 paletteSize) {
    FreeAllReleasedVramRefs(manager);
    if (manager->mTextureHeap.mHead != NULL) {
        NopBlockHeap(&manager->mTextureHeap);
    }
    manager->mTextureHeap.mStart = 16;
    manager->mTextureHeap.mEnd = textureSize;
    if (manager->mPaletteHeap.mHead != NULL) {
        NopBlockHeap(&manager->mPaletteHeap);
    }
    manager->mPaletteHeap.mStart = 16;
    manager->mPaletteHeap.mEnd = paletteSize;
    NopVramManagerHeaps(manager);
}

void FreeAllReleasedVramRefs(TextureVramMgr *manager) {
    while (manager->mReleasedRefs != NULL || manager->mFreePendingRefs != NULL) {
        FreeDelayedVramRefs(manager);
    }
}

void FreeDelayedVramRefs(TextureVramMgr *manager) {
    VramRef *ref;
    VramRef *nextRef;
    ref = manager->mFreePendingRefs;
    if (ref != NULL) {
        do {
            nextRef = ref->mNext;
            if (ref->mBlock != NULL) {
                RemoveHeapBlock(ref->mBlock);
                AllocHeapBlockFromStart(&manager->mFreeNodeHeap, ref->mBlock, 1, 1);
            }
            InitVramRef(ref, NULL);
            ref->mNext = manager->mFreeRefs;
            if (manager->mFreeRefs != NULL) {
                manager->mFreeRefs->mPrev = ref;
            }
            ref->mPrev = NULL;
            manager->mFreeRefs = ref;
            ref = nextRef;
        } while (nextRef != NULL);
    }
    manager->mFreePendingRefs = manager->mReleasedRefs;
    manager->mReleasedRefs = NULL;
}

void NopVramManagerHeaps(TextureVramMgr *manager) {
    NopBlockHeap(&manager->mTextureHeap);
    NopBlockHeap(&manager->mPaletteHeap);
}

#pragma thumb on
