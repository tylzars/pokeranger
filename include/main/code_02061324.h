#pragma once

#include "types.h"
#include "main/code_020b63a0.h"

struct Unk02061324 {
    /* 00 */ u8 pad_00[0x11];
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[4];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

class UnkStruct_020519cc;

struct Unk02061324B {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

void func_02061324(Unk02061324 *a, s32 b);
void func_02061344(Unk02061324 *a, s32 b);
