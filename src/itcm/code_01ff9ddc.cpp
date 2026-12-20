#include "itcm/code_01ff9ddc.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"

#pragma thumb off

// non-matching: regs, sched: the mov at +0x1c: fp vs r7; the ldrsh at +0x68: fp vs r7; the mov at +0xa0: r7 vs r6; the
// mul at +0xb0: r7 vs r6; the ldrsh at +0xc8: r5 vs r3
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
        x = d->mUnk_02_s - b;
        y = d->mUnk_00_s - a;
        if ((FX_Sqrt((y * y + x * x) << 12) >> 12) <= c) {
            return 1;
        }
    } else {
        m = 0x7fffffff;
        for (i = 0; i <= e - 1; i++) {
            f = &d[i];
            g = &d[i + 1];
            x = a - g->mUnk_00_s;
            y = f->mUnk_00_s - g->mUnk_00_s;
            z = b - g->mUnk_02_s;
            if (y * x + (f->mUnk_02_s - g->mUnk_02_s) * z < 0) {
                k = FX_Sqrt((x * x + z * z) << 12) >> 12;
            } else {
                r = g->mUnk_02_s - f->mUnk_02_s;
                p = a - f->mUnk_00_s;
                q = g->mUnk_00_s - f->mUnk_00_s;
                y = b - f->mUnk_02_s;
                if (q * p + r * y < 0) {
                    k = FX_Sqrt((y * y + p * p) << 12) >> 12;
                } else {
                    k = FX_Sqrt((r * r + q * q) << 12) >> 12;
                    if (k == 0) {
                        k = m;
                    } else {
                        x = r * p - q * y;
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
        }
    }
    return 0;
}

// non-matching: size: the cmp at +0x10: cmp vs str r3 to the stack; the mov at +0x18: before vs after; the ldrsh at
// +0x2c: r4 vs r3; 8 bytes smaller
void func_01ff9f88(Unk02022808 *a, Unk02022808B *b, s32 c, s32 d) {
    s32 x;
    s32 y;
    s32 u;
    s32 v;
    s32 k;
    s32 o;
    s32 e;

    if (c >= 1) {
        e = b[c].mUnk_00_s << 12;
        o = b[c].mUnk_02_s << 12;
        x = -(e - (b[c - 1].mUnk_00_s << 12));
        y = o - (b[c - 1].mUnk_02_s << 12);
        k = FX_DivS32(d << 12, FX_Sqrt((s32) (((s64) x * x + (s64) y * y) >> 12)));
        u = (y * k) >> 12;
        v = (x * k) >> 12;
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
            x = -(e - (b[c - 2].mUnk_00_s << 12));
            y = o - (b[c - 2].mUnk_02_s << 12);
            k = FX_DivS32(d << 12, FX_Sqrt((s32) (((s64) x * x + (s64) y * y) >> 12)));
            u = (y * k) >> 12;
            v = (x * k) >> 12;
            b[c - 1].mUnk_04.mUnk_00 = u + (b[c - 1].mUnk_00_s << 12);
            b[c - 1].mUnk_04.mUnk_04 = v + (b[c - 1].mUnk_02_s << 12);
            b[c - 1].mUnk_04.mUnk_08 = (b[c - 1].mUnk_00_s << 12) - u;
            b[c - 1].mUnk_04.mUnk_0c = (b[c - 1].mUnk_02_s << 12) - v;
        }
    }
}
