#include "itcm/code_01ffb4f0.h"
#include "main/code_02053f70.h"
#include "main/code_0201d5c4.h"
#include "main/code_020b6508.h"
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
#include "matrix_2x2_identity.h"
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
    s16 mUnk_00[10];
};

struct Unk01ffb8b4B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    union {
        /* 0c */ Unk02096248D mUnk_0c;
        /* 0c */ Unk01ffb8b4A mUnk_0cA;
    };
    /* 20 */ Unk02096248H mUnk_20;
};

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

extern "C" s32 func_01ffc280(Unk02058450E *a, Vec3 *b, s32 c) {
    s32 j[2];
    s32 k[2];
    Unk02003260C *s = a->mUnk_44;
    if (s == 0) {
        a->mUnk_44 = func_01ffc280_inline2(data_020f44bc, b);
        s = a->mUnk_44;
    }
    if (s == 0) {
        return 0;
    }
    Vec3 m = func_01ffc280_inline(s);
    s32 n[4];
    j[0] = b->x - m.x;
    j[1] = b->z - m.z;
    s32 x = j[0];
    s32 z = j[1];
    s32 x2 = j[0];
    s32 z2 = j[1];
    s32 o = c + 0x800;
    x -= o;
    z -= o;
    x2 += o;
    z2 += o;
    n[0] = x >> 12;
    n[1] = z >> 12;
    n[2] = x2 >> 12;
    n[3] = z2 >> 12;
    k[0] = j[0] >> 12;
    k[1] = j[1] >> 12;
    s32 t = 0;
    Unk02058450M *r = s->mUnk_354;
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
    Unk02058450D l = GetMaskedCellAttr(a, k[0], k[1]);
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

extern "C" void func_01ffb8b4(MapBg *a) {
    s32 i;
    u32 h;
    if (a->mUnk_0c != 0) {
        for (i = 0; i < 16; i++) {
            Unk01ffb8b4B t;
            if (a->mUnk_10.mUnk_00 != 0) {
                t.mUnk_00 = a->mUnk_10.mUnk_14;
                t.mUnk_04 = a->mUnk_10.mUnk_1c;
                t.mUnk_08 = a->mUnk_10.mUnk_08;
                t.mUnk_0c = a->mUnk_e4;
                t.mUnk_20.mUnk_00 = a->mUnk_64;
                t.mUnk_20.mUnk_04 = a->mUnk_68;
                t.mUnk_20.mUnk_08 = a->mUnk_60;
                t.mUnk_20.mUnk_0c = a->mUnk_10.mUnk_20;
                t.mUnk_20.mUnk_0e = a->mUnk_10.mUnk_10;
            } else {
                t.mUnk_00 = (u32) a->mUnk_64;
                t.mUnk_04 = (u32) a->mUnk_68;
                t.mUnk_08 = (u32) a->mUnk_60;
                t.mUnk_0c = a->mUnk_e4;
                t.mUnk_20.mUnk_00 = (void *) a->mUnk_10.mUnk_14;
                t.mUnk_20.mUnk_04 = (void *) a->mUnk_10.mUnk_1c;
                t.mUnk_20.mUnk_08 = (void *) a->mUnk_10.mUnk_08;
                t.mUnk_20.mUnk_0c = a->mUnk_10.mUnk_20;
                t.mUnk_20.mUnk_0e = a->mUnk_10.mUnk_10;
            }
            a->mUnk_f8[i].mUnk_00 = t.mUnk_00;
            a->mUnk_f8[i].mUnk_04 = t.mUnk_04;
            a->mUnk_f8[i].mUnk_08 = t.mUnk_08;
            *(Unk01ffb8b4A *) &a->mUnk_f8[i].mUnk_0c = t.mUnk_0cA;
            a->mUnk_f8[i].mUnk_20 = t.mUnk_20;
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
