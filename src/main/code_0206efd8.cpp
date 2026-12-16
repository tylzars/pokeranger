#include "main/code_0206efd8.h"
#include "main/code_0206b94c.h"

#pragma thumb off

// non-matching: regs: the two flags are zeroed in r2 then ip, not ip then r2
BOOL func_0206efd8(Unk020655e0C *a) {
    int c;
    int b;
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
    if (!c) {
        if (p == 0) {
            return 0;
        }
        return func_0206b94c(p->mUnk_58, a);
    }
    return 1;
}
