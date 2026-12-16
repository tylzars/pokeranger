#include "main/code_02096478.h"

#pragma thumb on

u16 func_02096478(Unk02096248 *a, u16 *b) {
    u16 c;
    if (b == 0) {
        return 0;
    }
    c = 0;
    if (a->mUnk_00 & 2) {
        for (; *b != 0 && *b != 10; b++) {
            c = c + (a->mUnk_1a + a->mUnk_0f);
        }
    } else {
        for (; *b != 0 && *b != 10; b++) {
            c = c + (a->mUnk_0f + func_02096248(a, *b));
        }
    }
    return c - a->mUnk_0f;
}

void func_020964d4(Unk02096248 *a) {
    while (a->mUnk_1c != 0) {
        func_02096278(a);
        a->mUnk_1c--;
    }
}
