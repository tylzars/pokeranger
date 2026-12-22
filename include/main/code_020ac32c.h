#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "main/code_020aef18.h"

class ComArc : public Unk020a9b4cB {
public:
    ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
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

inline void func_020ac358_inline2(Unk020a9b4cA *a, Unk020a9b4cB **b, Unk020a9b4cG c) {
    if (a->mUnk_04 < a->mUnk_08) {
        a->mUnk_04++;
        a->mUnk_00[a->mUnk_04 - 1] = *b;
    } else {
        func_020af244(a, b, Unk020a9b4cG());
    }
}

inline void func_020ac358_inline(Unk020a9b4cA *a, Unk020a9b4cB **b) {
    func_020ac358_inline2(a, b, Unk020a9b4cG());
}
