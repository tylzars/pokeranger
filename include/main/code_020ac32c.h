#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"

class UnkStruct_020ac32c : public Unk020a9b4cB {
public:
    UnkStruct_020ac32c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }

    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

void func_020ac358(Unk020a9b4cA *a, Unk020a9b4cB **b);
