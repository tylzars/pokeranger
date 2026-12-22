#include "main/code_0201cf54.h"
#include "main/code_020b51f8.h"

#pragma thumb on

Unk020b5214B **func_0201cf80(Unk0201cf54 *allocator, u32 size, s32 useFirst) {
    Unk020b5214B *node = allocator->mFreeNodes.mHead;
    Unk020b5214B *block;
    Unk020b5214B **slot;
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
        slot = allocator->mBlocks;
        for (i = 0; i < 32; i++) {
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

void func_0201cf54(Unk0201cf54 *allocator, Unk020b5214B **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
