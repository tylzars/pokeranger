#include "main/code_0208f75c.h"
#include "main/code_02029640.h"
#include "main/code_020d93b4.h"

#pragma thumb on

void func_0208f75c(Unk0208f75c *a, s32 b, s32 c, s32 d) {
    s32 e[4];
    if (a->mUnk_0cc1 != 0) {
        a->mUnk_0cac = b;
        func_020d93b4(e, 16);
        e[0] = a->mUnk_0cac;
        e[3] = a->mUnk_0cac;
        func_02029640(&a->mUnk_0c24);
        func_0202967c(&a->mUnk_0c24, e);
        if (a->mUnk_0c24.mUnk_70 != 0) {
            func_02029640(a->mUnk_0c24.mUnk_70);
            func_0202967c(a->mUnk_0c24.mUnk_70, e);
        }
        a->mUnk_0cb4 = d;
        a->mUnk_0cb0 = c;
    }
}
