#pragma once

#include "types.h"

struct Unk020b60f8;
struct Unk020b60f8B;
struct Unk020b60f8D;

struct Unk020b5d48B {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk020b60f8D *mUnk_04;
    /* 0x08 */ Unk020b5d48B *mUnk_08;
    /* 0x0c */ Unk020b5d48B *mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
};

u32 func_020b5d48(Unk020b60f8 *a, s32 b, s32 c, u32 d, Unk020b60f8B *e, s32 f);
