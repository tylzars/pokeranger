#pragma once

#include "types.h"

struct Unk02007558 {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 pad_0d;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u16 mUnk_10;
};

void func_020b6468(Unk02007558 *handle);
void func_02007558(void *self);
