#pragma once

#include "types.h"

struct Unk02098a8cB {
    /* 0x00 */ u8 pad_00[0x4c];
    /* 0x4c */ u8 mUnk_4c;
    /* 0x4d */ u8 mUnk_4d;
};

struct Unk02098a8c {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ Unk02098a8cB *mUnk_34[8];
};

Unk02098a8cB *func_02098a8c(Unk02098a8c *a, u8 b);
void func_02098ab4(Unk02098a8c *a, Unk02098a8cB *b);
