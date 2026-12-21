#include "itcm/code_01ffb4f0.h"
#include "main/code_02053f70.h"
#include "main/code_02054d9c.h"
#include "main/code_0201d5c4.h"
#include "main/code_020b6508.h"
#include "main/code_020b6714.h"
#include "main/code_02055b20.h"
#include "main/code_0201cf50.h"
#include "main/code_020586a8.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"
#include "itcm/code_01ffe218.h"
#include "main/code_02008c90.h"
#include "main/code_020b132c.h"
#include "main/code_02057214.h"
#include "main/code_020b0be8.h"
#include "code_020c141c.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "registers.h"

#pragma thumb off

static inline s32 func_01ffb4f0_inline(s32 x) {
    return x < 0 ? -x : x;
}

static inline s32 func_01ffb4f0_inline2(const Unk02096248C *p) {
    return p->mUnk_28;
}

extern "C" void func_01ffb4f0(MapBg *a) {
    s32 e;
    s32 f;
    if ((a->mUnk_04 != 0) ? a->mUnk_05 : 0) {
        Unk02053f70D b;
        volatile Unk02053f70D c;
        c.mUnk_00 = reg_GX_DISPCNT;
        b.mUnk_00 = c.mUnk_00;
        if (a->mUnk_46 == 2) {
            u32 g = b.mUnk_00C.mUnk_00_8;
            if ((g & 4) == 0) {
                func_020b6714(data_020f5008, 40, g | 4);
            }
        }
    }
    e = a->mUnk_50;
    f = a->mUnk_52;
    if (e < 0 || f < 0 || e >= (a->mUnk_10.mUnk_20 << 3) || f >= (a->mUnk_10.mUnk_22 << 3)) {
        return;
    }
    if (func_02054d94(a)) {
        if (a->mUnk_40 == 0) {
            func_0201d5c4(a);
            a->mUnk_40 = 1;
        }
        if ((a->mUnk_04 != 0) ? a->mUnk_05 : 0) {
            s32 g = 1;
            if (func_0205459c(a, e, f) == 0) {
                g = 0;
            }
            if (func_02054f8c(a) == 0) {
                g = 0;
            }
            if (func_02054d9c(a) == 0) {
                g = 0;
            }
            if (g != 0) {
                func_02054d80(a);
            }
        }
    } else {
        if (func_02054d8c(a)) {
            func_02054d9c(a);
            func_02054d74(a);
        }
        a->mUnk_54 = e - a->mUnk_58;
        a->mUnk_56 = f - a->mUnk_5a;
        if (a->mUnk_10.mUnk_01 != 0 || func_01ffb4f0_inline2(&a->mUnk_10) == 0) {
            if (a->mUnk_43 != 0 || func_01ffb4f0_inline(a->mUnk_54) > (a->mUnk_48 << 2) - 128 ||
                func_01ffb4f0_inline(a->mUnk_56) > (a->mUnk_4a << 2) - 96) {
                func_0205459c(a, e, f);
            }
        } else if (func_01ffb4f0_inline2(&a->mUnk_10) > 0) {
            if (a->mUnk_43 != 0 || func_01ffb4f0_inline(a->mUnk_54) > ((a->mUnk_84 * a->mUnk_10.mUnk_28) << 2) - 128 ||
                func_01ffb4f0_inline(a->mUnk_56) > ((a->mUnk_86 * a->mUnk_10.mUnk_28) << 2) - 96) {
                func_0205459c(a, e, f);
                func_02054f8c(a);
            }
        }
    }
    if (a->mUnk_10.mUnk_01 != 0) {
        e = 128;
        f = 96;
    } else if (a->mUnk_10.mUnk_28 == 0) {
        e = a->mUnk_54 + (a->mUnk_48 << 2);
        f = a->mUnk_56 + (a->mUnk_4a << 2);
    } else {
        s32 j = func_01ffb4f0_inline2(&a->mUnk_10);
        e = a->mUnk_54 + ((a->mUnk_84 * j) << 2);
        f = a->mUnk_56 + ((a->mUnk_86 * j) << 2);
    }
    if (a->mUnk_46 == 2) {
        func_020c141c(data_01ffb4d0.mUnk_00, a->mUnk_e0, a->mUnk_e0);
        func_020b65b4(data_020f5008, 99, (s32) &data_01ffb4d0, e, f, e - 128, f - 96);
        Unk020f44cc *p = data_020f44cc;
        p->mUnk_60.mUnk_00[2] = data_01ffb4d0;
        p->mUnk_a0.mUnk_00[2] = e;
        p->mUnk_b0.mUnk_00[2] = f;
        func_020b6714(data_020f5008, 87, a->mUnk_10.mUnk_04);
    } else if (a->mUnk_46 == 3) {
        func_020c141c(data_01ffb4e0.mUnk_00, a->mUnk_e0, a->mUnk_e0);
        func_020b65b4(data_020f5008, 100, (s32) &data_01ffb4e0, e, f, e - 128, f - 96);
        Unk020f44cc *p = data_020f44cc;
        p->mUnk_60.mUnk_00[3] = data_01ffb4e0;
        p->mUnk_a0.mUnk_00[3] = e;
        p->mUnk_b0.mUnk_00[3] = f;
        func_020b6714(data_020f5008, 88, a->mUnk_10.mUnk_04);
    }
}

