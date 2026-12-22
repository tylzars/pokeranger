#pragma once

#include "types.h"
#include "main/code_020aef18.h"

class ComLinear : public Unk020a9b4cB {
public:
    ComLinear(s32 a, s32 b, s32 c, s32 d) : Unk020a9b4cB(a), mUnk_08(b), mUnk_14(c), mUnk_18(d) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

s32 func_020aec90(Unk020aef18C *a);
void func_020aecb4(Unk020aef18C *a, s32 b);
void func_020aecc0(Unk020aef18C *a);
Unk020a9b4cA *func_020aece0(Unk020a9b4cA *a);
Unk020aef18G func_020aecec(Unk020aef18D a, Unk020aef18D b, Unk020aef18G c);
Unk020aef18D func_020aed14(Unk020a9b4cA *a);
Unk020aef18D func_020aed20(Unk020a9b4cA *a);
Unk020aef18C *func_020aed28(Unk020aef18C *a);
Unk020aef18C *func_020aed98(Unk020aef18C *a);
void func_020aee58(Unk020aef18D *a, const Unk020aef18D &b);
Unk020aef18D func_020aee60(const Unk020aef18D &a, s32 b);
void func_020aee68(Unk020a9b4cA *a, u32 b);
void func_020aee7c(Unk020aef18D *a);
void func_020aee80(Unk020a9b4cA *a);
