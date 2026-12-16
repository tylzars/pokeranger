#pragma once

#include "types.h"
#include "main/code_020655e0.h"

struct Unk0206b4acC {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[0x4a];
    /* 0x4c */ s32 mUnk_4c;
    /* 0x50 */ u8 pad_50[0x10];
};

struct Unk0206b4ac {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0206b4acC *mUnk_04;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0c */ Unk020655e0B *mUnk_0c;
    /* 0x10 */ u8 pad_10[0xa];
    /* 0x1a */ u16 mUnk_1a;
};

struct Unk0206b4acD {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ Unk0206b4ac *mUnk_58;
};

struct Unk0206b4acB {
    /* 0x00 */ Unk0206b4acD *mUnk_00;
    /* 0x04 */ s32 mUnk_04;
};

void func_0206b4ac(Unk0206b4ac *a, Unk0206b4acB *b);
