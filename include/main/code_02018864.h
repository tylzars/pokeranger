#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk02018864B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x6];
};

struct Unk02018864 {
    /* 000 */ u8 pad_000[0x7d4];
    /* 7d4 */ Unk02018864B mUnk_7d4[30];
};

void func_02018864(Unk02018864 *a, s32 b);
