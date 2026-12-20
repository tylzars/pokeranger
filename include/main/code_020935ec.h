#pragma once

#include "types.h"

struct Unk02092d04;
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

s32 func_02094288(Unk02092d04 *a, Vec3 *b);
void func_02094104(Unk02092d04 *a);
void func_02093ec8(Unk02092d04 *a);
void func_02093e28(Unk02092d04 *a);
s32 func_02093c1c(Unk02092d04 *a);
void func_02093a2c(Unk02092d04 *a);
void func_02093818(Unk02092d04 *a);
void func_020937bc(Unk02092d04 *a);
void func_02093704(Unk02092d04 *a, s32 b);
void func_020936cc(Unk02092d04 *a, s32 b);
void func_02093698(Unk02092d04 *a, s32 b);
void func_020935ec(Unk02092d04 *a);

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
