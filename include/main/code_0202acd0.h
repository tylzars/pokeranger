#pragma once

#include "types.h"

struct Unk0202acd0B {
    /* 0x0 */ u8 pad_0[6];
    /* 0x6 */ s16 mUnk_06;
};

struct Unk0202acd0 {
    /* 0x00 */ Unk0202acd0B mUnk_00[4];
};

void func_0202acd0(Unk0202acd0 *a, s32 *b);
