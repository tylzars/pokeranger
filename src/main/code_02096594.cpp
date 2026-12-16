#include "main/code_02096594.h"
#include "main/code_02096478.h"
#include "main/code_020965c8.h"

#pragma thumb on

void func_02096594(Unk02096248 *a, u16 *b) {
    u16 c;

    if (b != 0) {
        c = func_02096478(a, b);
        if (c >= a->mUnk_16) {
            a->mUnk_0b = 0;
        } else {
            a->mUnk_0b = (a->mUnk_16 - c) / 2;
        }
        func_020965c8(a, b);
    }
}
