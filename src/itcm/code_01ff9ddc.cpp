#include "itcm/code_01ff9ddc.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"

#pragma thumb off

s32 func_01ff9ddc(s32 a, s32 b, s32 c, Unk02022808B *d, s32 e) {
    if (a < -c) {
        return 0;
    }
    if (b < -c) {
        return 0;
    }
    if (a > c + 0x100) {
        return 0;
    }
    if (b > c + 0xc0) {
        return 0;
    }
    if (e == 0) {
        s32 y = d->mUnk_00_s - a;
        s32 x = d->mUnk_02_s - b;
        if (FX_Sqrt(y * y + x * x << 12) >> 12 <= c) {
            return 1;
        }
    } else {
        s32 m = 0x7fffffff;
        for (s32 i = 0; i <= e - 1; i++) {
            s32 x1 = d[i].mUnk_00_s;
            s32 y1 = d[i].mUnk_02_s;
            s32 x2 = d[i + 1].mUnk_00_s;
            s32 y2 = d[i + 1].mUnk_02_s;
            s32 k;
            s32 x = a - x2;
            s32 z = b - y2;
            s32 y = x1 - x2;
            s32 h = y1 - y2;
            if (y * x + h * z < 0) {
                k = FX_Sqrt(x * x + z * z << 12) >> 12;
            } else {
                x = a - x1;
                z = b - y1;
                y = x2 - x1;
                h = y2 - y1;
                if (y * x + h * z < 0) {
                    k = FX_Sqrt(x * x + z * z << 12) >> 12;
                } else {
                    k = FX_Sqrt(y * y + h * h << 12) >> 12;
                    if (k == 0) {
                        k = m;
                    } else {
                        s32 n = h * x - y * z;
                        k = FX_DivS32(n < 0 ? -n : n, k);
                    }
                }
            }
            if (k <= c) {
                return 1;
            }
        }
    }
    return 0;
}

static inline s32 func_01ff9f88_inline(s32 b, s32 a) {
    return FX_DivS32(a, b);
}

void func_01ff9f88(CaptureLine *a, Unk02022808B *b, s32 c, s32 d) {
    s32 y;
    s32 u;
    s32 v;
    s32 k;
    s32 o;
    s32 e;
    Unk02022808B *f;
    if (c >= 1) {
        s32 x;
        e = b[c].mUnk_00_s << 12;
        o = b[c].mUnk_02_s << 12;
        y = o - (b[c - 1].mUnk_02_s << 12);
        x = -(e - (b[c - 1].mUnk_00_s << 12));
        k = func_01ff9f88_inline(FX_Sqrt((s32) ((s64) y * y + (s64) x * x >> 12)), d << 12);
        u = y * k >> 12;
        v = x * k >> 12;
        b[c].mUnk_04.mUnk_00 = u + (b[c].mUnk_00_s << 12);
        b[c].mUnk_04.mUnk_04 = v + (b[c].mUnk_02_s << 12);
        b[c].mUnk_04.mUnk_08 = (b[c].mUnk_00_s << 12) - u;
        b[c].mUnk_04.mUnk_0c = (b[c].mUnk_02_s << 12) - v;
        if (c < 2) {
            b[c - 1].mUnk_04.mUnk_00 = u + (b[c - 1].mUnk_00_s << 12);
            b[c - 1].mUnk_04.mUnk_04 = v + (b[c - 1].mUnk_02_s << 12);
            b[c - 1].mUnk_04.mUnk_08 = (b[c - 1].mUnk_00_s << 12) - u;
            b[c - 1].mUnk_04.mUnk_0c = (b[c - 1].mUnk_02_s << 12) - v;
        } else {
            f = &b[c - 2];
            x = -(e - (f->mUnk_00_s << 12));
            y = o - (f->mUnk_02_s << 12);
            k = FX_DivS32(d << 12, FX_Sqrt((s32) ((s64) y * y + (s64) x * x >> 12)));
            u = y * k >> 12;
            v = x * k >> 12;
            b[c - 1].mUnk_04.mUnk_00 = u + (b[c - 1].mUnk_00_s << 12);
            b[c - 1].mUnk_04.mUnk_04 = v + (b[c - 1].mUnk_02_s << 12);
            b[c - 1].mUnk_04.mUnk_08 = (b[c - 1].mUnk_00_s << 12) - u;
            b[c - 1].mUnk_04.mUnk_0c = (b[c - 1].mUnk_02_s << 12) - v;
        }
    }
}
