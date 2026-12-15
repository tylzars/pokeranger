#pragma once

#include "types.h"

struct Unk02017a30B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u8 pad_08[6];
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u8 pad_10[0x58];
};

struct Unk02017a30 {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ Unk02017a30B mUnk_24[1];
};

s32 func_02017a30(Unk02017a30 *a, u32 b);
s32 func_02017a5c(Unk02017a30 *a, u32 b);
