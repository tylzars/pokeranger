#pragma once

#include "types.h"
#include "main/code_020b5214.h"

struct Unk02096064;

struct Unk02096064B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[8];
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u8 pad_10[4];
    /* 14 */ Unk02096064 *mUnk_14;
    /* 18 */ u8 pad_18[8];
};

struct Unk02096064C {
    /* 00 */ Unk02096064 *mUnk_00;
    /* 04 */ u32 mUnk_04;
};

struct Unk02096064 {
    /* 0000 */ const void *mUnk_0000;
    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ s32 mUnk_0008;
    /* 000c */ Unk020b5214 mUnk_000c;
    /* 001c */ Unk020b5214 mUnk_001c;
    /* 002c */ Unk020b5214 mUnk_002c;
    /* 003c */ Unk020b5214B mUnk_003c[128];
    /* 0a3c */ Unk02096064B mUnk_0a3c[128];
    /* 1a3c */ Unk02096064C mUnk_1a3c[128];
};

Unk02096064 *func_02096064(Unk02096064 *a);
