#include "main/code_0201ce4c.h"
#include "main/code_0201ce48.h"
#include "main/code_0201cf30.h"
#include "main/code_0201cf48.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201c9c4.h"

#pragma thumb on

Unk0201c9c4::Unk0201c9c4() {
    s32 i;
    Unk020b5214B *p;
    __cxa_vec_ctor((u8 *) mRanges, 8, 16, (void (*)(void *)) ConstructRange, (void (*)(void *)) NopRangeDestructor);
    mFreeNodes.mUnk_00 = 0;
    mFreeNodes.mUnk_04 = 0;
    mFreeNodes.mUnk_08 = NULL;
    mFreeNodes.mUnk_0c = 0;
    __cxa_vec_ctor((u8 *) mBlocks, 128, 8, (void (*)(void *)) ConstructRegionBlock,
                   (void (*)(void *)) NopRegionBlockDestructor);
    data_020f18bc = this;
    if (mFreeNodes.mUnk_08 != NULL) {
        func_020b51f8((Unk020b51f8 *) &mFreeNodes);
    }
    mFreeNodes.mUnk_00 = 0;
    mFreeNodes.mUnk_04 = 128;
    p = mNodes;
    for (i = 0; i < 128; i++) {
        func_020b5354(&mFreeNodes, p, 1, 1);
        p++;
    }
}

Unk0201c9c4::~Unk0201c9c4() {
    data_020f18bc = NULL;
    __cxa_vec_cleanup((u8 *) mBlocks, 128, 8, (void (*)(void *)) NopRegionBlockDestructor);
    __cxa_vec_cleanup((u8 *) mRanges, 8, 16, (void (*)(void *)) NopRangeDestructor);
}

void NopRegionBlockDestructor() {}
