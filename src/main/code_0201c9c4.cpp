#include "main/code_0201c9c4.h"
#include "main/code_020b54bc.h"
#include "main/code_020b20b0.h"

#pragma thumb on

Unk0201c9c4B *func_0201c9c4(Unk0201c9c4 *a, s32 b, u32 c, u32 d) {
    Unk020b5214B *x = a->mUnk_ab0.mUnk_08;
    Unk020b5214B *y;
    u32 w;
    u32 s;
    Unk0201c9c4B *p;
    s32 i;

    if (x == 0) {
        return 0;
    }
    func_020b54bc((Unk020b54bc *) x);
    if (a->mUnk_028[b] != 0) {
        y = func_020b5354(&a->mUnk_030[a->mUnk_020[b]], x, c, d);
    } else {
        y = func_020b5214(&a->mUnk_030[a->mUnk_020[b]], x, c, d);
    }
    if (y == 0) {
        func_020b5354(&a->mUnk_ab0, x, 1, 1);
        return 0;
    }
    w = a->mUnk_000[b];
    s = y->mUnk_00;
    if (s < w) {
        if (y != 0) {
            func_020b54bc((Unk020b54bc *) y);
            ::operator delete(y);
        }
        return 0;
    }
    p = 0;
    for (i = 0; i < 128; i++) {
        if (a->mUnk_ac0[i].mUnk_00 == 0) {
            p = &a->mUnk_ac0[i];
            break;
        }
    }
    p->mUnk_04 = s - w;
    p->mUnk_00 = y;
    return p;
}
