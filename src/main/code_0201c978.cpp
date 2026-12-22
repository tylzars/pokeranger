#include "main/code_0201c978.h"
#include "main/code_020b51f8.h"

#pragma thumb on

void FreeRegionBlock(Unk0201c9c4 *allocator, Unk020b5214B **block) {
    if (block != NULL) {
        if (*block != NULL) {
            RemoveHeapBlock(*block);
            AllocHeapBlockFromStart(&allocator->mFreeNodes, *block, 1, 1);
        }
        *block = NULL;
    }
}
