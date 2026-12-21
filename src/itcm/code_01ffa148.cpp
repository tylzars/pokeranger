#include "itcm/code_01ffa148.h"
#include "registers.h"
#include "main/code_020415d8.h"
#include "main/code_02091280.h"
#include "main/code_0203f27c.h"
#include "main/unk_020dd000.h"
#include "main/code_020295fc.h"
#include "main/code_0202ac88.h"
#include "main/code_02029284.h"
#include "main/code_02029c5c.h"
#include "main/code_0202ac08.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "main/unk_020e6000.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"

#include "main/code_02063384.h"
#include "main/code_02062970.h"
#include "main/code_02026570.h"
#include "main/code_02048acc.h"
#include "main/code_020b132c.h"
#include "main/code_0206facc.h"
#include "main/code_02043e5c.h"
#include "main/code_02003260.h"
#include "fixed_arctangent.h"
#include "main/code_0201dba4.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_020147d4.h"

#pragma thumb off

extern "C" void func_01ffb280(UnkStruct_020346f0 *a) {
    Vec3 *p;
    s32 x, z, h;
    s32 c, d, e, f, b, g;
    s32 i;

    if (a->mUnk_637 != 0 || a->mUnk_634 != 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        p = a->vfunc_76();
        x = p->z;
        h = p->y;
        z = a->mUnk_4b8->mUnk_24->mUnk_07;
        i = h + (z << 9);
        reg_G3_MTX_TRANS = p->x;
        reg_G3_MTX_TRANS = i;
        reg_G3_MTX_TRANS = x;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x120000c0 | ((data_020dd7cc[a->mUnk_620 & 15] * 2 + 4) << 16);
        c = (a->mUnk_4b8->mUnk_24->mUnk_06 << 9) * a->mUnk_62e >> 12;
        d = 0;
        if (a->vfunc_36() != 0) {
            e = 0x421f;
        } else if (a->mUnk_634 == 0) {
            e = 0x3ff;
        } else {
            e = 0x7e10;
        }
        reg_G3_BEGIN_VTXS = 0;
        b = -c;
        for (f = 0; f < 32; f++) {
            reg_G3_COLOR = 0x7fff;
            g = ((d & 0xffff) >> 4) * 2;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_COLOR = e;
            d += 0x800;
            reg_G3_VTX_XY =
                (u16) (b * data_020df688[g] * 16 >> 16) | ((u16) (c * data_020df688[g + 1] * 16 >> 16) << 16);
            g = ((d & 0xffff) >> 4) * 2;
            reg_G3_VTX_XY =
                (u16) (b * data_020df688[g] * 16 >> 16) | ((u16) (c * data_020df688[g + 1] * 16 >> 16) << 16);
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

struct Unk01ffb1d4A {
    s32 mUnk_00[3];
};
extern "C" void func_01ffb1d4(UnkStruct_020346f0 *a) {
    Vec3 v;
    s32 b, c;

    if ((a->mUnk_418 & 0x10) != 0 && a->mUnk_632 == 0) {
        *(Unk01ffb1d4A *) &v = *(Unk01ffb1d4A *) a->vfunc_76();
        b = a->mUnk_4b8->mUnk_24->mUnk_04;
        c = a->mUnk_4b8->mUnk_24->mUnk_05;
        if ((u32) func_020415d8(a) >= 2) {
            b = -b;
        }
        b += a->mUnk_2b2 >> 8;
        v.y = 0;
        v.x += b << 9;
        v.z += c << 9;
        a->mUnk_520.mUnk_04 = v;
        func_01ffef2c(&a->mUnk_520);
    }
}

extern "C" void func_01ffaf24(Obj *a, s32 b) {
    Unk020295fcI *p;
    Unk020295fcL *q;
    Unk020295fcM *r;
    u32 *buf;
    s32 n, off, i, d;
    Unk020295fcJ *e;
    s32 x, y, j, k, idx;
    u32 *w;
    s32 t, m;

    p = (Unk020295fcI *) a->mUnk_1c;
    buf = 0;
    n = 0;
    off = 0;
    q = *p->mUnk_04 + b;
    r = *p->mUnk_08;
    d = q->mUnk_04;
    for (i = 0; i < d; i++) {
        e = &q->mUnk_00[i];
        if (e->mUnk_03 == 3) {
            x = 8;
        } else if (e->mUnk_03 != 0) {
            x = e->mUnk_03 << 1;
        } else {
            x = 1;
        }
        if (e->mUnk_02 == 3) {
            y = 8;
        } else if (e->mUnk_02 != 0) {
            y = e->mUnk_02 << 1;
        } else {
            y = 1;
        }
        for (j = 0; j < x; j++) {
            k = 0;
            t = y * (j * 8);
            for (; k < y; k++) {
                idx = k + t;
                w = func_0202ac94(8);
                if (buf == 0) {
                    buf = w;
                }
                if (w == data_020f1988 && n != 0) {
                    n <<= 2;
                    DC_FlushRange(buf, n);
                    if ((a->mUnk_28 & 0x20) != 0) {
                        func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) buf,
                                      off + a->mUnk_20->mUnk_00->mUnk_00, n);
                    } else {
                        func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) buf,
                                      off + a->mUnk_20->mUnk_00->mUnk_00, n);
                    }
                    off += n;
                    n = 0;
                    buf = w;
                }
                for (m = 0; m < 8; m++) {
                    n++;
                    w[m] = r[e->mUnk_00].mUnk_00[idx];
                    idx += y;
                }
            }
        }
    }
    n <<= 2;
    DC_FlushRange(buf, n);
    if ((a->mUnk_28 & 0x20) != 0) {
        func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) buf, off + a->mUnk_20->mUnk_00->mUnk_00, n);
    } else {
        func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) buf, off + a->mUnk_20->mUnk_00->mUnk_00, n);
    }
}

