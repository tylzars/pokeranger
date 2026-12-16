#pragma once

#include "types.h"
#include "main/code_02017a30.h"
#include "main/code_02003260.h"

struct Unk02017450A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Vec3 mUnk_0c;
    /* 18 */ u8 pad_18[0xc];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 pad_2b;
    /* 2c */ s32 mUnk_2c;
};

// Declared here until the code that defines them is added.
int func_020177fc(Unk02017a30 *a, s32 b);
void func_020172b4(Unk02017a30 *a, s32 b);
int func_020176e4(Unk02017a30 *a);
s32 func_02017450(Unk02017a30 *a, Unk02017450A *b, u16 c, s32 d);
Unk02003260A *func_02017bac(Unk02017a30 *a, s32 b, Unk02040018E *c);
void func_02017364(Unk02017a30 *a, Unk02003260A *b, s32 c);
void func_02017708(Unk02017a30 *a, Unk02003260A *b, s32 c);
void func_02017244(Unk02017a30 *a, Unk02003260A *b);
void func_02017e9c(Unk02017a30B *a);
