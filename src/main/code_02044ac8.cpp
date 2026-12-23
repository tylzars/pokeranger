#include "main/code_02044ac8.h"
#include "main/code_02044af8.h"

#pragma thumb on

void FreeSegmentChain(SegmentChain *chain) {
    u32 i;
    for (i = 0; i < 3; i++) {
        SegmentChainSlot *slot = &gSegmentChainSlots[i];
        if (slot->mChain == chain) {
            slot->mChain = NULL;
            break;
        }
    }
}
