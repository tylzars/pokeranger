#include "main/code_02044af8.h"

void *AllocSegmentChain(u32 size) {
    u32 i;
    for (i = 0; i < 3; i++) {
        SegmentChainSlot *slot = &gSegmentChainSlots[i];
        if (slot->mChain == NULL) {
            slot->mChain = slot->mStorage;
            return slot->mStorage;
        }
    }
    return NULL;
}
