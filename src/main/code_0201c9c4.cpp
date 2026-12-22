#include "main/code_0201c9c4.h"
#include "main/code_020b51f8.h"
#include "main/code_020b20b0.h"

#pragma thumb on

Unk0201c9c4B *AllocInRegion(Unk0201c9c4 *allocator, s32 region, u32 size, u32 alignment) {
    Unk020b5214B *node = allocator->mFreeNodes.mHead;
    Unk020b5214B *block;
    u32 start;
    u32 position;
    Unk0201c9c4B *record;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    if (allocator->mRegionFromStart[region] != 0) {
        block = AllocHeapBlockFromStart(&allocator->mRanges[allocator->mRegionRanges[region]], node, size, alignment);
    } else {
        block = AllocHeapBlockFromEnd(&allocator->mRanges[allocator->mRegionRanges[region]], node, size, alignment);
    }
    if (block == NULL) {
        AllocHeapBlockFromStart(&allocator->mFreeNodes, node, 1, 1);
        return NULL;
    }
    start = allocator->mRegionStarts[region];
    position = block->mUnk_00;
    if (position < start) {
        if (block != NULL) {
            RemoveHeapBlock(block);
            ::operator delete(block);
        }
        return NULL;
    }
    record = NULL;
    for (i = 0; i < 128; i++) {
        if (allocator->mBlocks[i].mUnk_00 == NULL) {
            record = &allocator->mBlocks[i];
            break;
        }
    }
    record->mOffset = position - start;
    record->mUnk_00 = block;
    return record;
}
