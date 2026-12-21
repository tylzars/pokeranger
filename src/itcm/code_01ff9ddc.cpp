#include "itcm/code_01ff9ddc.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"

#pragma thumb off

// non-matching: regs: ldrsh r0 and ldrsh r5 at +0xc8 and +0xcc vs ldrsh r3 and ldrsh r0; the subs and muls from +0xd8
// to +0x118 use r3, r5, fp and r0 vs r4, r0, r5 and fp; 14 words differ (first +0xc8)
s32 func_01ff9ddc(s32 a, s32 b, s32 c, Unk02022808B *d, s32 e) {
    s32 i;
    s32 m;
    s32 x;
    s32 y;
    s32 z;
    s32 p;
    s32 q;
    s32 r;
    s32 k;
    Unk02022808B *f;
    Unk02022808B *g;
    s32 h;
    s32 j;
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
        y = d->mUnk_00_s - a;
        x = d->mUnk_02_s - b;
        if (FX_Sqrt(y * y + x * x << 12) >> 12 <= c) {
            return 1;
        }
    } else {
        m = 0x7fffffff;
        i = 0;
        while (i <= e - 1) {
            f = &d[i];
            g = &d[i + 1];
            x = a - g->mUnk_00_s;
            y = d[i].mUnk_00_s - g->mUnk_00_s;
            z = b - d[i + 1].mUnk_02_s;
            h = d[i].mUnk_02_s - g->mUnk_02_s;
            if (y * x + h * z < 0) {
                k = FX_Sqrt(x * x + z * z << 12) >> 12;
            } else {
                r = g->mUnk_02_s - f->mUnk_02_s;
                p = a - f->mUnk_00_s;
                p = (u32) p;
                q = g->mUnk_00_s - d[i].mUnk_00_s;
                y = b - f->mUnk_02_s;
                j = r * y + q * p;
                if (j < 0) {
                    k = FX_Sqrt(y * y + p * p << 12) >> 12;
                } else {
                    k = FX_Sqrt(r * r + q * q << 12);
                    k >>= 12;
                    if (k == 0) {
                        k = m;
                    } else {
                        x = r * p - y * q;
                        if (x < 0) {
                            x = -x;
                        }
                        k = FX_DivS32(x, k);
                    }
                }
            }
            if (k <= c) {
                return 1;
            }
            i++;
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
