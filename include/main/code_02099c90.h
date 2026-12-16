#pragma once

#include "types.h"

struct Unk02099c90 {
    /* 0x00 */ u8 pad_00[0x13];
    /* 0x13 */ u8 mUnk_13;
    /* 0x14 */ u8 mUnk_14;
    /* 0x15 */ u8 pad_15[0x3a];
    /* 0x4f */ u8 mUnk_4f;
    /* 0x50 */ u8 mUnk_50;
};

void func_02099c90(Unk02099c90 *a, u8 b, u8 c);
