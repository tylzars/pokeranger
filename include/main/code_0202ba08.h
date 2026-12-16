#pragma once

#include "types.h"
#include "main/code_0201cf50.h"

struct Unk0202ba08C {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0202ba08B {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0202ba08C *mUnk_04;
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
    /* 0x08 */ Unk0201cf50 *mUnk_08;
    /* 0x0c */ Unk0202ba08D *mUnk_0c;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ u16 mUnk_14;
};

void func_0202ba08(Unk0202ba08 *a, u32 b, void *c, u32 d, s32 e);
