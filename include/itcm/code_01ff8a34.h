#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_02007558.h"
#include "main/code_020075cc.h"
#include "main/code_02003260.h"

struct Unk01ff8a34B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[0xa];
};

struct Unk01ff8bbc {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u32 mUnk_44;
};

struct Unk01ff8cf0 : Unk02007558 {
    /* 0x12 */ u8 pad_12[0x2];
    /* 0x14 */ u16 mUnk_14[1];
};

void func_01ff8a34(Unk02007048 *a, u32 b);
void func_01ff8b04(Unk02007048 *a);
void func_01ff8bbc(Unk01ff8bbc *a);
s32 func_01ff8cf0(Unk01ff8cf0 *a, Unk02007048B *b);
s32 func_01ff90a0(Unk020075cc *a);
Vec3 func_01ff91f0(Unk02003260A *b);
void func_01ff9620(Unk02003260A *a);
