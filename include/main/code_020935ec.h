#pragma once

#include "types.h"
#include "main/code_02092d04.h"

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

// Declared here until the code that defines them is added.
Unk020935ecB *func_02095104(void *a, s32 b);
void func_020a60cc(void *a, u32 b);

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
