#include "main/code_02007010.h"

#pragma thumb off

void func_0200702c(Unk02007010 *a, Vec3 *b) {
    a->mUnk_4c = b->x;
    a->mUnk_50 = b->y;
    a->mUnk_54 = b->z;
}

void func_02007010(Unk02007010 *a) {
    a->mUnk_88 = 0x7fff;
    func_02007558(&a->mUnk_8c);
}
