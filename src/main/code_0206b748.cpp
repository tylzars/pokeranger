#include "main/code_0206b748.h"
#include "main/code_0206d444.h"

#pragma thumb off

void func_0206b748(Unk020655e0 *a, Unk0206a318C *b, s32 c) {
    Unk020655e0B *p;
    for (p = a->mUnk_0c; p; p = p->mUnk_360) {
        if (b->mUnk_04 == p->mUnk_354) {
            p->mUnk_2e8 = c;
            p->mUnk_2ea = c;
            p->mUnk_2ec = c;
            func_0206d444(p);
        }
    }
}
