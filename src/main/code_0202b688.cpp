#include "main/code_0202b688.h"
#include "main/code_020b20b0.h"

#pragma thumb off

void func_0202b688(Unk0202ba08 *a, void *b) {
    if (a->mUnk_10 != 0 && (a->mUnk_14 & 0x200) == 0) {
        func_020b20b0(a->mUnk_10);
    }
    a->mUnk_14 |= 0x200;
    a->mUnk_10 = b;
}
