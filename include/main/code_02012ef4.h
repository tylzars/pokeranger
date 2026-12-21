#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk02003260C;
struct Unk02003260D;
struct Unk0201a654B;
struct Unk0201a654C;
struct Unk02059db8B;
struct Unk020f1898;
struct Unk020f18b4C;
struct Unk020f18b4E;

struct Unk02012ef4C {
    Unk02012ef4C();
    ~Unk02012ef4C();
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

struct Unk02012ef4E {
    Unk02012ef4E();
    /* 0x00 */ u8 mUnk_00[0x34];
};

extern Unk020f1898 *data_020f1898;

typedef struct Unk020f18b4B {
    /* 00 */ Unk020f18b4E *mUnk_00;
    /* 04 */ Unk0201a654C *mUnk_04;
    /* 08 */ Unk0201a654B *mUnk_08;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ Unk020f18b4C *mUnk_14;
    /* 18 */ u8 mUnk_18[0x4];
    /* 1c */ Unk02059db8B *mUnk_1c;
    /* 20 */ u8 *mUnk_20;
    /* 24 */ u8 mUnk_24[0x6];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
} Unk020f18b4B;
