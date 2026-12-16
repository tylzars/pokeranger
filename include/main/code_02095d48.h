#pragma once

#include "types.h"
#include "main/code_020b5214.h"

struct Unk02095d48;

typedef struct Unk02095d48B {
    /* 00 */ Unk020b5214B *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ signed char *mUnk_10;
    /* 14 */ struct Unk02095d48 *mUnk_14;
    /* 18 */ struct Unk02095d48B *mUnk_18;
    /* 1c */ struct Unk02095d48B *mUnk_1c;
} Unk02095d48B;

typedef struct Unk02095d48 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk02095d48B *mUnk_04;
    /* 08 */ Unk02095d48B *mUnk_08;
} Unk02095d48;

void func_02095d48(Unk02095d48 *p, Unk02095d48B *q);
void func_02095d7c(Unk02095d48 *p, Unk02095d48B *q);
void func_02095da0(Unk02095d48 *p, Unk02095d48B *q);
void func_02095dd4(Unk02095d48 *p, Unk02095d48B *q);
