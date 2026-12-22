#pragma once

#include "types.h"
#include "main/code_020b5214.h"

struct Unk0201cf54 {
    Unk0201cf54();
    ~Unk0201cf54();

    /* 0x000 */ Unk020b5214 mUnk_000;
    /* 0x010 */ Unk020b5214 mUnk_010;
    /* 0x020 */ Unk020b5214 mUnk_020;
    /* 0x030 */ Unk020b5214B mUnk_030[32];
    /* 0x2b0 */ Unk020b5214B *mUnk_2b0[32];
};

void func_0201cf54(Unk0201cf54 *a, Unk020b5214B **b);
Unk020b5214B **func_0201cf80(Unk0201cf54 *a, u32 b, s32 c);
