#pragma once

#include "types.h"
#include "main/code_020b5214.h"

struct Unk020b56d0B {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk020b56d0B *mUnk_08;
    /* 0x0c */ Unk020b56d0B *mUnk_0c;
};

struct Unk020b56d0 {
    /* 0x0000 */ Unk020b56d0B *mUnk_0000;
    /* 0x0004 */ Unk020b56d0B *mUnk_0004;
    /* 0x0008 */ Unk020b56d0B *mUnk_0008;
    /* 0x000c */ u8 pad_000c[0x2808];
    /* 0x2814 */ Unk020b5214 mUnk_2814;
    /* 0x2824 */ Unk020b5214 mUnk_2824;
    /* 0x2834 */ Unk020b5214 mUnk_2834;
};

Unk020b56d0B *func_020b56d0(Unk020b56d0 *a, u32 b);
Unk020b56d0B *func_020b578c(Unk020b56d0 *a, u32 b);
