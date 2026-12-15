#pragma once

#include "types.h"

struct Unk0204fc00B {
    /* 00 */ Unk0204fc00B *mUnk_00;
    /* 04 */ Unk0204fc00B *mUnk_04;
};

struct Unk0204fc00A {
    /* 0000 */ u8 pad_0000[0x1ae4];
    /* 1ae4 */ Unk0204fc00B *mUnk_1ae4;
};

Unk0204fc00B *func_0204fc00(Unk0204fc00A *a, int b);
