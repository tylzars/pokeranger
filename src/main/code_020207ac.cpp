#include "main/code_020207ac.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_02044000.h"
#include "main/code_020655e0.h"
#include "main/code_0200889c.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "fixed_vector_math.h"
#include "code_020c1b28.h"

#pragma thumb off

static inline Vec3 func_020209b0_inline() {
    Vec3 u;
    if (data_020f44bc->mUnk_6f2c != 0) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    u.z = 0;
    u.y = 0;
    u.x = 0;
    return u;
}

// non-matching: frame, regs, order: the Vec3 holding the inline call result at sp+136 vs sp+112, the zero Vec3 in the
// second block at sp+112 vs sp+136; the locals read from it in r7/r6/r5 vs r6/r5/r7; mov r9 after the first compare vs
// before; 38 words differ (first +0x14)
s32 func_020209b0(Unk02022808 *a) {
    s32 f = 0;
    s32 g = 0;
    s32 n = a->mUnk_1000;
    Vec3 p;
    Vec3 q;
    Vec3 r;
    Vec3 t;
    Vec3 w;
    Vec3 v;
    Vec3 y2;
    Unk0206a318C m;
    UnkStruct_020346f0 *c;
    s32 h;
    s32 x;
    s32 z;
    if (n < 0) {
        return 0;
    }
    v = func_020209b0_inline();
    x = v.x;
    z = v.z;
    func_020b1468(&p, (s16) a->mUnk_0400[n].mUnk_00, 0, (s16) a->mUnk_0400[n].mUnk_02);
    func_020b1468(&q, (s16) a->mUnk_0400[0].mUnk_00, 0, (s16) a->mUnk_0400[0].mUnk_02);
    for (c = data_020f44bc->mUnk_6f2c->vfunc_10()->mUnk_00; c != 0; c = c->mUnk_490) {
        Vec3 *s;
        s32 e;
        s32 i;
        s32 j;
        s32 k;
        s32 l;
        if ((c->mUnk_418 & 16) != 0 && (c->mUnk_2bf & 1) != 0 && c->mUnk_636 == 0 && func_020444cc(c) != 0) {
            s = c->vfunc_80();
            func_020b1468(&r, (s->x - x - 0x1000) >> 9, 0, (s->z - s->y - z - 0x600) >> 9);
            e = c->vfunc_79() >> 9;
            if (a->mUnk_4c9c == 0 && g == 0 && c->mUnk_65e != 0) {
                h = c->mUnk_6a0 / 10;
                if (a->mUnk_4c94 < h) {
                    func_020b144c(&a->mUnk_4ca0, &p);
                    a->mUnk_4cac.x = x + (p.x << 9);
                    a->mUnk_4cac.z = z + (p.z << 9);
                    a->mUnk_4cac.y = 0;
                    a->mUnk_4c94 = h;
                }
                g = 1;
                f = g;
            } else {
                i = q.x - r.x;
                j = q.z - r.z;
                if (func_01ff9ddc(r.x, r.z, e, a->mUnk_0400, a->mUnk_1000) != 0) {
                    if (a->mUnk_e1f8 == 15) {
                        k = func_020c1b28(i << 12, j << 12);
                        if (k >= 0) {
                            l = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        } else {
                            l = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        }
                        l = (s16) - (l << 2 >> 2);
                        if (k < 0) {
                            k = -k;
                        }
                        k = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                        func_020b1468(&t, l, 0, (s16) - (k << 2 >> 2));
                        func_020436b8(c, &t);
                        s = c->vfunc_80();
                        w.x = s->x;
                        w.y = s->y;
                        w.z = s->z;
                        func_0206f048(&m, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &w, 0, 0, 0xffff,
                                                        0, 0, 6));
                    } else {
                        func_02043e5c(c);
                    }
                    if (a->mUnk_4c9c == 0 && c->mUnk_668 == 0) {
                        if (a->mUnk_4c94 == 0) {
                            func_020b144c(&a->mUnk_4ca0, &r);
                            s = c->vfunc_80();
                            Vec3 y;
                            y.x = s->x;
                            y.y = s->y;
                            y.z = s->z;
                            func_020b144c(&a->mUnk_4cac, &y);
                        }
                        if (c->mUnk_2be == 2) {
                            h = c->mUnk_6a0 / 10;
                            if (a->mUnk_4c94 < h) {
                                func_020b144c(&a->mUnk_4ca0, &r);
                                s = c->vfunc_80();
                                y2.x = s->x;
                                y2.y = s->y;
                                y2.z = s->z;
                                func_020b144c(&a->mUnk_4cac, &y2);
                                a->mUnk_4c94 = h;
                            }
                            f = 1;
                        }
                    }
                }
            }
        }
    }
    return f;
}

static inline Vec3 func_020207ac_inline(Unk02003260F *d) {
    Vec3 u;
    if (d->mUnk_6f2c != 0) {
        return d->mUnk_6f2c->mUnk_19ec;
    }
    u.z = 0;
    u.y = 0;
    u.x = 0;
    return u;
}

// non-matching: frame, regs, order: the loads at +0, +4, +8 of r9 are shared with the stores at sp+0xc/+0x10/+0x14 and
// the subtractions, and the ldr/str/sub order differs; 13 words
s32 func_020207ac(Unk02022808 *a) {
    s32 f;
    Unk02003260F *d;
    Vec3 v;
    Vec3 t;
    Vec3 u;
    Unk0206549cB *l;
    Unk0206549c *e;
    s32 x;
    s32 z;
    if (a->mUnk_1000 < 0) {
        return 0;
    }
    f = 0;
    d = data_020f44bc;
    v = func_020207ac_inline(d);
    x = v.x;
    z = v.z;
    l = &d->mUnk_6f2c->mUnk_798;
    for (e = l->mUnk_00; e != 0; e = func_020655d8(e)) {
        if ((e->mUnk_44 & 1) != 0 && (e->mUnk_45 & 1) != 0) {
            s32 k;
            s32 m = e->mUnk_00;
            s32 n = e->mUnk_04;
            s32 o = e->mUnk_08;
            t.x = m;
            t.y = n;
            t.z = o;
            func_020b1468(&u, (m - x - 0x1000) >> 9, 0, (o - n - z - 0x600) >> 9);
            if (func_01ff9ddc(u.x, u.z, e->mUnk_24 >> 9, a->mUnk_0400, a->mUnk_1000) != 0) {
                if (a->mUnk_4c9c == 0) {
                    if (a->mUnk_4c94 == 0) {
                        func_020b144c(&a->mUnk_4ca0, &u);
                        func_020b144c(&a->mUnk_4cac, &t);
                    }
                    k = FX_DivS32(e->mUnk_46, 10);
                    if (a->mUnk_4c94 < k) {
                        func_020b144c(&a->mUnk_4ca0, &u);
                        func_020b144c(&a->mUnk_4cac, &t);
                        a->mUnk_4c94 = k;
                    }
                    f = 1;
                }
                if (func_020655e0((Unk020655e0 *) e) == 0) {
                    func_020652f4(l, e);
                }
            }
        }
    }
    return f;
}
