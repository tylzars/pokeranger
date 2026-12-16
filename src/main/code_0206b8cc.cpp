#include "main/code_0206b8cc.h"

#pragma thumb off

void func_0206b8cc(Unk020655e0 *p, Unk020655e0C *q, Vec3 *r) {
    Unk020655e0B *n = p->mUnk_0c;
    while (n != 0) {
        if (q->mUnk_04 == n->mUnk_354) {
            func_0200702c((Unk02007010 *) n, r);
        }
        n = n->mUnk_360;
    }
}
