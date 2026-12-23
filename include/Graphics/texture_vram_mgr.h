#pragma once

#include "types.h"
#include "Memory/block_heap.h"
#include "Memory/new_and_delete.h"
#include "Runtime/array_runtime.h"

// Counted reference to one VRAM block; mSource lets equal loads share it.
struct VramRef {
    /* 00 */ u32 mRefCount;
    /* 04 */ HeapBlock *mBlock;
    /* 08 */ VramRef *mPrev;
    /* 0c */ VramRef *mNext;
    /* 10 */ const void *mSource;
};

// Texture and palette VRAM; a released block is freed by the second update after its release.
class TextureVramMgr {
public:
    TextureVramMgr();
    ~TextureVramMgr();
    static void operator delete(void *block) {
        ::operator delete(block);
    }

    /* 0000 */ VramRef *mTextureRefs;
    /* 0004 */ VramRef *mPaletteRefs;
    /* 0008 */ VramRef *mFreeRefs;
    /* 000c */ VramRef *mReleasedRefs;
    /* 0010 */ VramRef *mFreePendingRefs;
    /* 0014 */ HeapBlock mFreeNodeBlocks[0x200];
    /* 2814 */ BlockHeap mFreeNodeHeap;
    /* 2824 */ BlockHeap mTextureHeap;
    /* 2834 */ BlockHeap mPaletteHeap;
};

void NopVramManagerHeaps(TextureVramMgr *manager);
void FreeDelayedVramRefs(TextureVramMgr *manager);
void FreeAllReleasedVramRefs(TextureVramMgr *manager);
void ResetVramHeaps(TextureVramMgr *manager, u32 textureSize, u32 paletteSize);

void ReleasePaletteRef(TextureVramMgr *manager, VramRef *ref);

VramRef *AllocPaletteRefFromEnd(TextureVramMgr *manager, u32 size);
VramRef *AllocPaletteRefFromStart(TextureVramMgr *manager, u32 size);

void ReleaseTextureRef(TextureVramMgr *manager, VramRef *ref);

VramRef *AllocTextureRefFromEnd(TextureVramMgr *manager, u32 size);
VramRef *AllocTextureRefFromStart(TextureVramMgr *manager, u32 size);

VramRef *DestructVramRef(VramRef *ref);
void ConstructVramRef(VramRef *ref);

extern TextureVramMgr *gTextureVramMgr;
