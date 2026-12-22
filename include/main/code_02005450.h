#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk02005450 {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ u16 mUnk_84;
};

void func_02005450(Unk02005450 *a, Unk02007048B **b, s32 c, s32 d);
