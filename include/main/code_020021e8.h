#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct Unk020021e8B {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 mUnk_04;
};

struct Unk020021e8 {
    /* 0x00 */ Unk020021e8B *mUnk_00;
};

s32 func_020021e8(void *a, u32 b, s32 c);
