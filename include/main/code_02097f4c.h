#pragma once

#include "types.h"

struct Unk02097f4c {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
};

void func_02097f4c(Unk02097f4c *a, Unk02097f4c *b);
