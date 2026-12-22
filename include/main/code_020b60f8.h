#pragma once

#include "types.h"
#include "main/code_020b6494.h"

struct Unk020b60f8B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

struct Unk020b5504B;

struct Unk020b60f8 : Unk020b6494 {};

extern u32 GXi_DmaId;

void func_020b60f8(Unk020b60f8 *a, Unk020b5504B *b, s32 c, s32 d, u32 e, Unk020b60f8B *f, s32 g);
