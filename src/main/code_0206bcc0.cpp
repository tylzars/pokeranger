#include "main/code_0206bcc0.h"

#pragma thumb off

void func_0206bcc0(Unk020698d4 *a, UnkStruct_020346f0 *b) {
    Unk020655e0B *n;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        s32 d = func_02007818(&n->mUnk_34c) != 0 ? n->mUnk_34c : 0;
        if (d == (s32) b) {
            if ((u32) (n->mUnk_337_4 - 9) <= 1) {
                func_0206e29c(n);
            }
        }
    }
}
