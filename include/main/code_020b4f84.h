#pragma once

#include "types.h"

struct Unk020b4f84B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk020b4f84C {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u8 mUnk_14[4];
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
};

struct Unk020b4f84 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u8 mUnk_14[4];
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u32 mUnk_1c;
    /* 0x20 */ Unk020b4f84C *mUnk_20;
    /* 0x24 */ u8 *mUnk_24;
    /* 0x28 */ u8 *mUnk_28;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u32 *mUnk_30;
    /* 0x34 */ Unk020b4f84B *mUnk_34;
    /* 0x38 */ Unk020b4f84B *mUnk_38;
};

u8 *func_020b4f84(Unk020b4f84 *a, u32 b);
void func_020b4ffc(Unk020b4f84 *a);
void func_020b5124(Unk020b4f84 *a);
