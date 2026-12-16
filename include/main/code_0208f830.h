#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct Unk0208f830 {
    /* 0x000 */ u8 pad_000[0xc90];
    /* 0xc90 */ Unk020295fc *mUnk_c90;
    /* 0xc94 */ Unk020295fc *mUnk_c94;
    /* 0xc98 */ u8 pad_c98[0x28];
    /* 0xcc0 */ u8 mUnk_cc0;
};

void func_0208f830(Unk0208f830 *a, s32 b);
void func_0208f848(Unk0208f830 *a, s32 b);
