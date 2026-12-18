#include "main/code_020da6b4.h"

#pragma thumb off
#pragma optimize_for_size off

Unk020da588 *func_020da6b4(Unk020da588 *a, s32 b, u32 c) {
    s32 d;
    s32 e;
    s32 f;
    Unk020da588 *p;

    e = b - 1;
    d = 0;
    while (d <= e) {
        f = (d + e) >> 1;
        p = &a[f];
        if (c < p->mUnk_00) {
            e = f - 1;
        } else if (c > p->mUnk_00 + (p->mUnk_04 & ~1)) {
            d = f + 1;
        } else {
            return p;
        }
    }
    return 0;
}
