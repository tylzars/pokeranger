#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct Unk0203f27cC {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 pad_08[3];
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mUnk_0f;
    /* 0x10 */ u8 mUnk_10;
    /* 0x11 */ u8 mUnk_11;
};

struct Unk02042c50A {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ u8 pad_08[0x10];
    /* 0x18 */ u8 mUnk_18;
    /* 0x19 */ u8 mUnk_19;
    /* 0x1a */ u8 pad_1a[3];
    /* 0x1d */ u8 mUnk_1d;
};

struct Unk02042c50B {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ u8 pad_08[0x16];
    /* 0x1e */ u8 mUnk_1e;
    /* 0x1f */ u8 pad_1f[3];
    /* 0x22 */ u8 mUnk_22;
};

struct Unk02042c50C {
    /* 0x00 */ u8 pad_00[0xe];
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 pad_0f[2];
    /* 0x11 */ u8 mUnk_11;
};

struct Unk0203f27cB {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 pad_09[0x23];
    /* 0x2c */ Unk02042c50A *mUnk_2c;
    /* 0x30 */ Unk02042c50B *mUnk_30;
    /* 0x34 */ Unk02042c50C *mUnk_34;
    /* 0x38 */ Unk0203f27cC *mUnk_38;
};

u32 func_0203f27c(UnkStruct_020346f0 *a, u32 b);
