#include "main/code_020b54bc.h"

#pragma thumb off

Unk020b5214B *func_020b54bc(Unk020b5214B *a) {
    Unk020b5214B *p = a->mUnk_08;
    Unk020b5214 *o = a->mUnk_10;
    if (p != 0) {
        p->mUnk_0c = a->mUnk_0c;
    }
    p = a->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = a->mUnk_08;
    }
    if (o->mUnk_08 == a) {
        o->mUnk_08 = a->mUnk_0c;
    }
    if (o->mUnk_0c == a) {
        o->mUnk_0c = a->mUnk_08;
    }
    return a;
}