static inline s32 func_01ffabfc_inline(u32 v) {
    s32 r;
    if (v == 3) {
        r = 8;
    } else if (v != 0) {
        r = v << 1;
    } else {
        r = 1;
    }
    return r;
}

// non-matching: size, frame: one add r8, r5, r3, lsl #3 at +0x34 shared with the count load vs two adds at +0x24 and
// +0x34; ldreq, subne and mlane predicated at +0x140..+0x15c vs a beq at +0x14c with sub, ldr, mov, mla behind it; k in
// r5 and the counter in r1 vs r6 and r0 at +0xa8; ldrsb r0, [sl, #43] at +0x2c vs +0x30; 16 bytes smaller
extern "C" void func_01ffabfc(Obj *a) {
    Unk020295fcL *q, *base;
    u32 q1;
    s32 idx;
    s32 cnt, i, j, f1, f2, x, y, t, u, v, w, s, k;
    u32 g;
    Unk020295fcJ *e;
    Unk020f1984B *o;

    q1 = a->mUnk_28;
    base = *((Unk020295fcI *) a->mUnk_1c)->mUnk_04;
    idx = a->mUnk_34.mUnk_00;
    cnt = base[idx].mUnk_04;
    f1 = (q1 & 2) != 0;
    f2 = a->mUnk_2b;
    if (f2 == -1) {
        f2 = 0;
    }
    q = base + idx;
    k = 0;
    if ((q1 & 0x400) != 0) {
        for (i = 0; i < cnt; i++) {
            e = &q->mUnk_00[i];
            x = func_01ffabfc_inline(e->mUnk_03);
            y = func_01ffabfc_inline(e->mUnk_02);
            k += x * y;
        }
    }
    for (i = 0; i < cnt; i++) {
        if (a->mUnk_24 == 0) {
            g = 0;
        } else {
            g = (u32) a->mUnk_24->mUnk_04->mUnk_00->mUnk_00 / (a->mUnk_24->mUnk_04->mUnk_05 << 1);
        }
        o = func_020295e4(a);
        if ((a->mUnk_28 & 0x400) == 0) {
            e = &q->mUnk_00[i];
        } else {
            e = &q->mUnk_00[cnt - 1 - i];
        }
        x = func_01ffabfc_inline(e->mUnk_03);
        y = func_01ffabfc_inline(e->mUnk_02);
        s = a->mUnk_30;
        if (s == 0x100 || s == 0x300) {
            s = a->mUnk_30;
        } else {
            switch (e->mUnk_06 & 3) {
                case 1:
                    s = 0x10000000;
                    break;
                case 2:
                    s = 0x20000000;
                    break;
                case 3:
                    s = 0x30000000;
                    break;
            }
        }
        if ((a->mUnk_28 & 0x400) != 0) {
            k -= x * y;
        }
        t = a->mUnk_2d + (g + ((u32) e->mUnk_04 >> 5));
        u = k + ((u32) a->mUnk_20->mUnk_00->mUnk_00 >> 5);
        w = func_02029c5c(e->mUnk_02, e->mUnk_03);
        v = e->mUnk_0a + a->mUnk_08 + (a->mUnk_34.mUnk_0c >> 8);
        j = e->mUnk_08 + a->mUnk_04 + (a->mUnk_34.mUnk_0a >> 8);
        if (s == 0x100 || s == 0x300) {
            o->mUnk_00_w = s | (w | ((f2 << 25) | (v & 0xff) | (a->mUnk_2e << 10) | (f1 << 12)) | ((j & 0x1ff) << 16));
        } else {
            o->mUnk_00_w = s | (w | ((v & 0xff) | (a->mUnk_2e << 10) | (f1 << 12)) | ((j & 0x1ff) << 16));
        }
        o->mUnk_04 = u | (a->mUnk_2c << 10) | (t << 12);
        if ((a->mUnk_28 & 0x400) == 0) {
            k += x * y;
        }
    }
}

