#pragma once

#include "types.h"

struct Unk020b5848B {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ Unk020b5848B *mUnk_08;
    /* 0x0c */ Unk020b5848B *mUnk_0c;
};

struct Unk020b5848 {
    /* 0x00 */ Unk020b5848B *mUnk_00;
    /* 0x04 */ Unk020b5848B *mUnk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0c */ Unk020b5848B *mUnk_0c;
};

void func_020b5848(Unk020b5848 *a, Unk020b5848B *b);
