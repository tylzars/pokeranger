#include "main/code_0206b530.h"

#pragma thumb off

void func_0206b530(Unk020698d4 *a, Unk0206a318C *b) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354) {
            n->mUnk_339_3 = 2;
        }
        n = n->mUnk_360;
    }
}
