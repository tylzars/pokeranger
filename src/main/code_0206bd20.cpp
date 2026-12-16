#include "main/code_0206bd20.h"
#include "main/code_0206bd90.h"
#include "main/code_02003260.h"

#pragma thumb off

void func_0206bd20(Unk020698d4 *a, u16 b, s32 c) {
    Unk020655e0B *p;
    for (p = a->mUnk_0c; p != 0; p = p->mUnk_360) {
        s32 d;
        if (func_02007818(&p->mUnk_34c) != 0) {
            d = p->mUnk_34c;
        } else {
            d = 0;
        }
        if (d == c && p->mUnk_2b6 == b) {
            func_0206e29c(p);
        }
    }
    func_0206bd90(a, b, c);
}
