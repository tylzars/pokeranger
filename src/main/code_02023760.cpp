#include "main/code_02023760.h"
#include "main/code_02040018.h"
#include "main/code_02023168.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206b98c.h"
#include "main/code_0206a390.h"
#include "main/code_0206eb08.h"
#include "main/code_0206ec18.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b12fc.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "main/code_02026444.h"
#include "main/code_02027124.h"

#pragma thumb off

void func_020248fc(Unk0206a318C *a, CaptureLine *b, s32 c, Vec3 *d, Unk02022808J *e, s32 f, Vec3 *g, u16 h) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C q;
    func_0206f048(a, 0);
    j = -1;
    k = -1;
    for (i = 0; i < f; i++) {
        if (func_0206efd8(&e[i].mUnk_04) == 0) {
            break;
        }
        if (e[i].mUnk_00 > k) {
            j = i;
            k = e[i].mUnk_00;
        }
    }
    if (i >= f && j >= 0) {
        func_0206b4ac((Unk0206b4ac *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0), (Unk0206b4acB *) &e[j].mUnk_04);
        i = j;
    }
    if (i < f) {
        func_0206f048(&q, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, c, 0, d, g, 0, 0xffff, h, 0, 6));
        a->mUnk_00 = q.mUnk_00;
        a->mUnk_04 = q.mUnk_04;
        e[i].mUnk_04.mUnk_00 = (Unk020655e0B *) a->mUnk_00;
        e[i].mUnk_04.mUnk_04 = a->mUnk_04;
        e[i].mUnk_00 = 0;
    }
}

void func_020248b8(CaptureLine *a, Unk02022808J *b, s32 c) {
    s32 i;
    for (i = 0; i < c; i++) {
        if (func_0206efd8(&b[i].mUnk_04)) {
            b[i].mUnk_00++;
        }
    }
}

void func_020247a8(CaptureLine *a) {
    if (a->mUnk_e1f8 == 12) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x8c, &w, a->mUnk_df40, 8, 0, 4);
            }
        }
        func_02026444(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_df40, 8);
}

void func_02024698(CaptureLine *a) {
    if (a->mUnk_e1f8 == 3) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x83, &w, a->mUnk_dfa0, 10, 0, 4);
            }
        }
        func_02026444(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_dfa0, 10);
}

void func_02024550(CaptureLine *a) {
    if (a->mUnk_e1f8 == 2) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                w.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x151);
                func_020248fc(&u, a, 0x151, &w, a->mUnk_e018, 8, 0, 4);
            }
        }
        func_02026444(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_e018, 8);
}

void func_020242a0(CaptureLine *a) {
    s16 x = a->mUnk_4c84;
    s16 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 4) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                a->mUnk_e1c8++;
            }
            if (a->mUnk_e1c8 >= 4) {
                Unk02022808B *k;
                Vec3 v;
                s32 m;
                a->mUnk_e1c8 = 0;
                k = (Unk02022808B *) ((u8 *) &((Unk02022808B *) a)[a->mUnk_1000 - 1] + 0x400);
                func_020b1468(&v, (x - *(s16 *) &k->mUnk_00) << 9, 0, (y - *(s16 *) &k->mUnk_02) << 9);
                m = VEC_Mag(&v);
                if (m > 0) {
                    Unk020655e0B *p;
                    s32 i;
                    a->mUnk_dd50.x = x;
                    a->mUnk_dd50.y = y;
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    func_020b12fc(&v, m);
                    p = func_0206ba70(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    while (p != 0) {
                        func_0206e1d4(p, &v, 0x1000U / (((u32) p->mUnk_334 + 1) << 4));
                        p = func_0206b9d8(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    }
                    for (i = 0; i < 6; i++) {
                        if (func_0206efd8(&a->mUnk_e138[i]) == 0) {
                            Vec3 z;
                            Vec3 w;
                            Unk0206a318C u;
                            w = func_02027570(a);
                            z = w;
                            z.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84);
                            func_0206f048(&u, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, 0x84, 0, &z, &v,
                                                            0, 0xffff, 4, 0, 6));
                            a->mUnk_e138[i].mUnk_00 = (Unk020655e0B *) u.mUnk_00;
                            a->mUnk_e138[i].mUnk_04 = u.mUnk_04;
                            break;
                        }
                    }
                }
            }
        } else {
            a->mUnk_e1c8 = 0;
        }
        func_02026444(a);
        func_02023590(a);
    } else {
        a->mUnk_e1c8 = 0;
    }
}

