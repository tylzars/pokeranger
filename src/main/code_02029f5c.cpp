#include "main/code_02029f5c.h"
#include "main/code_0202a460.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"

#pragma thumb off

void func_02029f5c(Unk020295fc *a, s32 b) {
    Unk020295fc **c;
    if (b != 0) {
        if ((a->mUnk_28 & 1) == 0 && (a->mUnk_28 & 0x2000) == 0) {
            func_0202a938(a);
            if ((a->mUnk_28 & 0x800) != 0) {
                c = func_0202aa98(a);
                func_0202a9d0(a, c, func_0202aa58(a));
            } else {
                c = func_0202aa98(a);
                func_0202aa08(a, c, func_0202aa58(a));
            }
        }
        a->mUnk_28 = a->mUnk_28 | 1;
    } else {
        if ((a->mUnk_28 & 1) != 0 && (a->mUnk_28 & 0x2000) == 0) {
            func_0202a938(a);
            if ((a->mUnk_28 & 0x800) != 0) {
                c = func_0202aa78(a);
                func_0202a9d0(a, c, func_0202aa40(a));
            } else {
                c = func_0202aa78(a);
                func_0202aa08(a, c, func_0202aa40(a));
            }
        }
        a->mUnk_28 = a->mUnk_28 & ~1;
    }
}
