#include "main/code_0206bc64.h"

#pragma thumb off

void func_0206bc64(Unk020655e0 *p, s32 q) {
    Unk020655e0B *n = p->mUnk_0c;
    while (n != 0) {
        if (n->mUnk_339_0 != 0) {
            s32 v = func_02007818(&n->mUnk_34c) ? n->mUnk_34c : 0;
            if (v == q) {
                n->mUnk_339_3 = 2;
            }
        }
        n = n->mUnk_360;
    }
}
