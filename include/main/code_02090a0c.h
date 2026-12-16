#pragma once

#include "types.h"

struct Unk02090a0c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x16];
    /* 32 */ u8 mUnk_32;
};

extern s32 data_020de4a0[];

void func_02090a0c(Unk02090a0c *a, s32 b);
