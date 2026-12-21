#include "itcm/code_01ff8a34.h"
#include "itcm/code_01ff8000.h"
#include "main/code_02007230.h"
#include "main/code_02007330.h"
#include "main/code_02007354.h"
#include "main/code_020b11c4.h"
#include "main/code_020b6714.h"
#include "main/code_020b63a0.h"
#include "main/code_020b6468.h"
#include "main/code_020b62ac.h"
#include "main/code_020b5f7c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_02053dd0.h"
#include "main/code_02053e88.h"
#include "main/code_02057214.h"
#include "main/code_02058510.h"
#include "main/code_02056824.h"
#include "main/code_0205683c.h"
#include "main/code_020117bc.h"
#include "main/code_0201233c.h"
#include "main/code_02091280.h"
#include "code_020c5c00.h"
#include "code_020c6fb0.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_02002e6c.h"
#include "main/code_0204efa8.h"
#include "main/code_02090a0c.h"
#include "main/code_02092d04.h"
#include "main/code_020073a0.h"
#include "main/code_020071b0.h"
#include "main/code_02074ad4.h"

#pragma thumb off

void func_01ff8a34(Billboard *a, u32 b) {
    s32 s;
    Unk01ff8a34B *p;
    u32 n;
    s32 d;
    u32 i;
    u32 v;
    u32 m;
    Unk020b60f8B *e;

    p = (Unk01ff8a34B *) a->mUnk_38[b].mUnk_00;
    s = 0;
    d = func_020b63b8((Unk020b63a0 *) &a->mUnk_3c);
    n = a->mUnk_38[b].mUnk_04;
    m = reg_OS_IE;
    OS_SetIrqMask(m & ~1);
    func_020b6750(data_020f5008, 0x84);
    for (i = 0; i < n; i++) {
        e = &a->mUnk_34[p[i].mUnk_00];
        v = e->mUnk_04;
        func_020b6674(data_020f5008, 0x85, a->mUnk_34[p[i].mUnk_00].mUnk_00, d + s, v);
        s += v;
    }
    func_020b6750(data_020f5008, 0x86);
    OS_SetIrqMask(m);
}

void func_01ff8b04(Billboard *a) {
    s32 r;

    if (a->mUnk_30 == 0) {
        return;
    }
    a->mUnk_84 = a->mUnk_84 | 0x100;
    if (a->mUnk_84 & 0x10) {
        func_01ff8000(&a->mUnk_2a0, a->mUnk_30, &a->mUnk_58, &a->mUnk_64, 0);
        r = a->mUnk_2a0.mUnk_00;
        if ((a->mUnk_84 & 0x40) != 0 || a->mUnk_86 != r) {
            func_01ff8a34(a, r);
            a->mUnk_86 = r;
        }
    } else {
        func_01ff8000(&a->mUnk_2a0, a->mUnk_30, &a->mUnk_58, &a->mUnk_64, 0);
    }
    a->mUnk_84 = a->mUnk_84 & ~0x40;
    a->mUnk_84 = a->mUnk_84 | 0x80;
}

void func_01ff8bbc(Unk01ff8bbc *a) {
    ZSort *n;
    s32 v;
    s32 w;
    s32 w2;
    s32 c;
    s32 x;
    s32 y;
    s32 z;
    ZSort *p;
    s32 k;

    func_020b11e8(data_020f1890 + data_020f188c, 3);
    func_02007330(&a->mUnk_44);
    w = func_020b11c4();
    w2 = w * 2;
    x = 23;
    y = 23;
    z = 63;
    p = data_020f1894;
    while (p != 0) {
        c = p->mUnk_2c;
        if (c == -1) {
            v = p->vfunc_08()->x;
            if (v > w2) {
                c = x;
                x++;
                if (x == 64) {
                    x = 63;
                }
            } else if (v < w) {
                c = y;
                y++;
                if (y == 64) {
                    y = 63;
                }
            } else {
                c = z;
                z--;
                if (z < 23) {
                    z = 23;
                }
            }
        }
        func_02007230((Unk02007230 *) &a->mUnk_44, (Unk02007230 *) &p->mUnk_0c, c);
        p->vfunc_0c();
        n = p->mUnk_04;
        p->mUnk_04 = 0;
        p->mUnk_08 = 0;
        p = n;
    }
    data_020f1894 = 0;
    reg_G3_MTX_POP = 1;
}

