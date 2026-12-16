#include "main/code_020961bc.h"

#pragma thumb off

Unk020961bc *func_020961bc(Unk020961bc *a) {
    Unk02095d48B *b = a->mUnk_04;
    if (b != 0) {
        if (b->mUnk_0c != 0) {
            b->mUnk_0c--;
        }
        if (b->mUnk_0c == 0) {
            func_02095df8(a->mUnk_00, a->mUnk_04);
        }
    }
    a->mUnk_04 = 0;
    return a;
}
