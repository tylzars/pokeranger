#include "main/code_0206b94c.h"

#pragma thumb off

BOOL func_0206b94c(Unk020655e0 *p, Unk020655e0C *q) {
    Unk020655e0B *n = p->mUnk_0c;
    while (n != 0) {
        if (q->mUnk_04 == n->mUnk_354 && n->mUnk_339_0 != 0) {
            return 1;
        }
        n = n->mUnk_360;
    }
    return 0;
}
