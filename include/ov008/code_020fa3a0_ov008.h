#pragma once

#include "types.h"

class UnkStruct_020fae88;

extern UnkStruct_020fae88 *data_ov008_020fd320;

void func_ov008_020fa3a0();

struct Unk020fa8b0A {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
};

struct Unk020fa8b0B {
    Unk020fa8b0B(s32 a, s32 b, u16 c, u8 d) {
        mUnk_00 = a;
        mUnk_04 = b;
        mUnk_08 = 0;
        mUnk_0c = 0;
        mUnk_10 = 0;
        mUnk_14 = 0;
        mUnk_18 = 0;
        mUnk_1c = 0;
        mUnk_20 = c;
        mUnk_22 = d;
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 mUnk_22;
};
