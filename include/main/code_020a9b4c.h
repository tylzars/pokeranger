#pragma once

#include "types.h"
#include "main/code_020b20e8.h"
#include "main/code_020af21c.h"

class Com {
public:
    Com(s32 a) : mUnk_04(a) {}
    virtual s32 func_v0(u32 a, Vec3 *b) = 0;

    /* 04 */ s32 mUnk_04;
};

struct Unk020a9b4cA : Unk020af21c<Com *> {};

void AddDoctor48Demo(void *pen, Unk020a9b4cA *list);