// non-matching: frame, regs, order: the flag at +0x24 held in r9 vs str r0, [sp] after movne and moveq at +0x28; ldr
// r8, [r1] of the entry pointer at +0x64 vs ldr r9, [r1, r2, lsl #3] at +0x2c; the width in r7 vs r6 at +0xb4; 214
// words differ (first +0x18)
extern "C" void func_01ffa804(Obj *a) {
    Unk020295fcO *q;
    Unk020295fcP *e;
    Unk020f1984B *o;
    Unk020f1984C *c;
    s32 cnt, i, f1, f2, v, xc, yc, g, s, r;
    u32 q1, w;
    s16 x, y;
    float f3, fy, z1, z2;
    u8 ba, b2, bc;
    s32 x2, y2;

    q1 = a->mUnk_28;
    q = *((Unk020295fcN *) a->mUnk_1c)->mUnk_04 + a->mUnk_34.mUnk_00;
    cnt = q->mUnk_04;
    f1 = (q1 & 2) != 0;
    f2 = a->mUnk_2b;
    if (f2 == -1) {
        f2 = 0;
    }
    e = q->mUnk_00;
    if (a->mUnk_20 != 0) {
        w = a->mUnk_20->mUnk_00->mUnk_00;
    } else {
        w = 0;
    }
    if (a->mUnk_24 == 0) {
        g = 0;
    } else {
        g = (u32) a->mUnk_24->mUnk_04->mUnk_00->mUnk_00 / (a->mUnk_24->mUnk_04->mUnk_05 << 1);
    }
    if ((q1 & 0x400) != 0) {
        e = (Unk020295fcP *) ((u16 *) e + (cnt - 1) * 3);
    }
    i = 0;
    z1 = 0;
    z2 = 0;
    x = 0;
    for (i = 0; i < cnt; i++) {
        o = func_020295e4(a);
        x = 0;
        y = x;
        if (a->mUnk_2b != -1) {
            c = &func_0202ac08(a)->mUnk_08[a->mUnk_2b];
            v = c->mUnk_00[0].mUnk_06 << 4;
            r = c->mUnk_00[3].mUnk_06 << 4;
            if ((e->mUnk_00 & 0x80) != 0) {
                y2 = (e->mUnk_00 & 0xff) - 0x100;
            } else {
                y2 = e->mUnk_00 & 0xff;
            }
            ba = (e->mUnk_00 & 0xc000) >> 14;
            if ((e->mUnk_02 & 0x100) != 0) {
                x2 = (e->mUnk_02 & 0x1ff) - 0x200;
            } else {
                x2 = e->mUnk_02 & 0x1ff;
            }
            b2 = (e->mUnk_02 & 0xc000) >> 14;
            xc = x2 + (data_020e646c[ba * 4 + b2] >> 1);
            y2 = y2 + (data_020e6460[ba * 4 + b2] >> 1);
            if (xc != 0) {
                f3 = (float) (xc * (v - 0x1000)) / (float) v;
                if (f3 >= z1) {
                    x = (s32) (1.0f + f3);
                } else {
                    x = (s32) (f3 - 1.0f);
                }
            }
            if (y2 != 0) {
                fy = (float) (y2 * (r - 0x1000)) / (float) r;
                if (fy >= z2) {
                    y = (s32) (1.0f + fy);
                } else {
                    y = (s32) (fy - 1.0f);
                }
            }
        }
        o->mUnk_00_0 =
            (e->mUnk_00 & 0xff00) | ((a->mUnk_08 + ((e->mUnk_00 & 0xff) - y) + (a->mUnk_34.mUnk_0c >> 8)) & 0xff);
        o->mUnk_00_2 =
            (e->mUnk_02 & 0xfe00) | ((a->mUnk_04 + ((e->mUnk_02 & 0x1ff) - x) + (a->mUnk_34.mUnk_0a >> 8)) & 0x1ff);
        o->mUnk_04 = e->mUnk_04 & 0xf3ff;
        o->mUnk_04 += (w >> 5) | ((g + a->mUnk_2d) << 12);
        if ((a->mUnk_28 & 0x400) != 0) {
            e--;
        } else {
            e++;
        }
        if (f1 != 0) {
            o->mUnk_00_w |= 0x1000;
        } else {
            o->mUnk_00_w &= ~0x1000;
        }
        o->mUnk_04 = (o->mUnk_04 & ~0xc00) | (a->mUnk_2c << 10);
        bc = a->mUnk_2e;
        if (bc != 0) {
            o->mUnk_00_w = (o->mUnk_00_w & ~0xc00) | (bc << 10);
        }
        s = a->mUnk_30;
        if (s == 0x100 || s == 0x300) {
            s = a->mUnk_30;
            if (s == 0x100 || s == 0x300) {
                o->mUnk_00_w = ((o->mUnk_00_w & 0xc1fffcff) | s) | (f2 << 25);
            } else {
                o->mUnk_00_w = (o->mUnk_00_w & 0xc1fffcff) | s;
            }
        }
    }
}

