#pragma once

#include "types.h"
#include "main/code_020b20e8.h"

class Com {
public:
    Com(s32 a) : mUnk_04(a) {}
    virtual s32 func_v0(u32 a, Vec3 *b) = 0;

    /* 04 */ s32 mUnk_04;
};

struct Unk020a9b4cG {
    /* 00 */ u8 mUnk_00;
};

struct Unk020a9b4cA {
    /* 00 */ Com **mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

void func_020a9b4c(void *param_1, Unk020a9b4cA *b);
