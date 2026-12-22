#include "main/code_02063218.h"

#pragma thumb on

void func_0206323c(Unk02063384 *a, Vec3 *b) {
    a->mUnk_14d = 1;
    a->mUnk_120 = b->x * 2;
    a->mUnk_124 = b->z * 2;
}

void func_02063218(Unk02063384 *a) {
    if (a->mUnk_14d != 0) {
        a->mUnk_14d = 0;
        a->mUnk_120 = 0;
        a->mUnk_124 = 0;
    }
}
