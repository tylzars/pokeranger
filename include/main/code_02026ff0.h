#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02026ff0B {
    Unk02026ff0B() {
        mUnk_00.mUnk_00 = 0;
    }
    /* 0x00 */ Unk02003260G mUnk_00;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 pad_0b;
};

struct Unk02026ff0 {
    /* 0x0000 */ u8 pad_0000[0x4cb8];
    /* 0x4cb8 */ Unk02026ff0B mUnk_4cb8[10];
    /* 0x4d30 */ Unk02026ff0B mUnk_4d30[10];
};

struct CaptureLine;

void func_02026ff0(CaptureLine *a, void *b);
