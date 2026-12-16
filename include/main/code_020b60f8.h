#pragma once

#include "types.h"

struct Unk020b60f8B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

struct Unk020b60f8D {
    /* 00 */ u32 mUnk_00;
};

struct Unk020b60f8C {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk020b60f8D *mUnk_04;
};

struct Unk020b60f8 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ Unk020b60f8C *mUnk_04;
    /* 08 */ Unk020b60f8C *mUnk_08;
};

extern u32 GXi_DmaId;

void func_020b60f8(Unk020b60f8 *a, Unk020b60f8C *b, s32 c, s32 d, u32 e, Unk020b60f8B *f, s32 g);
