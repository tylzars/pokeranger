#include "main/code_02096248.h"

#pragma thumb on

void func_02096278(Unk02096248 *a) {
    u32 *p = a->mUnk_04;
    s32 n = a->mUnk_14 * (a->mUnk_15 - 1);
    s32 i;
    s32 j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            p[j] = p[j + 1];
        }
        p[7] = p[a->mUnk_14 << 3];
        p += 8;
    }
    u32 m = a->mUnk_13 * 0x11111111;
    s32 k;
    s32 l;
    for (k = 0; k < a->mUnk_14; k++) {
        for (l = 0; l < 7; l++) {
            p[l] = p[l + 1];
        }
        p[7] = m;
        p += 8;
    }
}

u8 *func_02096264(Unk02096248 *a, s32 b) {
    Unk02096248B *p = a->mUnk_20;
    if (b < 32) {
        return p->mUnk_00;
    }
    return p->mUnk_00 + ((b - 32) << 6);
}

u8 func_02096248(Unk02096248 *a, s32 b) {
    Unk02096248B *p = a->mUnk_20;
    if (b < 32) {
        return 0;
    }
    u8 c = (p->mUnk_04 + b)[-32];
    if (c == 0) {
        c = 3;
    }
    return c;
}

#pragma thumb off
