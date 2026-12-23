#include "main/code_0201cf54.h"
#include "main/code_020b51f8.h"

#pragma thumb on

HeapBlock **AllocInRange(RangeAllocator *allocator, u32 size, s32 useFirst) {
    HeapBlock *node = allocator->mFreeNodes.mHead;
    HeapBlock *block;
    HeapBlock **slot;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    if (useFirst != 0) {
        block = AllocHeapBlockFromStart(&allocator->mFirstRange, node, size, 0x20);
    } else {
        block = AllocHeapBlockFromStart(&allocator->mSecondRange, node, size, 0x20);
    }
    if (block != NULL) {
        slot = &allocator->mBlocks[0].mUnk_00;
        for (i = 0; i < RANGE_BLOCK_COUNT; i++) {
            if (*slot == NULL) {
                *slot = block;
                return slot;
            }
            slot++;
        }
    }
    AllocHeapBlockFromStart(&allocator->mFreeNodes, node, 1, 1);
    return NULL;
}

void FreeRangeBlock(RangeAllocator *allocator, HeapBlock **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