static inline s32 func_01ffb8b4_inline(Unk02096248F *a) {
    s32 r = 1;
    if (a != 0) {
        if (a->mUnk_00 != 2) {
            r = 0;
        }
    }
    return r;
}

struct Unk01ffb8b4A {
    u16 mUnk_00;
    u16 mUnk_02;
    s16 mUnk_04[4];
    s16 mUnk_0c[4];
};
struct Unk01ffb8b4B {
    s16 mUnk_00[10];
};
struct Unk01ffb8b4C {
    void *mUnk_00[3];
    u16 mUnk_0c;
    u16 mUnk_0e;
};
// non-matching: frame, order: sub sp #36 vs #52: the two stack structs at sp+0 and sp+20 vs sp+12 and sp+32; 26 words
// differ (first +0x4)
extern "C" void func_01ffb8b4(MapBg *a) {
    s32 i;
    u32 h;
    if (a->mUnk_0c != 0) {
        for (i = 0; i < 16; i++) {
            Unk02096248D v;
            Unk01ffb8b4C w;
            u32 p;
            u32 q;
            u32 r;
            if (a->mUnk_10.mUnk_00 != 0) {
                p = a->mUnk_10.mUnk_14;
                q = a->mUnk_10.mUnk_1c;
                r = a->mUnk_10.mUnk_08;
                *(Unk01ffb8b4A *) &v = *(Unk01ffb8b4A *) &a->mUnk_e4;
                w.mUnk_00[0] = a->mUnk_64;
                w.mUnk_00[1] = a->mUnk_68;
                w.mUnk_00[2] = a->mUnk_60;
                w.mUnk_0c = a->mUnk_10.mUnk_20;
                w.mUnk_0e = a->mUnk_10.mUnk_10;
            } else {
                p = (u32) a->mUnk_64;
                q = (u32) a->mUnk_68;
                r = (u32) a->mUnk_60;
                *(Unk01ffb8b4A *) &v = *(Unk01ffb8b4A *) &a->mUnk_e4;
                w.mUnk_00[0] = (void *) a->mUnk_10.mUnk_14;
                w.mUnk_00[1] = (void *) a->mUnk_10.mUnk_1c;
                w.mUnk_00[2] = (void *) a->mUnk_10.mUnk_08;
                w.mUnk_0c = a->mUnk_10.mUnk_20;
                w.mUnk_0e = a->mUnk_10.mUnk_10;
            }
            a->mUnk_f8[i].mUnk_00 = p;
            a->mUnk_f8[i].mUnk_04 = q;
            a->mUnk_f8[i].mUnk_08 = r;
            *(Unk01ffb8b4B *) &a->mUnk_f8[i].mUnk_0c = *(Unk01ffb8b4B *) &v;
            a->mUnk_f8[i].mUnk_20 = *(Unk02096248H *) &w;
            if (!func_01ffb8b4_inline(a->mUnk_f8[i].mUnk_34)) {
                h = func_02055d08((Unk02055b20B *) &a->mUnk_f8[(u32) i], a->mUnk_46,
                                  func_0201cf50((Unk0201cf50 *) a->mUnk_0c));
                if (h & 1) {
                    func_020541e0(a);
                    a->mUnk_42 = 1;
                }
                if (h & 2) {
                    a->mUnk_43 = 1;
                }
            }
        }
    }
}

