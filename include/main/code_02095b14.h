#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

void func_02095b14(Unk020b51f8 *a);

void func_02095b20(Unk020b51f8 *a, u32 b);

struct Unk02095b54B {
    /* 0x00 */ Unk020b5214B *mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk02095b54 {
    /* 0x0000 */ Unk020b5214 mUnk_0000;
    /* 0x0010 */ Unk020b5214 mUnk_0010;
    /* 0x0020 */ Unk020b5214B mUnk_0020[512];
    /* 0x2820 */ Unk02095b54B mUnk_2820[512];
};

void func_02095b54(Unk02095b54 *a, Unk020b5214B **b);
Unk02095b54B *func_02095b9c(Unk02095b54 *a, u32 b, u32 c);

Unk02095b54 *func_02095c48(Unk02095b54 *a, u32 b);

struct Unk02095d20 {
    /* 0x00 */ Unk020b5214B *mUnk_00;
    /* 0x04 */ Unk02095b54 *mUnk_04;
};

Unk02095d20 *func_02095d20(Unk02095d20 *a);
