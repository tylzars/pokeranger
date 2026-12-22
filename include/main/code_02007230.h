#pragma once

#include "types.h"

struct Unk02007230 {
    /* 0x00 */ u32 mUnk_00 : 1;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
};

void func_02007230(Unk02007230 *a, Unk02007230 *b, u32 c);
