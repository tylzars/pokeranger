#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct Unk020021e8C {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ s16 mUnk_02;
};

struct Unk020021e8B {
    /* 0x00 */ Unk020021e8C ***mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk020021e8 {
    /* 0x00 */ Unk020021e8B *mUnk_00;
};

s32 func_020021e8(void *a, u32 b, s32 c);
