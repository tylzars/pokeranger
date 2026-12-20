#pragma once

#include "types.h"

struct Unk0210b130C {
    /* 00 */ s32 mUnk_00[13];
};

struct Unk0210b130B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ Unk0210b130C mUnk_04;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
};

struct Unk0210b130A {
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mUnk_0ec4;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mUnk_0ec6;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ Unk0210b130B mUnk_0ee0[24];
    /* 14e0 */ u8 mUnk_14e0;
    /* 14e1 */ u8 pad_14e1[0x2b];
    /* 150c */ u8 mUnk_150c;
    /* 150d */ u8 pad_150d[0xf];
    /* 151c */ u8 mUnk_151c;
    /* 151d */ u8 pad_151d[0x3];
    /* 1520 */ s32 mUnk_1520;
    /* 1524 */ s32 mUnk_1524;
    /* 1528 */ s32 mUnk_1528;
    /* 152c */ u8 mUnk_152c;
    /* 152d */ u8 mUnk_152d;
    /* 152e */ u8 pad_152e[0x2];
    /* 1530 */ s32 mUnk_1530;
    /* 1534 */ s32 mUnk_1534;
    /* 1538 */ s32 mUnk_1538;
    /* 153c */ s32 mUnk_153c;
    /* 1540 */ s32 mUnk_1540;
    /* 1544 */ s32 mUnk_1544[32];
    /* 15c4 */ s32 mUnk_15c4[32];
    /* 1644 */ u8 mUnk_1644;
    /* 1645 */ u8 pad_1645[0x803];
    /* 1e48 */ u8 mUnk_1e48;
};

void func_ov002_0210b130(Unk0210b130A *a, s32 b);
