#include "main/code_020b6508.h"
#include "main/code_020b0be8.h"
#include "main/code_020b6780.h"
#include "main/code_02000b88.h"

#pragma thumb off

void func_020b65b4(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    Unk020b6714B *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    p->mUnk_10 = f;
    p->mUnk_14 = g;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6550(Unk020b6714 *a) {
    while (a->mUnk_08 != a->mUnk_04 && (a->mUnk_08 != 0 || a->mUnk_04 != 512)) {
        func_020b6780(a, (Unk020b6780 *) &a->mUnk_0c[a->mUnk_08]);
        a->mUnk_08 = a->mUnk_08 + 1;
        if (a->mUnk_08 >= 512) {
            a->mUnk_08 = 0;
        }
    }
}

// non-matching: size: the conditional return after the strb is one bne to the shared add sp and ldmfd; 4 bytes smaller
void func_020b6524(Unk020b6714 *a) {
    if (a->mUnk_00 != 0) {
        a->mUnk_01 = 1;
        return;
    }
    func_020b6550(a);
}

void *func_020b6508(u32 a, s32 b) {
    return func_020b0e98(data_020f1870, b, a);
}
