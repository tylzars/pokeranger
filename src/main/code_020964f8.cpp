#include "main/code_020964f8.h"
#include "main/code_02096478.h"

#pragma thumb on

void func_020964f8(Unk02096248 *a) {
    a->mUnk_0b = a->mUnk_0d;
    if (a->mUnk_0c + a->mUnk_1b < a->mUnk_18 - a->mUnk_1b) {
        a->mUnk_0c += a->mUnk_1b + a->mUnk_10;
    } else {
        a->mUnk_1c = a->mUnk_1b + a->mUnk_10;
        func_020964d4(a);
    }
}
