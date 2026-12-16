#include "main/code_0206b564.h"

#pragma thumb off

u16 func_0206b564(Unk020655e0 *p, Unk020655e0C *q) {
    Unk020655e0B *n = p->mUnk_0c;
    while (n != 0) {
        if (q->mUnk_04 == n->mUnk_354) {
            return n->mUnk_2b8;
        }
        n = n->mUnk_360;
    }
    return 0xffff;
}
