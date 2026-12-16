#include "main/code_0206d444.h"

#pragma thumb off

void func_0206d444(Unk020655e0B *p) {
    s32 a;
    s32 b;
    s32 c;
    if (p->mUnk_2e8 == 0x1000) {
        a = p->mUnk_2cc;
    } else {
        a = (s32) (((s64) p->mUnk_2cc * p->mUnk_2e8 + 0x800) >> 12);
    }
    if (p->mUnk_2ea == 0x1000) {
        b = p->mUnk_2d0;
    } else {
        b = (s32) (((s64) p->mUnk_2d0 * p->mUnk_2ea + 0x800) >> 12);
    }
    if (p->mUnk_2ec == 0x1000) {
        c = p->mUnk_2d4;
    } else {
        c = (s32) (((s64) p->mUnk_2d4 * p->mUnk_2ec + 0x800) >> 12);
    }
    p->mUnk_70 = a;
    p->mUnk_74 = b;
    p->mUnk_78 = c;
}
