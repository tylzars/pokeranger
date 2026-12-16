#pragma once

#include "types.h"
#include "main/code_0201cf50.h"
#include "main/code_0201c9c4.h"

struct Unk0202ba08C {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0202ba08F {
    /* 0x00 */ u16 *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
};

struct Unk0202ba08B {
    /* 0x00 */ Unk0202ba08F *mUnk_00;
    /* 0x04 */ Unk0202ba08C *mUnk_04;
    /* 0x08 */ Unk0202ba08C *mUnk_08;
};

struct Unk0202ba08E {
    /* 0x00 */ u32 mUnk_00;
};

struct Unk0202ba08D {
    /* 0x00 */ Unk0202ba08E *mUnk_00;
};

struct Unk0202ba08 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0202ba08B *mUnk_04;
    /* 0x08 */ Unk0201c9c4B *mUnk_08;
    /* 0x0c */ Unk020b5214B **mUnk_0c;
    /* 0x10 */ void *mUnk_10;
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u16 mUnk_1a;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u8 pad_1e[0xa];
};

void func_0202ba08(Unk0202ba08 *a, u32 b, void *c, u32 d, s32 e);
