#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk02064824B {
    /* 00 */ s8 mUnk_00[0x20];
    /* 20 */ Unk02007048B *mUnk_20;
    /* 24 */ Unk02064824B *mUnk_24;
};

struct Unk02064824 {
    /* 00 */ Unk02064824B *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

Unk02064824B *func_02064824(Unk02064824 *a);
Unk02064824B *func_02064838(Unk02064824 *a, const char *b);
Unk02064824B *func_0206486c(Unk02064824 *a);
void *func_02064898(Unk02064824 *a, u32 b);
void func_020648b0(Unk02064824 *a, Unk02064824B *b);
Unk02007048B *func_020648bc(Unk02064824 *a, const char *b);
void func_02064998(Unk02064824 *a);
Unk02064824 *func_020649a8(Unk02064824 *a, Unk02064824B *b, u32 c);
