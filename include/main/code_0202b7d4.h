#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0201cf54.h"

struct Unk0202b7d4C {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0202b7d4B {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk0202b7d4C *mUnk_08;
};

struct Unk0202b7d4 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0202b7d4B *mUnk_04;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0c */ Unk020b5214B **mUnk_0c;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u8 pad_18[4];
    /* 0x1c */ u16 mUnk_1c;
};

void func_0202b7d4(Unk0202b7d4 *a);
