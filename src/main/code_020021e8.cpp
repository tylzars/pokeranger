#include "main/code_020021e8.h"
#include "main/code_020d93b4.h"
#include "itcm/code_01ff8000.h"

#pragma thumb off

s32 func_020021e8(void *a, u32 b, s32 c) {
    Unk020020d4 *x = (Unk020020d4 *) a;
    Unk02007048B *y = (Unk02007048B *) b;
    u32 d[2];
    u32 e[2];
    s32 f;
    s16 g;
    if (x->mUnk_01 == c) {
        return 0;
    }
    f = y->mUnk_00->mUnk_04;
    if (f != 0) {
        if (f < c) {
            c = 0;
        }
    }
    x->mUnk_01 = c;
    if (x->mUnk_04 >= 0) {
        func_020d93b4(d, 8);
        func_020d93b4(e, 8);
        g = x->mUnk_02;
        func_01ff811c(x, y, d, e);
        x->mUnk_02 = g;
        return 1;
    }
    return 0;
}
