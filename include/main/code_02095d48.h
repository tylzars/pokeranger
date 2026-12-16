#pragma once

#include "types.h"

typedef struct Unk02095d48B {
    /* 00 */ u8 pad_00[0x18];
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
