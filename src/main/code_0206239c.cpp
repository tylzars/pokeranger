#include "main/code_0206239c.h"

#pragma thumb on

u8 func_0206239c(Unk02062244 *a, s32 b) {
    s32 c;
    if ((u32) b >= 15) {
        return b / 15 + 2;
    }
    c = a->mUnk_104;
    if (c > 15) {
        c = 8;
    } else {
        c = c - (c >> 1);
    }
    if (b > c) {
        return 2;
    }
    if (b > c - (c >> 1)) {
        return 1;
    }
    return 0;
}