void func_02024278(CaptureLine *a) {
    if (a->mUnk_e1f8 == 1) {
        func_02026444(a);
        func_02023590(a);
    }
}

void func_02024244(CaptureLine *a) {
    if (a->mUnk_e1f8 == 15) {
        a->mUnk_4c9c = 10;
        func_02026444(a);
        func_02023590(a);
    }
}

void func_0202421c(CaptureLine *a) {
    if (a->mUnk_e1f8 == 11) {
        func_02026444(a);
        func_02023590(a);
    }
}

void func_02024114(CaptureLine *a) {
    if (a->mUnk_e1f8 == 9) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s32 v2 = a->mUnk_dd50.x - a->mUnk_4c84;
            s32 v1 = a->mUnk_dd50.y - a->mUnk_4c86;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x18000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x162, &w, a->mUnk_e078, 10, 0, 4);
            }
        }
        func_02026444(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_e078, 10);
}

void func_02023fc8(CaptureLine *a) {
    if (a->mUnk_e1f8 == 13) {
        s16 x = a->mUnk_4c84;
        s16 y = a->mUnk_4c86;
        s32 f = 0;
        if (a->mUnk_4c80 != 0) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                s32 v1 = a->mUnk_dd50.x - x;
                s32 v2 = a->mUnk_dd50.y - y;
                if (FX_Sqrt((v1 * v1 + v2 * v2) << 12) >= 0x10000) {
                    a->mUnk_dd50.x = x;
                    a->mUnk_dd50.y = y;
                    f = 1;
                }
            }
            if ((a->mUnk_e2bc & 0x3f) == 0) {
                f = 1;
            }
        }
        if (f) {
            Vec3 w;
            Vec3 v;
            Unk0206a318C u;
            v = func_02027570(a);
            w = v;
            func_0206f048(
                &u, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, 0x15e, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
        }
        func_02026444(a);
        func_02023590(a);
    }
    func_02023d78(a);
}

// non-matching: regs, sched: the element base +0xde00 and the s16 table base sit in r3 and r2 vs r1 and r3, and the two
// table loads are placed after the first store vs before it; 19 words differ
void func_02023d78(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 10; i++) {
        Vec3 w;
        Vec3 v;
        s32 x;
        s32 z;
        if (data_020f44bc->mUnk_6f2c) {
            *(Unk02040480A *) &v = *(Unk02040480A *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x19ec);
        } else {
            Vec3 t;
            t.z = 0;
            t.y = 0;
            t.x = 0;
            *(Unk02040480A *) &v = *(Unk02040480A *) &t;
        }
        x = v.x;
        z = v.z;
        if (a->mUnk_de78[i].mUnk_00 != 0) {
            a->mUnk_de78[i].mUnk_04--;
            if (a->mUnk_de78[i].mUnk_04 <= 0) {
                s32 v1;
                s32 v2;
                a->mUnk_de78[i].mUnk_04 = 6;
                v1 = a->mUnk_de78[i].mUnk_0e - a->mUnk_de78[i].mUnk_06;
                v2 = a->mUnk_de78[i].mUnk_10 - a->mUnk_de78[i].mUnk_08;
                if (v1 * v1 + v2 * v2 >= 0x900) {
                    Unk0206a318C u;
                    s32 v3 = FX_Atan2Idx(v1 << 12, v2 << 12);
                    s32 v4 = (u16) (v3 + func_020b2bb8(&data_020f44bc->mUnk_04, 0x4000)) >> 4;
                    a->mUnk_de78[i].mUnk_06 += (data_020df688[v4 * 2] << 8) >> 16;
                    a->mUnk_de78[i].mUnk_08 += (data_020df688[v4 * 2 + 1] << 8) >> 16;
                    func_020b1468(&w, x + ((a->mUnk_de78[i].mUnk_06 + 8) << 9), 0,
                                  z + ((a->mUnk_de78[i].mUnk_08 + 3) << 9));
                    func_0206f048(&u, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, 0x8d, 0, &w, 0, 0, 0xffff,
                                                    4, 0, 6));
                    if (func_0206efd8((Unk020655e0C *) &u)) {
                        func_0206eb08((Unk020655e0C *) &u, func_0206ea58((Unk020655e0C *) &u) >> 1);
                    }
                } else {
                    a->mUnk_de78[i].mUnk_00 = 0;
                }
            }
        }
    }
}

