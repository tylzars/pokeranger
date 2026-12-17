#pragma once

#include "types.h"

struct Unk020b51f8B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk020b51f8B *mUnk_0c;
};

struct Unk020b51f8 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b51f8B *mUnk_08;
};

void func_020b51f8(Unk020b51f8 *a);
