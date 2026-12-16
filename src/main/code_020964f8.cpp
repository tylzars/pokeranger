#include "main/code_020964f8.h"
#include "main/code_02096478.h"

#pragma thumb on

// non-matching: regs: the loads at +0x6 and +0x8 go to r2 and r1, not r1 and r3; the sum, the subtract and the store
// use r1/r2/r3 in another assignment; same size
void func_020964f8(Unk02096248 *a) {
    a->mUnk_0b = a->mUnk_0d;
    if (a->mUnk_0c + a->mUnk_1b < a->mUnk_18 - a->mUnk_1b) {
        a->mUnk_0c = a->mUnk_0c + (a->mUnk_1b + a->mUnk_10);
    } else {
        a->mUnk_1c = a->mUnk_1b + a->mUnk_10;
        func_020964d4(a);
    }
}
