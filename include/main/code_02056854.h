#pragma once

#include "types.h"

struct Unk02056854A {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
};

struct Unk02096248F;

struct Unk02056854B {
    /* 00 */ char *mName;
    /* 04 */ u8 pad_04[0xa];
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 pad_0f;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ Unk02096248F *mUnk_14;
};

s32 func_02056854(Unk02056854A *object);
s32 func_0205687c(void *object, s32 index);
s32 func_0205689c(void *object, const char *name);
