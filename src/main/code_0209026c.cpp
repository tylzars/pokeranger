#include "main/code_0209026c.h"
#include "fixed_vector_math.h"

#pragma thumb on

s32 func_0209026c(s32 p, u16 *q, u16 *r, s32 s) {
    s32 i;
    for (i = 0; p < 100; p++, i++) {
        u16 v = r[i];
        if (v != 0) {
            q[p] = v;
        } else {
            if (s == 1) {
                q[p] = v;
            }
            return p;
        }
    }
    return 100;
}

s16 func_02090298(s32 p, s32 q, s32 r) {
    if (r != 0) {
        p += FX_DivS32(q - p, r);
    }
    return p;
}
