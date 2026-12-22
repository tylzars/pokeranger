#include "main/code_0206b90c.h"

#pragma thumb off

BOOL func_0206b90c(Unk020698d4 *a, Unk0206a318C *b) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354 && n->mUnk_339_3 != 0) {
            return 1;
        }
        n = n->mUnk_360;
    }
    return 0;
}
