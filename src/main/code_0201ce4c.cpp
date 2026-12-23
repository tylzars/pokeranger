#include "main/code_0201ce4c.h"
#include "main/code_0201ce48.h"
#include "main/code_0201cf30.h"
#include "main/code_0201cf48.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201c9c4.h"

RegionAllocator *gRegionAllocator;

#pragma thumb on

RegionAllocator::RegionAllocator() {
    s32 i;
    HeapBlock *p;
    __cxa_vec_ctor((u8 *) mRanges, 8, 16, (void (*)(void *)) ConstructRange, (void (*)(void *)) NopRangeDestructor);
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = 0;
    mFreeNodes.mHead = NULL;
    mFreeNodes.mTail = 0;
    __cxa_vec_ctor((u8 *) mBlocks, 128, 8, (void (*)(void *)) ConstructRegionBlock,
                   (void (*)(void *)) NopRegionBlockDestructor);
    gRegionAllocator = this;
    if (mFreeNodes.mHead != NULL) {
        NopBlockHeap(&mFreeNodes);
    }
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = 128;
    p = mNodes;
    for (i = 0; i < 128; i++) {
        AllocHeapBlockFromStart(&mFreeNodes, p, 1, 1);
        p++;
    }
}

RegionAllocator::~RegionAllocator() {
    gRegionAllocator = NULL;
    __cxa_vec_cleanup((u8 *) mBlocks, 128, 8, (void (*)(void *)) NopRegionBlockDestructor);
    __cxa_vec_cleanup((u8 *) mRanges, 8, 16, (void (*)(void *)) NopRangeDestructor);
}

void NopRegionBlockDestructor() {}
