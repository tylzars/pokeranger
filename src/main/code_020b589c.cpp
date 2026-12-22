#include "main/code_020b589c.h"
#include "main/code_020b54bc.h"
#include "main/code_020b6494.h"

#pragma thumb off

Unk020b5d48B *func_020b5958(Unk020b56d0 *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5d48B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc((Unk020b54bc *) x);
    y = func_020b5354(&a->mUnk_2824, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec((Unk020b6494 *) p, (u32) y);
    p->mUnk_0c = a->mUnk_0000;
    if (a->mUnk_0000 != 0) {
        a->mUnk_0000->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0000 = p;
    return p;
}

Unk020b5d48B *func_020b589c(Unk020b56d0 *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5d48B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc((Unk020b54bc *) x);
    y = func_020b5214(&a->mUnk_2824, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec((Unk020b6494 *) p, (u32) y);
    p->mUnk_0c = a->mUnk_0000;
    if (a->mUnk_0000 != 0) {
        a->mUnk_0000->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0000 = p;
    return p;
}
