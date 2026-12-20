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

// non-matching: regs: the three loads at +0x50, +0x58, +0x5c: r5, r4, r3 vs r4, r3, r2; the load at +0x60: r2 vs r0;
// the add and stores at +0x68..+0x74 in r0, r2 vs r2, r0 order; the loop registers: r7, r8 vs r8, r7 for the counter
// and the negated value
extern "C" void func_01ffb280(UnkStruct_020346f0 *a) {
    Vec3 *p;
    s32 x, z, h;
    s32 c, d, e, f, b, g;

    if (a->mUnk_637 != 0 || a->mUnk_634 != 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        p = a->vfunc_76();
        x = p->z;
        h = p->y;
        z = a->mUnk_4b8->mUnk_24->mUnk_07;
        reg_G3_MTX_TRANS = p->x;
        reg_G3_MTX_TRANS = h + (z << 9);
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

// non-matching: size, frame: no sub sp vs sub sp #16; push {r4, r5, r6, r7, r8, lr} vs push {r4, r5, r6, lr}; no ldm
// and stm vs ldm and stm at +0x30 and +0x34; 40 bytes smaller
extern "C" void func_01ffb1d4(UnkStruct_020346f0 *a) {
    Vec3 v;
    s32 b, c;

    if ((a->mUnk_418 & 0x10) != 0 && a->mUnk_632 == 0) {
        v = *a->vfunc_76();
        b = a->mUnk_4b8->mUnk_24->mUnk_04;
        c = a->mUnk_4b8->mUnk_24->mUnk_05;
        if ((u32) func_020415d8(a) >= 2) {
            b = -b;
        }
        v.x += (b + (a->mUnk_2b2 >> 8)) << 9;
        v.z += c << 9;
        v.y = 0;
        a->mUnk_520.mUnk_04 = v;
        func_01ffef2c(&a->mUnk_520);
    }
}

// non-matching: order: str then ldr at +0xe0, +0xe4 vs ldr then str; add then ldr at +0x1b4, +0x1b8 vs ldr then add
extern "C" void func_01ffaf24(Unk020295fc *a, s32 b) {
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
                n++;
                for (m = 0; m < 8; m++) {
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

// non-matching: size: one add of the base with the index vs two adds; the select at +0x140..+0x160 predicated vs a beq
// at +0x14c; the counters r4, r2, r5 vs r4, r0, r6; the register holding the +0x30 value r6 vs r5; 16 bytes smaller
extern "C" void func_01ffabfc(Unk020295fc *a) {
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

// non-matching: size, frame: the index kept in a register vs held at sp+8; the flag at +0x24 kept in r9 vs stored at
// sp+0; the multiply by 6 as movne r0 #6 and mlane vs movne r0 #3, mulne and add lsl #1; 4 bytes smaller
extern "C" void func_01ffa804(Unk020295fc *a) {
    Unk020295fcO *q;
    Unk020295fcP *e;
    Unk020f1984B *o;
    Unk020f1984C *c;
    s32 cnt, i, f1, f2, w, v, xc, yc, g, s, r;
    u32 q1;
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
        e += cnt - 1;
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

// non-matching: regs, order: the subs at +0x30..+0x44 and the muls at +0x48, +0x4c, +0xac, +0xb8: r4, fp vs fp, r4; the
// temporaries at +0x30, +0x34, +0x3c: r4, fp, r4 vs ip, fp, ip; the cmp at +0xf0 and +0x144: r4, fp vs fp, r4; the ldr
// at +0xf8: r4 vs r5; movne and moveq at +0xdc, +0xe0 vs beq at +0xdc
extern "C" s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i, j, l, k, m, n, o, p, q;

    i = c - a;
    j = d - b;
    if (i == 0 && j == 0) {
        return 0;
    }
    m = g - c;
    k = f - b;
    n = h - d;
    l = e - a;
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
        if (o == p) {
            return 0;
        }
        return 1;
    }
    if (j == 0 && k == 0 && n == 0) {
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

// non-matching: size, frame: sub sp #108 vs #132; the str at +0x28 and +0x30 predicated vs one str after and #255; zero
// stores via r0 at +0x4c vs str r1 at +0x64..; no ldm and stm vs two ldm and stm pairs; 20 bytes larger
extern "C" void func_01ffa148(Unk02022808 *a, UnkStruct_020346f0 *b) {
    Vec3 v, w, z, q;
    Vec3 *p;
    Unk02022808B *e, *f;
    s32 c, d, g, h, i, j, k, l, m, n, o, r, s, t, x, y, u, aa, ab, ac, ad;
    s32 cx, cy, dx, dy, sx, sy;
    s32 u0, u1, u2, u3;
    u8 ty;

    c = a->mUnk_4c78;
    if (func_02044070(b) == 1) {
        ty = 8;
    } else {
        ty = 7;
    }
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
        func_02062d74((Unk02063384 *) &data_020f4724->mUnk_0b4, &x, &y);
        x = u0 + ((x + 8) << 9);
        y = u1 + ((y + 3) << 9);
        func_020b1468(&q, x, 0, y);
        ((UnkStruct_0206facc *) &a->mUnk_01f8)->func_0206facc(&w, &q);
    }
}
