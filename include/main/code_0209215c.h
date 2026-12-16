#pragma once

#include "types.h"

typedef struct Unk0209215cB {
    /* 00 */ s32 mUnk_00[4];
    /* 10 */ u8 pad_10[0xc];
} Unk0209215cB;

typedef struct Unk0209215c {
    /* 000 */ u8 pad_000[0x5d4];
    /* 5d4 */ Unk0209215cB mUnk_5d4[4];
} Unk0209215c;

void func_0209215c(Unk0209215c *p);
