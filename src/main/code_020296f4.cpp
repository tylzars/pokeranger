#include "main/code_020296f4.h"
#include "main/code_01ff8000.h"
#include "itcm/code_01ffa148.h"

#pragma thumb off

void func_0202971c(Unk020295fc *a) {
    if ((a->mUnk_28 & 8) == 0) {
        if ((a->mUnk_28 & 0x1000) != 0) {
            func_01ff8000(&a->mUnk_34, (Unk02007048B *) a->mUnk_1c, &a->mUnk_0c, &a->mUnk_14, 1);
        } else {
            func_01ff8000(&a->mUnk_34, (Unk02007048B *) a->mUnk_1c, &a->mUnk_0c, &a->mUnk_14, 0);
        }
        if ((a->mUnk_28 & 0x40) != 0) {
            u8 t = a->mUnk_34.mUnk_00;
            if ((a->mUnk_28 & 0x80) != 0 || a->mUnk_2a != t) {
                func_01ffaf24(a, t);
                a->mUnk_2a = t;
            }
        }
        a->mUnk_28 &= ~0x80;
    }
}

void Unk020295fc::vfunc_10() {
    if ((mUnk_28 & 0x40) != 0) {
        func_01ffabfc(this);
    } else {
        func_01ffa804(this);
    }
}
