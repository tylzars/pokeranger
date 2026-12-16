#pragma once

#include "types.h"

struct Unk020b54bc {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ Unk020b54bc *mUnk_08;
    /* 0x0c */ Unk020b54bc *mUnk_0c;
    /* 0x10 */ Unk020b54bc *mUnk_10;
};

Unk020b54bc *func_020b54bc(Unk020b54bc *a);
