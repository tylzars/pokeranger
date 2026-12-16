#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0201c9c4.h"

struct Unk0202b89cC {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0202b89cB {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0202b89cC *mUnk_04;
};

struct Unk0202b89c {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0202b89cB *mUnk_04;
    /* 0x08 */ Unk0201c9c4B *mUnk_08;
    /* 0x0c */ u8 pad_0c[8];
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u8 pad_16[4];
    /* 0x1a */ u16 mUnk_1a;
};

void func_0202b89c(Unk0202b89c *a, u32 b);
