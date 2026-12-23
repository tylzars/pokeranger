#include "main/code_0201ce4c.h"
#include "main/code_020b51f8.h"
#include "main/code_0201c9c4.h"

RegionAllocator *gRegionAllocator;

#pragma thumb on

RegionAllocator::RegionAllocator() {
    s32 i;
    HeapBlock *node;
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
}

RegionBlock::~RegionBlock() {}
