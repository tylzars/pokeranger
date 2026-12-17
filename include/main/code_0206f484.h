#pragma once

#include "types.h"

typedef struct Unk0206f484 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ struct Unk0206f484 *mUnk_04;
    /* 08 */ struct Unk0206f484 *mUnk_08;
    /* 0c */ u8 mUnk_0c[0x9];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
} Unk0206f484;

typedef struct Unk0206f484B {
    /* 00 */ Unk0206f484 *mUnk_00;
} Unk0206f484B;

void func_0206f484(Unk0206f484 *p, Unk0206f484B *q);
void func_0206f4b0(Unk0206f484 *p, Unk0206f484B *q);
