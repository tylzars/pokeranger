#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct Unk02007048 {
    /* 0x000 */ u8 pad_000[0x58];
    /* 0x058 */ u32 mUnk_58;
    /* 0x05c */ u32 mUnk_5c;
    /* 0x060 */ u32 mUnk_60;
    /* 0x064 */ u32 mUnk_64;
    /* 0x068 */ u32 mUnk_68;
    /* 0x06c */ u32 mUnk_6c;
    /* 0x070 */ u8 pad_070[0x230];
    /* 0x2a0 */ Unk020020d4 mUnk_2a0;
};

void func_02007048(Unk02007048 *a);
void func_02007088(Unk02007048 *a);
