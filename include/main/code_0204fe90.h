#pragma once

#include "types.h"

struct Unk0204fe90 {
    /* 0000 */ u8 pad_0000[0x1a04];
    /* 1a04 */ s32 mUnk_1a04;
    /* 1a08 */ s32 mUnk_1a08;
    /* 1a0c */ s32 mUnk_1a0c;
};

int func_0204fe90(Unk0204fe90 *a, Vec3 *b, int c, int d);
