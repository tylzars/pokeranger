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
    HeapBlock *node;
    __cxa_vec_ctor((u8 *) mRanges, REGION_COUNT, 16, (void (*)(void *)) ConstructRange,
                   (void (*)(void *)) NopRangeDestructor);
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = 0;
    mFreeNodes.mHead = NULL;
    mFreeNodes.mTail = 0;
    __cxa_vec_ctor((u8 *) mBlocks, REGION_BLOCK_COUNT, 8, (void (*)(void *)) ConstructRegionBlock,
                   (void (*)(void *)) NopRegionBlockDestructor);
    gRegionAllocator = this;
    if (mFreeNodes.mHead != NULL) {
        NopBlockHeap(&mFreeNodes);
    }
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = REGION_BLOCK_COUNT;
    node = mNodes;
    for (i = 0; i < REGION_BLOCK_COUNT; i++) {
        AllocHeapBlockFromStart(&mFreeNodes, node, 1, 1);
        node++;
    }
}

RegionAllocator::~RegionAllocator() {
    gRegionAllocator = NULL;
    __cxa_vec_cleanup((u8 *) mBlocks, REGION_BLOCK_COUNT, 8, (void (*)(void *)) NopRegionBlockDestructor);
    __cxa_vec_cleanup((u8 *) mRanges, REGION_COUNT, 16, (void (*)(void *)) NopRangeDestructor);
}

void NopRegionBlockDestructor() {}
