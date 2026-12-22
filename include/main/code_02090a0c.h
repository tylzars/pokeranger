#pragma once

#include "types.h"

struct Unk02090a0c {
    Unk02090a0c(s32 a);

    /* 00 */ s32 mUnk_00;
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u8 mUnk_30_0 : 4;
    /* 30 */ u8 mUnk_30_4 : 4;
    /* 31 */ u8 mUnk_31;
    /* 32 */ u8 mUnk_32;
    /* 33 */ u8 mUnk_33;
};

extern s32 data_020de4a0[];

void func_02090a0c(Unk02090a0c *a, s32 b);

struct Unk02090a0c;

void func_02090a4c(Unk02090a0c *a, s32 b);

struct Unk02090bd4 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ u8 pad_10[0x21];
    /* 31 */ u8 mUnk_31;
    /* 32 */ u8 pad_32;
    /* 33 */ u8 mUnk_33;
};

void func_02090bd4(Unk02090bd4 *a, s32 b);

s32 func_02090bfc(void *a);

Unk02090a0c *func_02090c04(Unk02090a0c *a, s32 b);
