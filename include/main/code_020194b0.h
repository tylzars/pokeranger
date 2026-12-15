#pragma once

#include "types.h"

struct Unk020194b0 {
    /* 0x000 */ u8 pad_000[0x424];
    /* 0x424 */ u32 mUnk_424[1];
};

u32 func_020194b0(Unk020194b0 *a, u32 b);
void func_020194d4(Unk020194b0 *a, u32 b, u32 c);
u32 func_020194f4(u8 *a);
