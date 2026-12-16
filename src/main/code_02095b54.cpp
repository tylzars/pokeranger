#include "main/code_02095b54.h"
#include "main/code_02095b14.h"
#include "main/code_020b54bc.h"

#pragma thumb off

Unk02095b54B *func_02095b9c(Unk02095b54 *a, u32 b, u32 c) {
    Unk020b5214B *x = a->mUnk_0010.mUnk_08;
    Unk020b5214B *y;
    Unk02095b54B *p;
    s32 i;

    if (x == 0) {
        return 0;
    }
    func_020b54bc((Unk020b54bc *) x);
    y = func_020b5354(&a->mUnk_0000, x, b, c);
    if (y != 0) {
        p = a->mUnk_2820;
        for (i = 0; i < 512; i++) {
            if (p->mUnk_00 == 0) {
                p->mUnk_00 = y;
                return p;
            }
            p++;
        }
    } else {
        func_02095b14((Unk020b51f8 *) a);
    }
    func_020b5354(&a->mUnk_0010, x, 1, 1);
    return 0;
}

void func_02095b54(Unk02095b54 *a, Unk020b5214B **b) {
    if (b != 0) {
        if (*b != 0) {
            func_020b54bc((Unk020b54bc *) *b);
            func_020b5354(&a->mUnk_0010, *b, 1, 1);
        }
        *b = 0;
    }
}
