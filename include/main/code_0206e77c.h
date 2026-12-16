#pragma once

#include "types.h"

struct Unk0206e77c {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ u8 **mUnk_04;
    /* 0x08 */ u8 pad_08[8];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ s32 mUnk_48;
    /* 0x4c */ u8 mUnk_4c[0x4];
    /* 0x50 */ s32 mUnk_50;
    /* 0x54 */ u8 mUnk_54[0x8];
    /* 0x5c */ s32 mUnk_5c;
};

void func_0206e77c(Unk0206e77c *a);
