#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

struct Unk0201c9c4B {
    /* 0x00 */ Unk020b5214B *mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk0201c9c4 {
    Unk0201c9c4();
    ~Unk0201c9c4();

    /* 0x000 */ u32 mUnk_000[8];
    /* 0x020 */ signed char mUnk_020[8];
    /* 0x028 */ u8 mUnk_028[8];
    /* 0x030 */ Unk020b5214 mUnk_030[8];
    /* 0x0b0 */ Unk020b5214B mUnk_0b0[128];
    /* 0xab0 */ Unk020b5214 mUnk_ab0;
    /* 0xac0 */ Unk0201c9c4B mUnk_ac0[128];
};

Unk0201c9c4B *func_0201c9c4(Unk0201c9c4 *a, s32 b, u32 c, u32 d);
