#pragma once

#include "types.h"
#include "main/code_0206f9a0.h"
#include "main/code_020b4f84.h"

struct Unk02003260A;

struct Unk0206f4cc {
    /* 0x000 */ Unk0206f9a0 mUnk_00[4];
    /* 0x0e0 */ Unk020b4f84 *mUnk_e0;
    /* 0x0e4 */ void *mUnk_e4;
};

Unk0206f9a0 *func_0206f4cc(Unk0206f4cc *a, u32 b, u8 c, u8 d, Unk02003260A *e);
