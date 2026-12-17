#pragma once

#include "types.h"

struct Unk02058848A;

struct Unk02058848B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ Unk02058848A *mUnk_10;
    /* 14 */ Unk02058848B *mUnk_14;
    /* 18 */ Unk02058848B *mUnk_18;
};

struct Unk02058848A {
    /* 00 */ Unk02058848B *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

int func_02058848(Unk02058848A *a, Unk02058848B *b);