void func_02023c5c(CaptureLine *a, s32 b, s32 c) {
    s32 t = a->mUnk_4c78;
    s32 d = a->mUnk_4c14[t].mUnk_00;
    s32 h;
    s32 k = 0;
    s32 n = d >> 6;
    s32 i;
    s32 z = 0;
    s32 m;
    if (n == 0) {
        n = 1;
    }
    h = d >> 1;
    m = n + 2;
    for (i = 0; i <= n; i++) {
        s32 v;
        s16 x;
        s16 y;
        if (n <= 1) {
            v = (i == 0) ? z : h;
        } else {
            v = FX_DivS32(d * i, m);
        }
        x = a->mUnk_1014[t][v].mUnk_00_s;
        y = a->mUnk_1014[t][v].mUnk_02_s;
        for (; k < 10; k++) {
            if (a->mUnk_de78[k].mUnk_00 == 0) {
                a->mUnk_de78[k].mUnk_00 = 1;
                a->mUnk_de78[k].mUnk_04 = 1;
                a->mUnk_de78[k].mUnk_06 = b;
                a->mUnk_de78[k].mUnk_08 = c;
                a->mUnk_de78[k].mUnk_0a = b;
                a->mUnk_de78[k].mUnk_0c = c;
                a->mUnk_de78[k].mUnk_0e = x;
                a->mUnk_de78[k].mUnk_10 = y;
                break;
            }
        }
    }
}

struct Unk02023760A {
    s32 mUnk_00;
    s32 mUnk_04;
};

enum Unk02023760B { Unk02023760B_0 };

static inline Unk02023760A func_02023760_inline(UnkStruct_020f44bc_2 *a, Vec3 *b) {
    Unk02023760A c;
    Unk02023760B d = (Unk02023760B) (((b->z - a->mUnk_1a10.z - a->mUnk_19ec.z) >> 9) -
                                     ((b->y - a->mUnk_1a10.y - a->mUnk_19ec.y) >> 9));
    s32 e = (b->x - a->mUnk_1a10.x - a->mUnk_19ec.x) >> 9;
    c.mUnk_00 = e + 128;
    c.mUnk_04 = (s32) d + 96;
    return c;
}

static inline Unk02023760A func_02023760_inline2(UnkStruct_020f44bc_2 *a, Vec3 *b) {
    Unk02023760A c;
    if (a != 0) {
        c = func_02023760_inline(a, b);
    } else {
        c.mUnk_00 = 0;
        c.mUnk_00 = 0;
    }
    return c;
}

static inline void func_02023760_inline3(Unk020655e0C *a, Unk020655e0B *b) {
    a->mUnk_00 = b;
    if (b != 0) {
        a->mUnk_04 = b->mUnk_4c;
    } else {
        a->mUnk_04 = 0;
    }
}

