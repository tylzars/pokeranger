#pragma once

#include "types.h"

extern void (*data_ov015_0210a824)(const char *, ...);
extern char data_ov015_0210a79c[];
extern char data_ov015_0210a7bc[];
extern char data_ov015_0210a7c4[];
extern const char *data_ov015_0210a774[10];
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

struct Unk0210a1e0;

struct Unk0210a4ec {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
    /* 0x08 */ Unk0210a210 *mUnk_08;
    union {
        /* 0x0c */ Unk0210a210 *mUnk_0c;
        /* 0x0c */ Unk0210a1e0 *mUnk_0c_b;
        /* 0x0c */ u8 *mUnk_0c_c;
    };
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u8 mUnk_18;
    /* 0x19 */ u8 mUnk_19;
    /* 0x1a */ u8 mUnk_1a;
    /* 0x1b */ u8 mUnk_1b;
    /* 0x1c */ u8 mUnk_1c;
};

struct Unk0210922c {
    /* 0x00 */ Unk0210a210B mUnk_00;
    /* 0x04 */ u16 *mUnk_04;
    /* 0x08 */ u16 *mUnk_08;
};

struct Unk0210a83c {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u8 pad_0e[2];
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u32 mUnk_28;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u32 mUnk_30;
    /* 0x34 */ u32 mUnk_34;
    /* 0x38 */ u32 mUnk_38;
    /* 0x3c */ u32 mUnk_3c;
    union {
        /* 0x40 */ Unk0210a210B mUnk_40[2];
        /* 0x40 */ u32 mUnk_40w[2];
    };
    /* 0x48 */ u16 mUnk_48[12];
    /* 0x60 */ u16 mUnk_60[12];
    /* 0x78 */ u32 mUnk_78[2];
};
