#include "main/code_0201cf54.h"
#include "main/code_020b54bc.h"

#pragma thumb on

Unk020b5214B **func_0201cf80(Unk0201cf54 *a, u32 b, s32 c) {
    Unk020b5214B *x = a->mUnk_020.mUnk_08;
    Unk020b5214B *y;
    Unk020b5214B **p;
    s32 i;

    if (x == 0) {
        return 0;
    }
    func_020b54bc((Unk020b54bc *) x);
    if (c != 0) {
        y = func_020b5354(&a->mUnk_000, x, b, 0x20);
    } else {
        y = func_020b5354(&a->mUnk_010, x, b, 0x20);
    }
    if (y != 0) {
        p = a->mUnk_2b0;
        for (i = 0; i < 32; i++) {
            if (*p == 0) {
                *p = y;
                return p;
            }
            p++;
        }
    }
    func_020b5354(&a->mUnk_020, x, 1, 1);
    return 0;
}

void func_0201cf54(Unk0201cf54 *a, Unk020b5214B **b) {
    if (b != 0) {
        if (*b != 0) {
            func_020b54bc((Unk020b54bc *) *b);
            func_020b5354(&a->mUnk_020, *b, 1, 1);
        }
        *b = 0;
    }
}
