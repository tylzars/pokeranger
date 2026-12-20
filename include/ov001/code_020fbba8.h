#pragma once

#include "types.h"
#include "ov001/code_020fad9c.h"

struct Unk020fbba8 {
    /* 00 */ u8 mUnk_00[0x7c];
    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
    /* 108 */ Unk020fb59cC mUnk_108;
    /* 11c */ Unk020fb59cC mUnk_11c;
    /* 130 */ Unk020fb59cC mUnk_130;
    /* 144 */ Unk020fb59cC mUnk_144;
    /* 158 */ Unk020fb59cC mUnk_158;
    /* 16c */ u8 mUnk_16c[0x14];
    /* 180 */ Unk020fb59cC mUnk_180;
};

void func_ov001_020fbba8(Unk020fbba8 *a, s32 b);
