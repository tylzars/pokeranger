#include "main/code_02007960.h"
#include "main/code_02005214.h"
#include "main/code_020021e8.h"

#pragma thumb on

void func_02007960(Unk02007960 *a) {
    u8 b;
    s32 c;
    Unk02007048 *p = a->mUnk_00;
    if (p != 0) {
        if (a->mUnk_08 != 0 && a->mUnk_0c == a->mUnk_0a) {
            return;
        }
        b = p->mUnk_2a0.mUnk_01;
        c = func_02005214(b, a->mUnk_1c, a->mUnk_20);
        if (b != c) {
            func_020021e8(&a->mUnk_00->mUnk_2a0, (u32) a->mUnk_00->mUnk_30, c);
            a->mUnk_08 = 1;
        }
    }
}
