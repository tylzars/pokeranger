#pragma once

#include "types.h"

struct Unk02056854A {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
};

struct Unk02056854B {
    /* 00 */ char *mUnk_00;
    /* 04 */ u8 pad_04[0x14];
};

s32 func_02056854(Unk02056854A *a);
s32 func_0205687c(void *a, s32 b);
s32 func_0205689c(void *a, const char *b);
