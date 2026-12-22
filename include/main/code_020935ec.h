#pragma once

#include "types.h"

struct Yakumono;
struct Unk020f398cD;

struct Unk020935ecD {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[2];
};

struct Unk020935ecC {
    /* 00 */ Unk020935ecD *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[2];
};

struct Unk020935ecB {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ Unk020935ecC *mUnk_10;
};

s32 func_02094288(Yakumono *a, Vec3 *b);
void func_02094104(Yakumono *a);
void func_02093ec8(Yakumono *a);
void func_02093e28(Yakumono *a);
s32 func_02093c1c(Yakumono *a);
void func_02093a2c(Yakumono *a);
void func_02093818(Yakumono *a);
void func_020937bc(Yakumono *a);
void func_02093704(Yakumono *a, s32 b);
void func_020936cc(Yakumono *a, s32 b);
void func_02093698(Yakumono *a, s32 b);
void func_020935ec(Yakumono *a);

typedef struct Unk020f398cE {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u8 mUnk_0c;
} Unk020f398cE;

typedef struct Unk020f398cC {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03[0x1f];
    /* 22 */ u16 mUnk_22;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ Unk020f398cD *mUnk_2c;
    /* 30 */ Unk020f398cE *mUnk_30;
} Unk020f398cC;

#include "main/code_02092d04.h"

typedef struct Unk020942a0 {
    /* 000 */ u8 pad_000[0x4f8];
    /* 4f8 */ s32 mUnk_4f8;
} Unk020942a0;

BOOL func_020942a0(Yakumono *p);
