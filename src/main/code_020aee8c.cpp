#include "main/code_020aee8c.h"

#pragma thumb off

Unk02063384 *func_020aee8c(Unk02063384 *a, u32 b) {
    u32 *c;
    a->mUnk_034 = func_020b20e8(b);
    c = (u32 *) a->mUnk_034;
    func_020b2760(a, (u32) c, b);
    *(void **) a = data_020e401c;
    a->mUnk_020 = 4;
    a->mUnk_021 = 0;
    a->mUnk_022 = 1;
    a->mUnk_023 = 0;
    *(void **) a = data_020e3fa8;
    func_020b2624(&a->mUnk_024, c, b);
    a->mUnk_02c = c;
    a->mUnk_030 = b;
    *(void **) a = data_020e7e2c;
    return a;
}
