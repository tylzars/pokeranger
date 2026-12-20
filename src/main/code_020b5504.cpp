#include "main/code_020b5504.h"
#include "main/code_020b54bc.h"
#include "main/code_020b6494.h"

#pragma thumb off

void func_020b5600(Unk020b5504 *a, u32 b, u32 c) {
    func_020b55d0(a);
    if (a->mUnk_2824.mUnk_08 != 0) {
        func_020b51f8(&a->mUnk_2824);
    }
    a->mUnk_2824.mUnk_00 = 16;
    a->mUnk_2824.mUnk_04 = b;
    if (a->mUnk_2834.mUnk_08 != 0) {
        func_020b51f8(&a->mUnk_2834);
    }
    a->mUnk_2834.mUnk_00 = 16;
    a->mUnk_2834.mUnk_04 = c;
    func_020b5504(a);
}

void func_020b55d0(Unk020b5504 *a) {
    while (a->mUnk_000c != 0 || a->mUnk_0010 != 0) {
        func_020b5530(a);
    }
}

void func_020b5530(Unk020b5504 *a) {
    Unk020b5504B *b;
    Unk020b5504B *c;
    b = a->mUnk_0010;
    if (b != 0) {
        do {
            c = b->mUnk_0c;
            if (b->mUnk_04 != 0) {
                func_020b54bc((Unk020b54bc *) b->mUnk_04);
                func_020b5354(&a->mUnk_2814, b->mUnk_04, 1, 1);
            }
            func_020b64ec((Unk020b6494 *) b, 0);
            b->mUnk_0c = a->mUnk_0008;
            if (a->mUnk_0008 != 0) {
                a->mUnk_0008->mUnk_08 = b;
            }
            b->mUnk_08 = 0;
            a->mUnk_0008 = b;
            b = c;
        } while (c != 0);
    }
    a->mUnk_0010 = a->mUnk_000c;
    a->mUnk_000c = 0;
}

void func_020b5504(Unk020b5504 *a) {
    func_020b51f8(&a->mUnk_2824);
    func_020b51f8(&a->mUnk_2834);
}
