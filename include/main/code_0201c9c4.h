#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct Unk0201c9c4B {
    /* 0x00 */ Unk020b5214B *mUnk_00;
    /* 0x04 */ u32 mOffset;
};

struct Unk0201c9c4 {
    Unk0201c9c4();
    ~Unk0201c9c4();

    /* 0x000 */ u32 mRegionStarts[8];
    /* 0x020 */ signed char mRegionRanges[8];
    /* 0x028 */ u8 mRegionFromStart[8];
    /* 0x030 */ Unk020b5214 mRanges[8];
    /* 0x0b0 */ Unk020b5214B mNodes[128];
    /* 0xab0 */ Unk020b5214 mFreeNodes;
    /* 0xac0 */ Unk0201c9c4B mBlocks[128];
};

Unk0201c9c4B *AllocInRegion(Unk0201c9c4 *allocator, s32 region, u32 size, u32 alignment);
