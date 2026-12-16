#pragma once

#include "types.h"

struct Unk02044b58D {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[10];
};

struct Unk02044b58B {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk02044b58D *mUnk_08;
};

struct Unk02044b58E {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
    /* 0x08 */ u8 pad_08[0x20];
};

struct Unk02044b58 {
    /* 0x000 */ Unk02044b58B *mUnk_000;
    /* 0x004 */ u8 pad_004[4];
    /* 0x008 */ void *mUnk_008[10];
    /* 0x030 */ u8 mUnk_030[0x36];
    /* 0x066 */ u8 mUnk_066;
    /* 0x067 */ u8 pad_067[0x1ad];
    /* 0x214 */ Unk02044b58E mUnk_214[1];
};

void func_02044b58(Unk02044b58 *a, s32 b, s32 c, s32 d);
