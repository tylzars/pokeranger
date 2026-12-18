#pragma once

#include "types.h"

struct Unk020b63a0B {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 *mUnk_04;
};

struct Unk020b63a0 {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ Unk020b63a0B *mUnk_04;
    /* 0x08 */ Unk020b63a0B *mUnk_08;
};

struct Unk020b63a0C : Unk020b63a0 {
    Unk020b63a0C();
    ~Unk020b63a0C();
};

u32 func_020b63a0(Unk020b63a0 *a);
u32 func_020b63b8(Unk020b63a0 *a);
