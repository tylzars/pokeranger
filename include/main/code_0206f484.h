#pragma once

#include "types.h"

typedef struct Unk0206f484 {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ struct Unk0206f484 *mUnk_04;
    /* 08 */ struct Unk0206f484 *mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15[4];
    /* 19 */ u8 mUnk_19[4];
    /* 1d */ u8 mUnk_1d[4];
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 pad_25[3];
} Unk0206f484;

typedef struct Unk0206f484B {
    /* 00 */ Unk0206f484 *mUnk_00;
} Unk0206f484B;

void func_0206f484(Unk0206f484 *p, Unk0206f484B *q);
void func_0206f4b0(Unk0206f484 *p, Unk0206f484B *q);
