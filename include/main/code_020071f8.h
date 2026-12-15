#pragma once

#include "types.h"

struct Unk020071f8 {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
};

void func_020071f8(Unk020071f8 *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
