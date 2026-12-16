#include "main/code_020962e4.h"

#pragma thumb on

void func_020962e4(Unk02096248 *a, s32 b) {
    u8 *r = func_02096264(a, b);
    s32 n;
    s32 c;
    s32 i;
    s32 f;
    s32 d = (a->mUnk_0b & 7) * 4;
    s32 e = 32 - d;
    c = a->mUnk_0c & 7;
    u32 *q = (u32 *) ((u8 *) a->mUnk_04 + (((a->mUnk_0b >> 3) + (a->mUnk_0c >> 3) * a->mUnk_14) << 5) + c * 4);
    f = (a->mUnk_14 - 1) << 3;
    n = a->mUnk_1b;
    s32 g = a->mUnk_18;
    if (a->mUnk_0c + n >= g) {
        n = g - a->mUnk_0c;
    }
    for (i = 0; i < n; i++) {
        u32 x = data_020de548[r[0]];
        u32 y = data_020de548[r[0x20]];
        u32 s = a->mUnk_12 * y + a->mUnk_11 * x;
        u32 t = (y + x) * 15;
        q[8] = (q[8] & ~(t >> e)) + (s >> e);
        q[0] = (q[0] & ~(t << d)) + (s << d);
        x = data_020de548[r[1]];
        y = data_020de548[r[0x21]];
        s = a->mUnk_12 * y + a->mUnk_11 * x;
        t = (y + x) * 15;
        q[16] = (q[16] & ~(t >> e)) + (s >> e);
        q[8] = (q[8] & ~(t << d)) + (s << d);
        r += 2;
        c++;
        q++;
        if ((c & 7) == 0) {
            q += f;
        }
    }
}