extern "C" s32 func_01ffbab0(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    Vec3 e = *b;
    Vec3 f;
    Vec3 l;
    Vec3 m;
    Vec3 o;
    Vec3 q;
    s32 r;
    s32 h;
    s32 g;
    s32 i;
    s32 j;
    s32 k;
    f = *c;
    r = f.y;
    g = 0;
    if (func_020587ec(a) != 0) {
        k = 0;
        h = 0;
        while (func_01ffc51c(a, &e, &f) != 0) {
            g = 1;
            if (h > 20) {
                Vec3 p1;
                p1 = *b;
                func_020b144c(&f, &p1);
                break;
            }
            if (k != 0) {
                Vec3 p3;
                Vec3 p2 = a->mUnk_18;
                p3 = p2;
                func_020b144c(&f, &p3);
                break;
            }
            Vec3 p4 = a->mUnk_18;
            e = p4;
            Unk01ffc46cA p5 = func_01ffc46c(a);
            l = p5;
            Vec3 p6 = a->mUnk_30;
            m = p6;
            Vec3 p7;
            p7 = e;
            func_020b141c(&m, &p7);
            i = VEC_Mag(&m);
            if (i == 0) {
                Vec3 p8;
                p8 = e;
                func_020b144c(&f, &p8);
                break;
            }
            func_020b132c(&m);
            Vec3 p9;
            p9 = l;
            VEC_CrossProduct(&p9, &m, &p9);
            o = p9;
            j = VEC_Mag(&o);
            if (j == 0) {
                Vec3 p10;
                p10 = e;
                func_020b144c(&f, &p10);
                break;
            }
            Vec3 p11;
            Vec3 p12;
            Vec3 p14;
            Vec3 p13;
            Vec3 p18;
            Vec3 p17;
            Vec3 p16;
            Vec3 p15;
            p12 = e;
            p11 = f;
            q = *func_020b141c(&p11, &p12);
            func_020b132c(&o);
            p13 = o;
            VEC_CrossProduct(&p13, &l, &p13);
            p14 = p13;
            func_020b144c(&m, &p14);
            func_020b132c(&m);
            j = VEC_DotProduct(&q, &m);
            p15 = m;
            p16 = *func_020b13b4(&p15, j);
            p17 = e;
            p18 = *func_020b1434(&p17, &p16);
            func_020b144c(&f, &p18);
            k = 1;
            h++;
        }
        func_020587e8(a);
    }
    f.y = r;
    *d = f;
    return g;
}

extern "C" s32 func_01ffbe68(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    Vec3 e = *b;
    Vec3 f;
    Vec3 l;
    Vec3 m;
    Vec3 o;
    Vec3 q;
    s32 r;
    s32 h;
    s32 g;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    f = *c;
    r = f.y;
    g = 0;
    if (func_020587ec(a) != 0) {
        k = g;
        n = -0x1000;
        h = k;
        while (func_01ffc51c(a, &e, &f) != 0) {
            g = 1;
            if (h > 20) {
                Vec3 p1;
                p1 = *b;
                func_020b144c(&f, &p1);
                break;
            }
            if (k != 0) {
                Vec3 p3;
                Vec3 p2 = a->mUnk_18;
                p3 = p2;
                func_020b144c(&f, &p3);
                break;
            }
            Vec3 p4 = a->mUnk_18;
            e = p4;
            Unk01ffc46cA p5 = func_01ffc46c(a);
            l = p5;
            Vec3 p6 = a->mUnk_30;
            m = p6;
            Vec3 p7;
            p7 = e;
            func_020b141c(&m, &p7);
            i = VEC_Mag(&m);
            if (i == 0) {
                Vec3 p8;
                p8 = e;
                func_020b144c(&f, &p8);
                break;
            }
            func_020b132c(&m);
            Vec3 p9;
            p9 = l;
            VEC_CrossProduct(&p9, &m, &p9);
            o = p9;
            j = VEC_Mag(&o);
            if (j == 0) {
                func_020b13b4(&m, n);
                if (func_0205777c(a, &e, &m, &m) != 0) {
                    Vec3 p10;
                    Vec3 p11;
                    Vec3 p12;
                    Vec3 p13;
                    p13 = m;
                    p12 = *func_020b13b4(&p13, i);
                    p11 = e;
                    p10 = *func_020b1434(&p11, &p12);
                    func_020b144c(&f, &p10);
                } else {
                    Vec3 p14;
                    p14 = e;
                    func_020b144c(&f, &p14);
                    break;
                }
            } else {
                Vec3 p15;
                Vec3 p16;
                Vec3 p17;
                Vec3 p18;
                Vec3 p19;
                Vec3 p20;
                func_020b132c(&o);
                p16 = o;
                VEC_CrossProduct(&p16, &l, &p16);
                p15 = p16;
                func_020b144c(&m, &p15);
                func_020b132c(&m);
                p20 = m;
                p19 = *func_020b13b4(&p20, i);
                p18 = e;
                p17 = *func_020b1434(&p18, &p19);
                func_020b144c(&f, &p17);
                k = 1;
            }
            h++;
        }
        func_020587e8(a);
    }
    f.y = r;
    *d = f;
    return g;
}

