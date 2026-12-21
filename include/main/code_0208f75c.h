#pragma once

#include "types.h"
#include "main/code_0208f6ec.h"

struct Unk0208f75c {
    /* 000 */ u8 pad_000[0xc24];
    /* c24 */ Unk0208f6ecB mUnk_0c24;
    /* ca8 */ u8 pad_ca8[4];
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ u8 pad_cb8[9];
    /* cc1 */ u8 mUnk_0cc1;
};

void func_0208f75c(Unk0208f75c *a, s32 b, s32 c, s32 d);