s32 func_01ff8cf0(Unk01ff8cf0 *a, Unk02007048B *b) {
    s32 h;
    s32 j;
    s32 q;
    s32 f;
    s32 q0;
    s32 q1;
    s32 q2;
    s32 q3;
    s32 q4;
    u16 *d;
    s32 n;
    s32 i;
    s32 v;
    s32 r;
    s32 g;
    s32 l;
    u16 *s;
    u32 c;
    h = a->mUnk_0e != 0;
    j = a->mUnk_0c != 0;
    if (h == 0 && j == 0) {
        func_020b6468(a);
        return 0;
    }
    if (h != 0) {
        q = FX_DivS32((a->mUnk_0e & 0x1f) << 14, 31);
        q0 = FX_DivS32((a->mUnk_0e & 0x3e0) >> 5 << 14, 31);
        q1 = FX_DivS32((a->mUnk_0e & 0x7c00) >> 10 << 14, 31);
    }
    if (j != 0) {
        n = a->mUnk_10;
        q2 = (n & 0x3e0) >> 5;
        f = n & 0x1f;
        q3 = (n & 0x7c00) >> 10;
        q4 = FX_DivS32(a->mUnk_0c << 14, 31);
    }
    c = b->mUnk_0c->mUnk_04;
    n = c >> 1;
    d = a->mUnk_14;
    s = (u16 *) b->mUnk_0c->mUnk_00;
    if (j == 0) {
        for (i = 0; i < n; i++) {
            v = *(s++);
            r = v & 0x1f;
            g = (v & 0x3e0) >> 5;
            l = (v & 0x7c00) >> 10;
            r = r + ((31 - r) * q >> 14);
            g = g + ((31 - g) * q0 >> 14);
            l = l + ((31 - l) * q1 >> 14);
            if (r > 31) {
                r = 31;
            } else if (r < 0) {
                r = 0;
            }
            if (g > 31) {
                g = 31;
            } else if (g < 0) {
                g = 0;
            }
            if (l > 31) {
                l = 31;
            } else if (l < 0) {
                l = 0;
            }
            *(d++) = r | g << 5 | l << 10;
        }

    } else if (h == 0) {
        for (i = 0; i < n; i++) {
            v = *(s++);
            r = v & 0x1f;
            g = (v & 0x3e0) >> 5;
            l = (v & 0x7c00) >> 10;
            r = r + ((f - r) * q4 >> 14);
            g = g + ((q2 - g) * q4 >> 14);
            l = l + ((q3 - l) * q4 >> 14);
            if (r > 31) {
                r = 31;
            } else if (r < 0) {
                r = 0;
            }
            if (g > 31) {
                g = 31;
            } else if (g < 0) {
                g = 0;
            }
            if (l > 31) {
                l = 31;
            } else if (l < 0) {
                l = 0;
            }
            *(d++) = r | g << 5 | l << 10;
        }

    } else {
        for (i = 0; i < n; i++) {
            v = *(s++);
            r = v & 0x1f;
            g = (v & 0x3e0) >> 5;
            l = (v & 0x7c00) >> 10;
            r = r + ((31 - r) * q >> 14);
            g = g + ((31 - g) * q0 >> 14);
            l = l + ((31 - l) * q1 >> 14);
            r = r + ((f - r) * q4 >> 14);
            g = g + ((q2 - g) * q4 >> 14);
            l = l + ((q3 - l) * q4 >> 14);
            if (r > 31) {
                r = 31;
            } else if (r < 0) {
                r = 0;
            }
            if (g > 31) {
                g = 31;
            } else if (g < 0) {
                g = 0;
            }
            if (l > 31) {
                l = 31;
            } else if (l < 0) {
                l = 0;
            }
            *(d++) = r | g << 5 | l << 10;
        }
    }
    DC_FlushRange(a->mUnk_14, b->mUnk_0c->mUnk_04);
    if (func_020b63a0((Unk020b63a0 *) a) == 0) {
        func_020b62ac((Unk020b62ac *) a, 0, b->mUnk_0c->mUnk_04);
    }
    func_020b5f7c((Unk020b60f8 *) a, (s32) a->mUnk_14, b->mUnk_0c->mUnk_04);
    return 1;
}