extern "C" s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 l;
    s32 k;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;

    i = c - a;
    j = d - b;
    if (i == 0 && j == 0) {
        return 0;
    }
    k = f - b;
    l = e - a;
    m = g - c;
    n = h - d;
    o = i * k - j * l;
    p = i * n - j * m;
    p = p < 0 ? -1 : 1;
    q = o < 0 ? -1 : 1;
    if (q != p) {
        s32 r, t, u, v;

        r = e - c;
        t = f - d;
        u = g - e;
        v = h - f;
        if (u == 0 && v == 0) {
            return 0;
        }
        o = u * k - v * l;
        p = u * t - v * r;
        p = p < 0 ? -1 : 1;
        o = o < 0 ? -1 : 1;
        if (o != p) {
            return 1;
        }
    } else if (j == 0 && k == 0 && n == 0) {
        if (a < c) {
            o = a;
            p = c;
        } else {
            o = c;
            p = a;
        }
        if ((e > o && e < p) || (g > o && g < p)) {
            return 1;
        }
    } else if (i == 0 && l == 0 && m == 0) {
        if (b < d) {
            o = b;
            p = d;
        } else {
            o = d;
            p = b;
        }
        if ((f > o && f < p) || (h > o && h < p)) {
            return 1;
        }
    }
    return 0;
}

extern "C" s32 func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j) {
    s32 k, l, m, n, o, p, q, r, t;

    k = c - a;
    l = d - b;
    m = g - e;
    n = h - f;
    o = e - a;
    p = f - b;
    if (k == 0 && l == 0) {
        return 0;
    }
    if (m == 0 && n == 0) {
        return 0;
    }
    q = n << 12;
    r = m << 12;
    t = FX_Sqrt((s32) (((s64) r * r + 0x800) >> 12) + (s32) (((s64) q * q + 0x800) >> 12));
    r = func_020c1734(r, t);
    q = func_020c1734(q, t);
    t = func_020c1734((s32) (((s64) (l << 12) * (o << 12) + 0x800) >> 12) -
                          (s32) (((s64) (k << 12) * (p << 12) + 0x800) >> 12),
                      (s32) (((s64) (k << 12) * q + 0x800) >> 12) - (s32) (((s64) (l << 12) * r + 0x800) >> 12));
    *i = e + ((s32) (((s64) r * t + 0x800) >> 12) >> 12);
    *j = f + ((s32) (((s64) q * t + 0x800) >> 12) >> 12);
    return 1;
}

