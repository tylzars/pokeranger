#pragma once

#include "types.h"

extern s32 data_ov015_0210a824;
extern u16 data_ov015_0210a828[10];

struct Unk0210a210B {
    u32 mUnk_00_0 : 8;
    u32 mUnk_00_8 : 4;
    u32 mUnk_00_12 : 4;
    u32 mUnk_00_16 : 16;
};

struct Unk0210a210 {
    Unk0210a210B mUnk_00;
    Unk0210a210B mUnk_04;
    u8 mUnk_08;
    u8 mUnk_09;
    u16 mUnk_0a;
    u32 mUnk_0c_0 : 8;
    u32 mUnk_0c_8 : 24;
};

struct Unk0210a51cC {
    u16 mUnk_00[12];
};

struct Unk0210a574 {
    /* 0x00 */ u8 mUnk_00[4];
    /* 0x04 */ u8 mUnk_04[0x40];
    /* 0x44 */ u32 mUnk_44;
    /* 0x48 */ u8 mUnk_48[8];
    /* 0x50 */ Unk0210a210B mUnk_50[2];
    /* 0x58 */ Unk0210a51cC mUnk_58;
    /* 0x70 */ Unk0210a51cC mUnk_70;
    /* 0x88 */ u8 mUnk_88[0x38];
};

struct Unk0210a5c4 {
    /* 0x00 */ Unk0210a574 *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
};

struct Unk0210a640 {
    /* 0x00 */ u8 mUnk_00[12];
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 mUnk_0e[10];
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u8 mUnk_1a[24];
    /* 0x32 */ u16 mUnk_32;
};

struct Unk0210a514B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
};

struct Unk0210a514 {
    /* 0x00 */ Unk0210a514B mUnk_00[8];
    /* 0x60 */ u8 mUnk_60;
    /* 0x61 */ u8 mUnk_61;
    /* 0x62 */ u16 mUnk_62;
    /* 0x64 */ u8 mUnk_64;
    /* 0x65 */ u8 mUnk_65[3];
};

struct Unk0210a51cD {
    u16 mUnk_00;
    u8 mUnk_02;
    u8 mUnk_03;
};

struct Unk0210a51cB {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk0210a51cC mUnk_04;
    /* 0x1c */ Unk0210a51cC mUnk_1c;
    /* 0x34 */ Unk0210a51cD mUnk_34;
};

struct Unk0210a51c {
    /* 0x000 */ Unk0210a51cB mUnk_00[8];
    /* 0x1c0 */ u16 mUnk_1c0;
    /* 0x1c2 */ u8 mUnk_1c2;
    /* 0x1c3 */ u8 mUnk_1c3_0 : 4;
    /* 0x1c3 */ u8 mUnk_1c3_4 : 4;
};

struct Unk021099b8 {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u8 mUnk_0c[4];
    /* 0x10 */ u16 mUnk_10;
    /* 0x12 */ u16 mUnk_12;
    /* 0x14 */ Unk0210a210B mUnk_14[2];
    /* 0x1c */ u8 mUnk_1c[0x1a];
    /* 0x36 */ u16 mUnk_36;
};

struct Unk0210a19c {
    u32 mUnk_00;
};

struct Unk0210a188 {
    s16 mUnk_00;
};

struct Unk0210a188B {
    u16 mUnk_00;
    u16 mUnk_02;
};
