#pragma once

#include "types.h"

struct Unk02090bd4 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ u8 pad_10[0x21];
    /* 31 */ u8 mUnk_31;
    /* 32 */ u8 pad_32;
    /* 33 */ u8 mUnk_33;
};

void func_02090bd4(Unk02090bd4 *a, s32 b);
