#pragma once

#include "types.h"
#include "main/code_020646a0.h"
#include "main/code_020b20b0.h"

struct Unk0206450c {
    /* 0x00 */ Unk0206450c *mUnk_00;
    /* 0x04 */ Unk0206450c *mUnk_04;
    /* 0x08 */ u8 pad_08[0x48];
    /* 0x50 */ u16 mUnk_50;
    /* 0x52 */ u16 mUnk_52;
};

struct Unk0206450cB {
    Unk0206450cB() {
        mUnk_00 = 0;
    }
    /* 0x00 */ Unk0206450c *mUnk_00;
};

void func_0206450c(Unk0206450cB *a, Unk0206450c *b);
