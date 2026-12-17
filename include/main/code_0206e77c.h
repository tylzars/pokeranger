#pragma once

#include "types.h"

struct Unk02024a4c;
struct Unk020655e0;
struct Unk020655e0B;

struct Unk0206e77c {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ u8 **mUnk_04;
    /* 0x08 */ u8 pad_08[8];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ u8 pad_14[0x2a];
    /* 0x3e */ u8 mUnk_3e_0 : 5;
    /* 0x3e */ u8 mUnk_3e_5 : 1;
    /* 0x3e */ u8 mUnk_3e_6 : 1;
    /* 0x3e */ u8 mUnk_3e_7 : 1;
    /* 0x3f */ u8 pad_3f[9];
    /* 0x48 */ s32 mUnk_48;
    /* 0x4c */ s32 mUnk_4c;
    /* 0x50 */ s32 mUnk_50;
    /* 0x54 */ u8 mUnk_54[0x8];
    /* 0x5c */ void (*mUnk_5c)(Unk02024a4c *, Unk020655e0 *);
};

typedef struct Unk020655e0B Unk020698d4_N;

typedef struct Unk020698d4 {
    /* 00 */ u8 mUnk_00[0x4];
    /* 04 */ Unk0206e77c *mUnk_04;
    /* 08 */ u8 mUnk_08[0x4];
    /* 0c */ Unk020698d4_N *mUnk_0c;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18[0x2];
    /* 1a */ u16 mUnk_1a;
} Unk020698d4;

void func_0206e77c(Unk0206e77c *a);