// non-matching: size, frame: sub sp #108 vs #132; the Vec3 at +0x4c holds two words in sp+60 and sp+64 vs a whole copy
// by ldm and stm into sp+108 with the zero Vec3 at sp+120; str r0, [sp, #56] at +0x34 vs and #255 then str r0, [sp,
// #16]; 20 bytes larger
extern "C" void func_01ffa148(CaptureLine *a, UnkStruct_020346f0 *b) {
    Vec3 v, w, z, q;
    Vec3 *p;
    Unk02022808B *e, *f;
    s32 c, d, g, h, i, j, k, l, m, n, o, r, s, t, x, y, u, aa, ab, ac, ad;
    s32 cx, cy, dx, dy, sx, sy;
    s32 u0, u1, u2, u3;
    u8 ty;

    c = a->mUnk_4c78;
    ty = func_02044070(b) == 1 ? 8 : 7;
    if (data_020f44bc->mUnk_6f2c != 0) {
        v = data_020f44bc->mUnk_6f2c->mUnk_19ec;
    } else {
        z.z = 0;
        z.y = 0;
        z.x = 0;
        v = z;
    }
    u0 = v.x;
    u1 = v.z;
    p = b->vfunc_80();
    w.x = p->x;
    w.y = p->y;
    w.z = p->z;
    d = ((p->x - u0 - 0x1000) >> 9) - 0x80;
    g = ((p->z - p->y - u1 - 0x600) >> 9) - 0x60;
    e = a->mUnk_1014[c];
    h = (d << 21) >> 16;
    i = (g << 21) >> 16;
    j = 0;
    k = 1;
    l = 0x10000;
    for (; k <= a->mUnk_4c14[c].mUnk_00; k++) {
        m = j + e[k].mUnk_14;
        if (m >= 0x10000) {
            f = &e[k - 1];
            x = ((f->mUnk_00_s - 0x80) << 21) >> 16;
            y = ((f->mUnk_02_s - 0x60) << 21) >> 16;
            dx = x - ((((e[k].mUnk_00_s - 0x80) << 21)) >> 16);
            dy = y - ((((e[k].mUnk_02_s - 0x60) << 21)) >> 16);
            n = j;
            j = m;
            o = l;
            r = x << 12;
            s = y << 12;
            t = FX_Atan2Idx(dx, dy) >> 4;
            u2 = -(data_020df688[t * 2] << 5);
            u3 = -(data_020df688[t * 2 + 1] << 5);
            for (; n <= m;) {
                n += 0x1000;
                r += u2;
                s += u3;
                if (n >= o) {
                    cx = (r << 4) >> 16;
                    cy = (s << 4) >> 16;
                    j -= 0x10000;
                    sx = cx - h;
                    sy = cy - i;
                    o += 0x10000;
                    aa = (u16) (FX_Sqrt((sx * sx + sy * sy) << 2) << 4 >> 16);
                    ab = FX_Atan2Idx(sx, sy) >> 4;
                    ac = aa >> 2;
                    if (func_02026608(a, ty, cx, cy, -(data_020df688[ab * 2] >> 5), -(data_020df688[ab * 2 + 1] >> 5),
                                      ac) == -1) {
                        break;
                    }
                }
            }
        } else {
            j = m;
        }
    }
    if (func_02044070(b) == 0) {
        func_02062d74(&data_020f4724->mUnk_0b4, &x, &y);
        x = u0 + ((x + 8) << 9);
        y = u1 + ((y + 3) << 9);
        func_020b1468(&q, x, 0, y);
        ((UnkStruct_0206facc *) &a->mUnk_01f8)->func_0206facc(&w, &q);
    }
}
