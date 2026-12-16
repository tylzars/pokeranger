#include "main/code_0202b750.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"

#pragma thumb off

void func_0202b750(Unk0202ba08 *a) {
    u32 b;
    u32 c;
    Unk0202ba08F *p;

    if ((a->mUnk_14 & 0x200) == 0) {
        c = a->mUnk_18;
        if (c != 0) {
            b = c;
        } else {
            p = a->mUnk_04->mUnk_00;
            b = p->mUnk_06 * p->mUnk_04;
        }
        if ((a->mUnk_14 & 0x20) == 0 && a->mUnk_10 != 0 && c != b) {
            func_020b20b0(a->mUnk_10);
            a->mUnk_10 = 0;
        }
        if (a->mUnk_10 == 0) {
            a->mUnk_10 = func_020b20e8(b * 2);
        }
        a->mUnk_18 = b;
    }
}
