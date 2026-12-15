#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk020075cc {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 pad_09[3];
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
};

void func_020075cc(Unk020075cc *a, u32 b, u32 c, u32 d);
Unk020075cc *func_020075f0(Unk020075cc *a, u32 b, u32 c);
Unk020075cc *func_020075fc(Unk020075cc *a);
