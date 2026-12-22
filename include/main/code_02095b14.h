#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

void NopBlockHeapWrapper(Unk020b51f8 *heap);

void func_02095b20(Unk020b51f8 *heap, u32 size);

struct CharsVramRef {
    /* 0x00 */ Unk020b5214B *mBlock;
    /* 0x04 */ u32 mMgr;
};

struct Unk02095b54 {
    /* 0x0000 */ BlockHeap mUnk_0000;
    /* 0x0010 */ BlockHeap mUnk_0010;
    /* 0x0020 */ Unk020b5214B mUnk_0020[512];
    /* 0x2820 */ CharsVramRef mUnk_2820[512];
};

void FreeCharsVramBlock(Unk02095b54 *mgr, Unk020b5214B **block);
CharsVramRef *func_02095b9c(Unk02095b54 *mgr, u32 size, u32 alignment);

Unk02095b54 *func_02095c48(Unk02095b54 *mgr, u32 vramSize);

struct Unk02095d20 {
    /* 0x00 */ Unk020b5214B *mUnk_00;
    /* 0x04 */ Unk02095b54 *mUnk_04;
};

Unk02095d20 *func_02095d20(Unk02095d20 *ref);
