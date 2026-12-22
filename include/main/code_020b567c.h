#pragma once

#include "types.h"
#include "main/code_020b5214.h"

struct Unk020b5504B;

struct Unk020b567c {
    /* 0x0000 */ Unk020b5504B *mUnk_0000;
    /* 0x0004 */ Unk020b5504B *mUnk_0004;
    /* 0x0008 */ Unk020b5504B *mUnk_0008;
    /* 0x000c */ Unk020b5504B *mUnk_000c;
    /* 0x0010 */ u8 pad_0010[0x2804];
    /* 0x2814 */ Unk020b5214 mUnk_2814;
    /* 0x2824 */ Unk020b5214 mUnk_2824;
    /* 0x2834 */ Unk020b5214 mUnk_2834;
};

void func_020b567c(Unk020b567c *a, Unk020b5504B *b);
