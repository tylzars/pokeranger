#include "main/code_0206eca8.h"
#include "main/code_0206b564.h"

#pragma thumb off

// non-matching: regs: the two flags are zeroed in r2 then ip, not ip then r2
int func_0206eca8(Unk020655e0C *a) {
    int b;
    int c;
    Unk020655e0B *p = a->mUnk_00;
    c = b = 0;
    if (p && p->mUnk_00 != 0) {
        b = 1;
    }
    if (b) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (c) {
        if (p->mUnk_28 == 0) {
            return 1;
        }
    } else if (p) {
        if (func_0206b564(p->mUnk_58, a) == 0) {
            return 1;
        }
    }
    return 0;
}
