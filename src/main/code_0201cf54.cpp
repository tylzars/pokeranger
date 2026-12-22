#include "main/code_0201cf54.h"
#include "main/code_020b51f8.h"

#pragma thumb on

Unk020b5214B **func_0201cf80(Unk0201cf54 *allocator, u32 size, s32 useFirst) {
    Unk020b5214B *node = allocator->mFreeNodes.mUnk_08;
    Unk020b5214B *block;
    Unk020b5214B **slot;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    func_020b54bc(node);
    if (useFirst != 0) {
        block = func_020b5354(&allocator->mFirstRange, node, size, 0x20);
    } else {
        block = func_020b5354(&allocator->mSecondRange, node, size, 0x20);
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
    func_020b5354(&allocator->mFreeNodes, node, 1, 1);
    return NULL;
}

void func_0201cf54(Unk0201cf54 *allocator, Unk020b5214B **block) {
    if (block != NULL) {
        if (*block != NULL) {
            func_020b54bc(*block);
            func_020b5354(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
