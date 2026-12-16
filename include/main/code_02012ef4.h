#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02012ef4C {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 pad_05[0x3];
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ u8 mUnk_18;
    /* 0x19 */ u8 mUnk_19;
    /* 0x1a */ u8 pad_1a[0x1];
    /* 0x1b */ u8 mUnk_1b;
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d[0x3];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s16 mUnk_24;
    /* 0x26 */ s16 mUnk_26;
    /* 0x28 */ u8 mUnk_28;
    /* 0x29 */ u8 mUnk_29;
    /* 0x2a */ u8 mUnk_2a;
    /* 0x2b */ u8 mUnk_2b;
    /* 0x2c */ u8 pad_2c[0x14];
    /* 0x40 */ s32 mUnk_40;
};

Unk02003260A *func_02012ef4(Unk02003260A *a, Unk02003260D *b, Unk02003260C *c);
