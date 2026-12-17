#include "main/code_02057214.h"
#include "main/code_02008c90.h"
#include "main/code_02057ffc.h"
#include "main/code_020b132c.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_02058084.h"
#include "main/code_02058510.h"
#include "main/code_020586a8.h"

#pragma thumb off

static inline s32 func_02057214_inline(Unk02058450E *a, Vec3 *b) {
    s32 r = func_02058540(a, b, 0x80000033);
    if ((r & 0x80000000) == 0) {
        r = 0;
    }
    return r;
}

static inline Unk02003260C *func_02057b8c_inline(Vec3 *a) {
    Unk02003260F *g = data_020f44bc;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (g->mUnk_6f1c[i] != 0 && g->mUnk_6f1c[i]->vfunc_34(a) != 0) {
            return g->mUnk_6f1c[i];
        }
    }
    return 0;
}

s32 func_02057214(Unk02058450E *a, Vec3 *b) {
    s32 c;
    s32 r;
    Unk02003260C *p;
    if ((func_02057214_inline(a, b) & 0x80000000) != 0) {
        c = func_02057214_inline(a, b) & 3;
        p = a->mUnk_44;
        if (p != 0) {
            p = func_02057b8c_inline(b);
        }
        if (p != 0) {
            Unk02003260Y *l = p->mUnk_1ae0;
            if (l == 0) {
                r = 0;
            } else {
                r = l->vfunc_50(c);
            }
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

u8 func_02057304(Unk02058450E *a, s32 b) {
    return a->mUnk_50[b].mUnk_08;
}

static inline Vec3 func_02057314_inline(Unk02003260Y *l, Vec3 *b) {
    Vec3 z;
    if (l != 0) {
        return l->vfunc_28(b);
    }
    z.z = 0;
    z.y = 0;
    z.x = 0;
    return z;
}

static inline void func_02057314_inline2(Vec3 *a, Vec3 *p) {
    Vec3 v;
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    func_020b141c(a, &v);
}

Vec3 func_02057314(Unk02058450E *a, Vec3 *b, s32 c) {
    Vec3 r;
    Vec3 s;
    Vec3 t2;
    Vec3 w;
    func_020b1468(&r, 0, 0, 0);
    if (a->mUnk_44 != 0) {
        Unk02003260Y *l = a->mUnk_44->mUnk_1ae0;
        s32 k;
        s32 m;
        s32 e;
        s32 g;
        s32 n;
        if (l == 0) {
            k = 0;
        } else {
            k = l->vfunc_3c();
        }
        if (c != 0 || (k == 1 && c == 0) || k == 3) {
            l = a->mUnk_44->mUnk_1ae0;
            w = func_02057314_inline(l, b);
            func_020b1434(&r, &w);
        }
        if ((func_02057214_inline(a, b) & 0x80000000) == 0) {
            goto end;
        }
        m = func_02057214_inline(a, b);
        e = m & 3;
        g = m & 0x30;
        l = a->mUnk_44->mUnk_1ae0;
        if (l == 0) {
            k = 0;
        } else {
            k = l->vfunc_4c(e);
        }
        if (c != 0 || (k == 1 && c == 0) || k == 3) {
        } else {
            goto end;
        }
        l = a->mUnk_44->mUnk_1ae0;
        if (l == 0) {
            n = 0;
        } else {
            n = l->vfunc_40(e);
        }
        if (n == 0) {
            goto end;
        }
        s.z = 0;
        s.y = 0;
        s.x = 0;
        if (g == 0) {
            s.z = -n;
        } else if (g == 0x10) {
            s.z = n;
        } else if (g == 0x20) {
            s.x = -n;
        } else if (g == 0x30) {
            s.x = n;
        }
        l = a->mUnk_44->mUnk_1ae0;
        if (l == 0) {
            n = 0;
        } else {
            n = l->vfunc_54(e);
        }
        if (n != 0) {
            t2 = *b;
            if (g == 0 || g == 0x10) {
                t2.x = (t2.x / 0x2000) << 13;
                t2.x += 0x1000;
            } else if (g == 0x20 || g == 0x30) {
                t2.z = (t2.z / 0x2000) << 13;
                t2.z += 0x1000;
            }
            func_02057314_inline2(&t2, b);
            t2.y = 0;
            if (func_020b126c(&t2) > 0x200) {
                func_020b12fc(&t2, 0x200);
            }
            func_020b1434(&s, &t2);
        }
        func_020b1434(&r, &s);
    }
end:
    return r;
}

u8 func_02057610(Unk02058450E *a, s32 b) {
    return a->mUnk_50[b].mUnk_09;
}

s32 func_02057620(Unk02058450E *a, s32 b) {
    return a->mUnk_50[b].mUnk_00;
}

s32 func_02057630(Unk02058450E *a, s32 b) {
    return a->mUnk_50[b].mUnk_04;
}

Vec3 func_02057640(Unk02057214B *a) {
    Vec3 v;
    v.x = a->mUnk_3c;
    v.y = a->mUnk_40;
    v.z = a->mUnk_44;
    func_020b13b4(&v, a->mUnk_48);
    return v;
}

s32 func_02057684(Unk02058450E *a) {
    return a->mUnk_4c;
}

s32 func_0205768c(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    Vec3 v = *c;
    s32 y = v.y;
    s32 r = 0;
    if (func_020587ec(a) != 0) {
        if (func_01ffc51c(a, b, &v) != 0) {
            Vec3 t = a->mUnk_18;
            v = t;
            r = 1;
        }
        func_020587e8(a);
    }
    v.y = y;
    *d = v;
    return r;
}

s32 func_02057738(void *a, Vec3 *b, Vec3 *c, Vec3 *d) {
    if (func_020587ec(a) != 0) {
        func_020587e8(a);
    }
    *d = *c;
    return 0;
}

s32 func_0205777c(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    s32 x;
    s32 z;
    Vec3 v;
    if (c->x > 0x800) {
        if (func_02057b54(a, b, 1, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, 1, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, 1, 2) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, 1, -2) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, 1, 3) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, 1, -3) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
    } else if (c->x < -0x800) {
        if (func_02057b54(a, b, -1, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -1, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, -1, 2) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -1, -2) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, -1, 3) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -1, -3) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
    } else if (c->z > 0x800) {
        if (func_02057b54(a, b, 1, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -1, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, 2, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -2, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, 3, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (func_02057b54(a, b, -3, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
    } else if (c->z < -0x800) {
        if (func_02057b54(a, b, 1, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, -1, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, 2, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, -2, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, 3, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (func_02057b54(a, b, -3, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
    }
    return 0;
found:
    func_020b1468(&v, x << 12, 0, z << 12);
    func_020b132c(&v);
    *d = v;
    return 1;
}

s32 func_02057b54(Unk02058450E *a, Vec3 *b, s32 c, s32 d) {
    Vec3 v;
    v.x = b->x + (c << 12);
    v.y = b->y;
    v.z = b->z + (d << 12);
    return func_020587c8(a, &v);
}

static inline s32 func_02057b8c_inline2(Unk02003260C *p, Unk02058450D *b) {
    Unk02058450M *m = p->mUnk_354;
    if (m != 0) {
        u16 *w = m->mUnk_00 + m->mUnk_04 * b->mUnk_04;
        return (w[b->mUnk_00] & 0x8000) > 0;
    }
    return 0;
}

// non-matching: size, frame: sub sp, sp, #8 in place of #16; the two word stores of the 8-byte local at sp+0 are
// missing; 8 bytes smaller
s32 func_02057b8c(Vec3 *a) {
    Unk02003260C *p = func_02057b8c_inline(a);
    if (p != 0) {
        Unk02058450D d;
        Unk02058450D v;
        func_02057ffc(&v, p, a);
        d = v;
        return func_02057b8c_inline2(p, &d);
    }
    return 0;
}

static inline Unk02058450D *func_02057c68_inline(Unk02003260C *p, Vec3 *a) {
    Unk02058450D b;
    Unk02058450D v;
    Unk02058450M *m;
    Unk02058450D *d;
    func_02057ffc(&v, p, a);
    b = v;
    m = p->mUnk_354;
    if (m != 0 && b.mUnk_00 >= 0 && (u32) b.mUnk_00 < m->mUnk_04 && b.mUnk_04 >= 0 && (u32) b.mUnk_04 < m->mUnk_08) {
        u16 *w = m->mUnk_00 + m->mUnk_04 * b.mUnk_04;
        u16 e = w[b.mUnk_00];
        if ((e & 0x8000) > 0) {
            d = p->mUnk_1ae8[e & 0x7fff].mUnk_0c;
        } else {
            d = &m->mUnk_0c[e & 0xff];
        }
    } else {
        d = &p->mUnk_0c;
    }
    return d;
}

// non-matching: size, frame: sub sp, sp, #8 in place of #16; the two word stores of the 8-byte local at sp+0 are
// missing; 8 bytes smaller
s32 func_02057c68(Vec3 *a) {
    Unk02003260C *p = func_02057b8c_inline(a);
    Unk02058450D *d;
    if (p != 0) {
        d = func_02057c68_inline(p, a);
    } else {
        d = 0;
    }
    if (d != 0) {
        return d->mUnk_04;
    }
    return 0;
}

s32 func_02057d9c(Vec3 *a, s32 b) {
    return b & func_02057db0(a);
}

s32 func_02057db0(Vec3 *a) {
    s32 r = func_02057dcc(a);
    if ((r & 0x80000000) != 0) {
        r = 0;
    }
    return r;
}

// non-matching: size, frame: sub sp, sp, #8 in place of #16; the two word stores of the 8-byte local at sp+0 are
// missing; 8 bytes smaller
s32 func_02057dcc(Vec3 *a) {
    Unk02003260C *p = func_02057b8c_inline(a);
    Unk02058450D *d;
    if (p != 0) {
        d = func_02057c68_inline(p, a);
    } else {
        d = 0;
    }
    if (d != 0) {
        return d->mUnk_00;
    }
    return 0;
}

// non-matching: size, frame: sub sp, sp, #8 in place of #16; the two word stores of the 8-byte local at sp+0 are
// missing; 8 bytes smaller
u16 *func_02057f00(Vec3 *a) {
    Unk02003260C *p = func_02057b8c_inline(a);
    if (p != 0) {
        Unk02058450D d;
        Unk02058450D v;
        Unk02058450M *m;
        func_02057ffc(&v, p, a);
        d = v;
        m = p->mUnk_354;
        if (m != 0) {
            u16 *r = m->mUnk_00 + m->mUnk_04 * d.mUnk_04;
            u16 e = r[d.mUnk_00];
            u16 *q = r + d.mUnk_00;
            if ((e & 0x8000) > 0) {
                q = &p->mUnk_1ae8[e & 0x7fff].mUnk_10;
            }
            return q;
        }
        return 0;
    }
    return 0;
}
