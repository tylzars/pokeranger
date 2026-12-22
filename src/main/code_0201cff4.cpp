#include "main/code_0201cff4.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201cf54.h"

#pragma thumb on

void ConstructBlockSlot(u32 *slot) {
    *slot = 0;
}

Unk0201cf54::Unk0201cf54() {
    s32 i;
    Unk020b5214B *p;
    mFirstRange.mUnk_00 = 0;
    mFirstRange.mUnk_04 = 0;
    mFirstRange.mUnk_08 = NULL;
    mFirstRange.mUnk_0c = 0;
    mSecondRange.mUnk_00 = 0;
    mSecondRange.mUnk_04 = 0;
    mSecondRange.mUnk_08 = NULL;
    mSecondRange.mUnk_0c = 0;
    mFreeNodes.mUnk_00 = 0;
    mFreeNodes.mUnk_04 = 0;
    mFreeNodes.mUnk_08 = NULL;
    mFreeNodes.mUnk_0c = 0;
    __cxa_vec_ctor((u8 *) mBlocks, 32, 4, (void (*)(void *)) ConstructBlockSlot,
                   (void (*)(void *)) NopBlockSlotDestructor);
    data_020f18c0 = this;
    if (mFreeNodes.mUnk_08 != NULL) {
        func_020b51f8((Unk020b51f8 *) &mFreeNodes);
    }
    mFreeNodes.mUnk_00 = 0;
    mFreeNodes.mUnk_04 = 32;
    p = mNodes;
    for (i = 0; i < 32; i++) {
        func_020b5354(&mFreeNodes, p, 1, 1);
        p++;
    }
}

Unk0201cf54::~Unk0201cf54() {
    data_020f18c0 = NULL;
    __cxa_vec_cleanup((u8 *) mBlocks, 32, 4, (void (*)(void *)) NopBlockSlotDestructor);
}

void NopBlockSlotDestructor() {}

void func_0201cff4(Unk0201cf54 *allocator) {
    if (allocator->mFirstRange.mUnk_08 != NULL) {
        func_020b51f8((Unk020b51f8 *) allocator);
    }
    allocator->mFirstRange.mUnk_00 = 0;
    allocator->mFirstRange.mUnk_04 = 0x200;
    if (allocator->mSecondRange.mUnk_08 != NULL) {
        func_020b51f8((Unk020b51f8 *) &allocator->mSecondRange);
    }
    allocator->mSecondRange.mUnk_00 = 0;
    allocator->mSecondRange.mUnk_04 = 0x200;
}
