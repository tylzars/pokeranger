#include "main/code_020b5a58.h"
#include "main/code_020b20b0.h"
#include "main/code_020b51f8.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_020b62ac.h"
#include "main/code_02001184.h"
#define TEXTURE_VRAM_REF_COUNT 0x200

#pragma thumb off

Unk020b567c *data_020f5004;

void ConstructVramRef(Unk020b5504B *ref) {
    InitVramRef(ref, NULL);
}

Unk020b5504B *DestructVramRef(Unk020b5504B *ref) {
    Unk020b5214B *block = ref->mUnk_04;
    if (block != NULL) {
        RemoveHeapBlock(block);
        ::operator delete(block);
    }
    return ref;
}

Unk020b5504::Unk020b5504() {
    Unk020b5504B *q;
    Unk020b5214B *p;
    s32 i;
    mUnk_0000 = 0;
    mUnk_0004 = 0;
    mUnk_0008 = NULL;
    mUnk_000c = NULL;
    mUnk_0010 = NULL;
    mUnk_2814.mStart = 0;
    mUnk_2814.mEnd = 0;
    mUnk_2814.mHead = NULL;
    mUnk_2814.mTail = NULL;
    mUnk_2824.mUnk_00 = 0;
    mUnk_2824.mUnk_04 = 0;
    mUnk_2824.mUnk_08 = NULL;
    mUnk_2830 = 0;
    mUnk_2834.mUnk_00 = 0;
    mUnk_2834.mUnk_04 = 0;
    mUnk_2834.mUnk_08 = NULL;
    mUnk_2840 = 0;
    data_020f5004 = (Unk020b567c *) this;
    if (mUnk_2814.mHead != NULL) {
        NopBlockHeap((Unk020b51f8 *) &mUnk_2814);
    }
    mUnk_2814.mStart = 0;
    mUnk_2814.mEnd = TEXTURE_VRAM_REF_COUNT;
    p = (Unk020b5214B *) ((u8 *) this + 0x14);
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        AllocHeapBlockFromStart(&mUnk_2814, p, 1, 1);
        p++;
    }
    q = (Unk020b5504B *) ConstructArrayInBuffer((u8 *) AllocFromIndexedHeap(0x2808, 0), TEXTURE_VRAM_REF_COUNT, 0x14, 8,
                                                (void (*)(void *)) ConstructVramRef,
                                                (void (*)(void *)) DestructVramRef);
    for (i = 0; i < TEXTURE_VRAM_REF_COUNT; i++) {
        q->mUnk_0c = mUnk_0008;
        if (q->mUnk_0c != NULL) {
            q->mUnk_0c->mUnk_08 = q;
        }
        q->mUnk_08 = NULL;
        mUnk_0008 = q;
        q++;
    }
    func_020b5600(this, 0x40000, 0x10000);
}
