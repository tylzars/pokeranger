#pragma once

#include "types.h"
#include "main/code_020b20e8.h"

class Com {
public:
    Com(s32 a) : mUnk_04(a) {}
    virtual s32 func_v0(u32 a, Vec3 *b) = 0;

    /* 04 */ s32 mUnk_04;
};

#include "main/code_020af21c.h"

struct Unk020a9b4cA : Unk020af21c<Com *> {};

void func_020a9b4c(void *param_1, Unk020a9b4cA *b);
