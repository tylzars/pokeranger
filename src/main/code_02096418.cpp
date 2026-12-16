#include "main/code_02096418.h"
#include "main/code_020964f8.h"
#include "main/code_020962e4.h"

#pragma thumb on

void func_02096418(Unk02096248 *a, s32 b) {
    u8 c;

    if ((a->mUnk_00 & 2) != 0) {
        c = a->mUnk_1a;
    } else {
        c = a->mUnk_0f + func_02096248(a, b);
    }
    if (a->mUnk_0b + c > a->mUnk_16) {
        if ((a->mUnk_00 & 1) != 0) {
            return;
        }
        func_020964f8(a);
    }
    func_020962e4(a, b);
    a->mUnk_0b = a->mUnk_0b + (c + a->mUnk_0f);
}