// non-matching: size: the ldr at +0xc: r9 vs r0; the str at +0x1c: str vs ldr; 4 bytes smaller
s32 func_01ff90a0(Unk020075cc *a) {
    s32 n;
    s32 t;
    s32 q;
    s32 r;
    s32 g;
    s32 l;
    s32 k;
    s32 u;
    s32 w;
    s32 c;
    s32 e;
    s32 f;
    s32 h;

    n = a->mUnk_0c;
    if (n > 0) {
        t = a->mUnk_10;
        func_020b11e8(0x4000, t);
        c = a->mUnk_02;
        u = a->mUnk_07;
        k = a->mUnk_08 - u;
        e = c & 0x1f;
        f = (c & 0x3e0) >> 5;
        h = (c & 0x7c00) >> 10;
        w = a->mUnk_04;
        q = (t - n) * func_020b11c4();
        r = e + ((((w & 0x1f) - e) * q) >> 14);
        g = f + (((((w & 0x3e0) >> 5) - f) * q) >> 14);
        l = h + (((((w & 0x7c00) >> 10) - h) * q) >> 14);
        k = u + ((k * q) >> 14);
        if (r > 31) {
            r = 31;
        } else if (r < 0) {
            r = 0;
        }
        if (g > 31) {
            g = 31;
        } else if (g < 0) {
            g = 0;
        }
        if (l > 31) {
            l = 31;
        } else if (l < 0) {
            l = 0;
        }
        if (k > 31) {
            k = 31;
        } else if (k < 0) {
            k = 0;
        }
        a->mUnk_00 = r | (g << 5) | (l << 10);
        a->mUnk_06 = k;
        a->mUnk_0c = a->mUnk_0c - 1;
        if (a->mUnk_0c == 0) {
            a->mUnk_00 = a->mUnk_04;
            a->mUnk_06 = a->mUnk_08;
        }
        return 1;
    }
    return 0;
}

enum Unk01ff91f0B { Unk01ff91f0B_0, Unk01ff91f0B_1 };

static inline s32 func_01ff91f0_inline(Unk02058450E *a, Vec3 *b) {
    s32 r = func_02058540(a, b, 0x80000033);
    if ((r & 0x80000000) == 0) {
        r = 0;
    }
    return r;
}

