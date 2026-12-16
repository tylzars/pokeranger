#include "main/code_020b54bc.h"

#pragma thumb off

Unk020b54bc *func_020b54bc(Unk020b54bc *a) {
    Unk020b54bc *p = a->mUnk_08;
    Unk020b54bc *o = a->mUnk_10;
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