void func_02023760(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Vec3 *v1;
        Vec3 v2;
        Vec3 v3;
        s32 r8;
        s32 r7;
        s32 r6;
        s32 r4;
        if (func_0206efd8(&a->mUnk_ddd8[i].mUnk_20) == 0) {
            continue;
        }
        v1 = func_0206ebb0(&a->mUnk_ddd8[i].mUnk_20);
        if (v1 == 0) {
            continue;
        }
        *(Unk02040480A *) &v2 = *(Unk02040480A *) v1;
        Unk02023760A k = func_02023760_inline2(data_020f44bc->mUnk_6f2c, &v2);
        r8 = a->mUnk_ddd8[i].mUnk_00;
        r7 = a->mUnk_ddd8[i].mUnk_04;
        r6 = a->mUnk_ddd8[i].mUnk_08;
        r4 = a->mUnk_ddd8[i].mUnk_14;
        v3.x = func_0206ea58(&a->mUnk_ddd8[i].mUnk_20);
        v3.y = func_0206e9e0(&a->mUnk_ddd8[i].mUnk_20);
        v3.z = func_0206e968(&a->mUnk_ddd8[i].mUnk_20);
        switch (r8) {
            case 0: {
                s32 m = (k.mUnk_00 < 0x80) ? -0x1922 : 0x1922;
                r7 = m + func_020b2bb8(&data_020f44bc->mUnk_04, 0x648);
                r6 = 0x1000;
                r8 = 1;
            }
            case 1: {
                s32 s;
                if (r7 >= 0) {
                    s = data_020df688[((((r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                } else {
                    s = -data_020df688[((((-r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                }
                s32 e = -(s << 9) >> 12;
                s32 f = -(data_020df688[((((r7 < 0 ? -r7 : r7) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 9) >> 12;
                v2.x += e;
                v2.z += f;
                v2.y += r6;
                r6 -= 0x100;
                if (v2.y <= 0) {
                    v2.y = 0;
                    if (a->mUnk_ddd8[i].mUnk_0c == 0) {
                        r6 = (-r6 * 0xb2f) >> 12;
                    } else {
                        r4 = 7;
                        r6 = 0x1000;
                        r8 = 2;
                    }
                }
                break;
            }
            case 2:
                r4--;
                if (r4 <= 0) {
                    r8 = 3;
                } else {
                    v3.x = (v3.x * 0x69) / 100;
                    v3.y = (v3.y * 0x4b) / 100;
                }
                break;
            case 3: {
                s32 t;
                v3.x = (v3.x * 0x5f) / 100;
                t = (v3.z * 0x32) / 100;
                if (t > v3.x) {
                    v3.x = t;
                }
                v3.y = (v3.y * 0x78) / 100;
                t = (v3.z * 0x96) / 100;
                if (t < v3.y) {
                    v3.y = t;
                }
                v2.y += r6;
                if (v2.y > 0x18000) {
                    s32 q = a->mUnk_ddd8[i].mUnk_0c;
                    if (q != 0) {
                        func_020273bc(a, q, a->mUnk_ddd8[i].mUnk_10, 0);
                        func_02007818(&a->mUnk_ddd8[i].mUnk_18);
                    }
                    func_0206b4ac((Unk0206b4ac *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0),
                                  (Unk0206b4acB *) &a->mUnk_ddd8[i].mUnk_20);
                    func_02023760_inline3(&a->mUnk_ddd8[i].mUnk_20, 0);
                }
                break;
            }
        }
        if (func_0206efd8(&a->mUnk_ddd8[i].mUnk_20)) {
            a->mUnk_ddd8[i].mUnk_00 = r8;
            a->mUnk_ddd8[i].mUnk_04 = r7;
            a->mUnk_ddd8[i].mUnk_08 = r6;
            a->mUnk_ddd8[i].mUnk_14 = r4;
            func_0206ec18(&a->mUnk_ddd8[i].mUnk_20, &v2);
            func_0206ead0(&a->mUnk_ddd8[i].mUnk_20, &v3);
        }
    }
}
