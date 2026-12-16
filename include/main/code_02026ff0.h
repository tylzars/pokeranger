#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02026ff0B {
    /* 0x00 */ Unk02003260G mUnk_00;
    /* 0x08 */ u32 mUnk_08;
};

struct Unk02026ff0 {
    /* 0x0000 */ u8 pad_0000[0x4cb8];
    /* 0x4cb8 */ Unk02026ff0B mUnk_4cb8[10];
    /* 0x4d30 */ Unk02026ff0B mUnk_4d30[10];
};

void func_02026ff0(Unk02026ff0 *a, void *b);
