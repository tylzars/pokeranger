#include "main/code_020650e4.h"
#include "main/code_020651f8.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020b1478.h"

#pragma thumb off

s32 func_0206518c(Unk020651f8 *a, Unk020651f8 *b) {
    Vec3 v;
    s32 s = a->mUnk_24 + b->mUnk_24;
    if (func_01ffeb44(a, &v, b, s) == 0) {
        return 0;
    }
    v.y = 0;
    return func_020b1708(&v) < MUL_FIXED12_ROUNDED(s, s);
}

s32 func_020650e4(Unk020651f8 *a, Unk020651f8 *b, s32 c) {
    Vec3 v;
    s32 s = a->mUnk_24 + b->mUnk_24;
    if (func_01ffeb44(a, &v, b, s) == 0) {
        return 0;
    }
    if (v.y < 0) {
        if (v.y < -c) {
            v.y = v.y + c;
        } else {
            v.y = 0;
        }
    } else {
        if (v.y > c) {
            v.y = v.y - c;
        } else {
            v.y = 0;
        }
    }
    return func_020b1708(&v) < MUL_FIXED12_ROUNDED(s, s);
}
