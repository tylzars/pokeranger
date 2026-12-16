#include "main/code_0208f830.h"
#include "main/code_02029f5c.h"

#pragma thumb on

void func_0208f848(Unk0208f830 *a, s32 b) {
    Unk020295fc *p = a->mUnk_c90;
    if (p != 0) {
        if (a->mUnk_cc0 != 0) {
            func_02029f5c(p, b);
        } else {
            func_02029f5c(p, 1);
        }
    }
}

void func_0208f830(Unk0208f830 *a, s32 b) {
    if (a->mUnk_c94 != 0) {
        func_02029f5c(a->mUnk_c94, b);
    }
}
