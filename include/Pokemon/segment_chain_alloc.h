#pragma once

#include "types.h"

struct SegmentChainSlot {
    /* 000 */ void *mChain;
    /* 004 */ u8 mStorage[0x3a4];
};

extern SegmentChainSlot gSegmentChainSlots[3];

void *AllocSegmentChain(u32 size);
