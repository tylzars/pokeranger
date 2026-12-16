#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02096248.h"
#include "main/code_020147d4.h"
#include "main/code_02003e88.h"
#include "main/code_02003260.h"

struct Unk0201c78c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mUnk_10;
    /* 14 */ Unk02096248B *mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk0201c46c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

struct Unk0201c46cA {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10;
};

struct Unk02040018E;

void func_0209b390(Unk02096248B *a);
void func_0209b3c8(Unk02096248B *a);
Unk02096248B *func_0209b45c(Unk02096248B *a, s32 b, s32 c);
Unk02040018E *func_02047814(Unk02003260F *a, Unk0201c46cA *b, s32 c);

Unk0201c78c *func_0201c78c(Unk0201c78c *a, Unk0201c78c *b, Unk02014c24 *c);
Unk0201c78c *func_0201c760(Unk0201c78c *a);
void func_0201c69c(Unk0201c78c *a, Unk02014c24 *b);
s32 func_0201c66c(s32 a);
void func_0201c668();
void func_0201c64c(Unk02004000 *a, s32 b, s32 c, s32 d);
Unk02040018E *func_0201c46c(Unk0201c46c *a);
s32 func_0201c43c(Unk0201c46c *a);
void func_0201c424(Unk0201c78c *a);