static inline Unk02003260C *func_01ffc280_inline2(MapMgr *q, Vec3 *b) {
    for (s32 i = 0; i < 4; i++) {
        if (q->mUnk_6f1c[i] != 0 && q->mUnk_6f1c[i]->vfunc_34(b) != 0) {
            return q->mUnk_6f1c[i];
        }
    }
    return 0;
}

static inline Vec3 func_01ffc280_inline(Unk02003260C *a) {
    return a->mUnk_19ec;
}

// non-matching: frame, regs, order: mov r5, r0 at +0x8 vs mov r4, r0; the Vec3 copy at +0x90: sp+52 vs sp+36; the array
// stores at +0xf0: sp+36 vs sp+48; loop counter r6 vs r5; 53 words differ (first +0x8)
extern "C" s32 func_01ffc280(Unk02058450E *a, Vec3 *b, s32 c) {
    s32 j[2];
    s32 k[2];
    s32 n[4];
    Vec3 m;
    s32 o;
    if (a->mUnk_44 == 0) {
        a->mUnk_44 = func_01ffc280_inline2(data_020f44bc, b);
    }
    if (a->mUnk_44 == 0) {
        return 0;
    }
    Unk02003260C *s = a->mUnk_44;
    m = func_01ffc280_inline(s);
    j[0] = b->x - m.x;
    j[1] = b->z - m.z;
    o = c + 0x800;
    n[0] = (j[0] - o) >> 12;
    n[1] = (j[1] - o) >> 12;
    n[2] = (j[0] + o) >> 12;
    n[3] = (j[1] + o) >> 12;
    k[0] = j[0] >> 12;
    k[1] = j[1] >> 12;
    Unk02058450M *r = s->mUnk_354;
    s32 t = 0;
    if (r != 0) {
        if (k[0] < 0) {
            k[0] = 0;
            t = 1;
        } else if (k[0] > r->mUnk_04 - 1) {
            k[0] = r->mUnk_04 - 1;
            t = 1;
        }
        if (k[1] < 0) {
            k[1] = 0;
            t = 1;
        } else if (k[1] > r->mUnk_08 - 1) {
            k[1] = r->mUnk_08 - 1;
            t = 1;
        }
    }
    if (t != 0) {
        return 0;
    }
    Unk02058450D l = func_020586a8(a, k[0], k[1]);
    if (l.mUnk_00 != 0 || l.mUnk_04 != 0) {
        return 0;
    }
    if (c > 0) {
        if (func_01ffe2dc(a, j, n, k, c) != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" Unk01ffc46cA func_01ffc46c(void *p) {
    Unk02058450E *b = (Unk02058450E *) p;
    Vec3 v;
    s32 m;
    s32 k;
    VEC_Subtract(&b->mUnk_18, &b->mUnk_24, &v);
    m = VEC_Mag(&v);
    if (m == 0) {
        v.x = v.y = v.z = 0;
    } else {
        k = FX_DivS32(0x1000000, m);
        v.x = MUL_FIXED12_ROUNDED(v.x, k);
        v.y = MUL_FIXED12_ROUNDED(v.y, k);
        v.z = MUL_FIXED12_ROUNDED(v.z, k);
    }
    return (Unk01ffc46cA &) v;
}
