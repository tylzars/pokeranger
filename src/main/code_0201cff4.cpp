#include "main/code_0201cff4.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201cf54.h"

RangeAllocator *gRangeAllocator;

#pragma thumb on

void ConstructBlockSlot(u32 *slot) {
    *slot = 0;
}

RangeAllocator::RangeAllocator() {
    s32 i;
    HeapBlock *p;
    mFirstRange.mStart = 0;
    mFirstRange.mEnd = 0;
    mFirstRange.mHead = NULL;
    mFirstRange.mTail = 0;
    mSecondRange.mStart = 0;
    mSecondRange.mEnd = 0;
    mSecondRange.mHead = NULL;
    mSecondRange.mTail = 0;
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = 0;
    mFreeNodes.mHead = NULL;
    mFreeNodes.mTail = 0;
    __cxa_vec_ctor((u8 *) mBlocks, 32, 4, (void (*)(void *)) ConstructBlockSlot,
                   (void (*)(void *)) NopBlockSlotDestructor);
    gRangeAllocator = this;
    if (mFreeNodes.mHead != NULL) {
        NopBlockHeap(&mFreeNodes);
    }
    mFreeNodes.mStart = 0;
    mFreeNodes.mEnd = 32;
    p = mNodes;
    for (i = 0; i < 32; i++) {
        AllocHeapBlockFromStart(&mFreeNodes, p, 1, 1);
        p++;
    }
}

RangeAllocator::~RangeAllocator() {
    gRangeAllocator = NULL;
    __cxa_vec_cleanup((u8 *) mBlocks, 32, 4, (void (*)(void *)) NopBlockSlotDestructor);
}

void NopBlockSlotDestructor() {}

void ResetRanges(RangeAllocator *allocator) {
    if (allocator->mFirstRange.mHead != NULL) {
        NopBlockHeap(&allocator->mFirstRange);
    }
    allocator->mFirstRange.mStart = 0;
    allocator->mFirstRange.mEnd = 0x200;
    if (allocator->mSecondRange.mHead != NULL) {
        NopBlockHeap(&allocator->mSecondRange);
    }
    allocator->mSecondRange.mStart = 0;
    allocator->mSecondRange.mEnd = 0x200;
}
