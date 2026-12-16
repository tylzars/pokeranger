#pragma once

#include "types.h"

struct Unk02007230 {
    /* 0x00 */ u32 mUnk_00 : 1;
    /* 0x04 */ vu32 mUnk_04;
    /* 0x08 */ vu32 mUnk_08;
    /* 0x0c */ vu32 mUnk_0c;
    /* 0x10 */ vu32 mUnk_10;
    /* 0x14 */ vu32 mUnk_14;
    /* 0x18 */ vu32 mUnk_18;
};

void func_02007230(Unk02007230 *a, Unk02007230 *b, u32 c);
