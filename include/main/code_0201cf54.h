#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct Unk0201cf54 {
    Unk0201cf54();
    ~Unk0201cf54();

    /* 0x000 */ BlockHeap mFirstRange;
    /* 0x010 */ BlockHeap mSecondRange;
    /* 0x020 */ BlockHeap mFreeNodes;
    /* 0x030 */ Unk020b5214B mNodes[32];
    /* 0x2b0 */ Unk020b5214B *mBlocks[32];
};

void func_0201cf54(Unk0201cf54 *allocator, Unk020b5214B **block);
Unk020b5214B **func_0201cf80(Unk0201cf54 *allocator, u32 size, s32 useFirst);
