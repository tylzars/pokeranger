#include "main/code_0209a2b0.h"
#include "main/code_0209aaf8.h"
#include "main/code_0201cf54.h"

#pragma thumb on

// non-matching: regs, order: the loads of mUnk_68, mUnk_64, mUnk_80 and mUnk_84 go to r1, not r0; the first call adds
// #78 to r0 in place where r4 is copied first; the following adds copy r4 to r0
void func_0209a2b0(Unk0209a2b0 *a, s32 b) {
    if (b != 0) {
        if (a->mUnk_68 != 0) {
            func_0209aaf8(a->mUnk_4e);
        }
        if (a->mUnk_64 != 0) {
            func_0209aaf8(a->mUnk_4e);
        }
        if (a->mUnk_80 != 0) {
            func_0209aaf8(a->mUnk_4e);
        }
        if (a->mUnk_84 != 0) {
            func_0201cf54((Unk0201cf54 *) data_020f18c0, a->mUnk_84);
        }
    }
    a->mUnk_68 = 0;
    a->mUnk_64 = 0;
    a->mUnk_80 = 0;
    a->mUnk_84 = 0;
}