// non-matching: frame, regs, order: ldr r8, [sp, #204] and ldr r7, [sp, #208] at +0x39c vs ldr r8, [sp, #172] before
// them and ldr r7, [sp, #204]; the stores at +0x3b4 to +0x3c4 use r8, r7, r3, r2 vs r7, r3, r2, r8; 9 words differ
// (first +0x39c)
Vec3 func_01ff91f0(Unk02003260A *b) {
    Vec3 v;
    Vec3 w;
    Vec3 x;
    Vec3 y;
    Vec3 z;
    s32 r;
    s32 m;
    Unk01ff91f0B e;
    Unk01ff91f0B f;
    ZSortCamera *p;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 k;
    Unk02003260N *h;

    v = *b->vfunc_130();
    r = b->mUnk_66c;
    w = b->mUnk_650;
    if (VEC_Mag(&w) > 0) {
        func_020b12fc(&w, r);
    }
    if (b->mUnk_750 == 4) {
        h = ((Unk02003260C *) b->mUnk_2f8)->mUnk_1a68;
        k = h != 0 ? h->mUnk_16 != 0 : 0;
        if (k != 0) {
            p = data_020f18c8->vfunc_94(b->mUnk_558);
            if (b->mUnk_7fc == 0) {
                Unk02053e88A t = func_02053dd0((u8 *) p, (Unk02003260C *) b->mUnk_2f8);
                b->mUnk_7f0 = t.x;
                b->mUnk_7f4 = t.y;
                b->mUnk_7f8 = t.z;
            }
            Unk02053e88A t = func_02053dd0((u8 *) p, (Unk02003260C *) b->mUnk_2f8);
            w.z = 0;
            w.y = 0;
            w.x = 0;
            v1 = t.x;
            v2 = t.y;
            v3 = t.z;
            Vec3 u;
            Unk02053e88A e = func_02053e88(p);
            u = e;
            func_020b144c(&v, &u);
            b->mUnk_7f0 = v1;
            b->mUnk_7f4 = v2;
            b->mUnk_7f8 = v3;
            b->mUnk_7fc = 1;
        }
    }
    if ((b->mUnk_464 == 0 || (b->mUnk_418 & 0x40000) != 0) && b->mUnk_48c == 1) {
        Unk02053e88A t = func_02057314((Unk02058450E *) &b->mUnk_2fc, b->vfunc_130(), b->mUnk_600);
        x = t;
        m = VEC_Mag(&x);
        e = Unk01ff91f0B_0;
        f = Unk01ff91f0B_0;
        if (m > 0) {
            if (func_01ff91f0_inline((Unk02058450E *) &b->mUnk_2fc, &v) & 0x80000000) {
                f = Unk01ff91f0B_1;
            }
        }
        if (f != 0) {
            if (func_02057214((Unk02058450E *) &b->mUnk_2fc, &v) != 0) {
                e = Unk01ff91f0B_1;
            }
        }
        if (e != 0) {
            w.z = 0;
            w.y = 0;
            w.x = 0;
        }
        if (m > 0) {
            if (r > m) {
                func_020b1434(&w, &x);
            } else {
                y = w;
                if (VEC_Mag(&y) > 0) {
                    z = x;
                    func_020b132c(&z);
                    r = VEC_DotProduct(&y, &z);
                    if (r < 0) {
                        r = -r;
                    }
                    func_020b12fc(&y, r);
                    Vec3 u;
                    Vec3 t;
                    t = w;
                    u = *func_020b141c(&t, &y);
                    func_020b144c(&y, &u);
                }
                Vec3 u;
                Vec3 t;
                t = y;
                u = *func_020b1434(&t, &x);
                func_020b144c(&w, &u);
            }
        }
    }
    func_020b1434(&v, &w);
    v.y = v.y + b->mUnk_65c;
    if (v.y < 0) {
        v.y = 0;
    }
    if (b->mUnk_2f8 != 0) {
        const Vec3 &t = func_0205683c(&b->mUnk_2f8);
        v1 = t.x;
        v2 = t.y;
        v3 = t.z;
        Vec3 a1;
        Vec3 u;
        u = func_02056824(&b->mUnk_2f8);
        a1.x = v1;
        a1.y = v2;
        a1.z = v3;
        Vec3 *q = func_020b1434(&a1, &u);
        s32 g = q->x;
        s32 h = q->z;
        if (v.x < v1) {
            v.x = v1;
        } else if (v.x > g - 1) {
            v.x = g - 1;
        }
        if (v.z < v3) {
            v.z = v3;
        } else if (v.z > h - 1) {
            v.z = h - 1;
        }
    }
    return v;
}

static inline Vec3 func_01ff9620_inline(Vec3 *p) {
    Vec3 x;
    x.x = p->x & -0x200;
    x.y = p->y & -0x200;
    x.z = p->z & -0x200;
    return x;
}

void func_01ff9620(Unk02003260A *a) {
    Vec3 v;
    Vec3 t;
    Vec3 u;
    Vec3 u2;
    Vec3 u3;
    Vec3 w;

    if (func_02012ac0((UnkStruct_02007bc4 *) a) != 0) {
        return;
    }
    if ((a->mUnk_418 & 0xe000) != 0) {
        return;
    }
    v.z = 0;
    v.y = 0;
    v.x = 0;
    if (a->mUnk_5f0 == 7) {
        if (func_02011824((UnkStruct_02007bc4 *) a, &t) != 0) {
            u = t;
            func_020b144c(&v, &u);
        } else {
            u2 = *a->vfunc_130();
            func_020b144c(&v, &u2);
        }
        v.y = 0;
    } else {
        u3 = *a->vfunc_130();
        func_020b144c(&v, &u3);
        w.x = a->mUnk_670;
        w.y = a->mUnk_674;
        w.z = a->mUnk_678;
        func_020b1434(&v, &w);
        v.y = 0;
    }
    a->mUnk_4d8 = func_01ff9620_inline(&v);
    func_01ffef2c((Unk02090a0c *) &a->mUnk_4d4);
}
