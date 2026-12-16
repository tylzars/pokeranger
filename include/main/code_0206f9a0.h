#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk0206f9a0 {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 pad_0f;
    /* 10 */ u8 mUnk_10[0x20];
    /* 30 */ Unk02003260G mUnk_30;
};

void func_0206f9a0(Unk0206f9a0 *a);
