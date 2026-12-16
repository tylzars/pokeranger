#pragma once

#include "types.h"

struct Unk020b567cB {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ Unk020b567cB *mUnk_08;
    /* 0x0c */ Unk020b567cB *mUnk_0c;
};

struct Unk020b567c {
    /* 0x00 */ Unk020b567cB *mUnk_00;
    /* 0x04 */ Unk020b567cB *mUnk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0c */ Unk020b567cB *mUnk_0c;
};

void func_020b567c(Unk020b567c *a, Unk020b567cB *b);
