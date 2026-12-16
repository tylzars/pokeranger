#pragma once

#include "types.h"

typedef struct Unk020b6714B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x10];
} Unk020b6714B;

typedef struct Unk020b6714 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ u32 mUnk_04;
    /* 08 */ u8 pad_08[4];
    /* 0c */ Unk020b6714B mUnk_0c[0x200];
} Unk020b6714;

void func_020b6750(Unk020b6714 *a, s32 b);
void func_020b6714(Unk020b6714 *a, s32 b, s32 c);
