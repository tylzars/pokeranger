#include "main/code_02015cb4.h"
#include "main/code_02003260.h"
#include "main/code_020077c8.h"
#include "main/code_0204fe90.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_02007bc4.h"
#include "main/code_020b1000.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "main/code_02040018.h"

#pragma thumb on

void func_02016efc(Unk02017a30 *a, s32 b) {
    for (u32 i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = b;
        }
    }
}

s32 func_02016ed4(Unk02017a30 *a) {
    u32 i = 0;
    u32 n = a->mUnk_20;
    for (; i < n; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            return a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
        }
    }
    return 0;
}

void func_02016ea4(Unk02017a30 *a) {
    s32 z = 0;
    s32 y = 0;
    for (u32 i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = y;
        } else if (a->mUnk_24[i].mUnk_00 == 1) {
            a->mUnk_24[i].mUnk_34.mUnk_30 = z;
        }
    }
}

// non-matching: frame, regs, sched: the spill words at +4 .. +0x14 hold the loop values in the order +0xc, +0x10, +4,
// +0x14, +8 vs +4, +8, +0xc, +0x10, +0x14; the loaded flag and the second loop's counters are in r1 / r2 / r4 vs r0 /
// r1 / r3; 66 words differ (first +0x4c)
void func_02016b30(Unk02017a30 *a) {
    Vec3 *v1;
    s32 n = func_02016740(a);
    s32 i = 0;
    s32 p0 = 0;
    s32 p1 = 0;
    s32 p2 = 0;
    for (; i < n; i++) {
        if (i < 3) {
            continue;
        }
        s32 r7 = a->mUnk_9f8 - i;
        if (r7 < 0) {
            r7 += 64;
        }
        s32 v = a->mUnk_1300[r7];
        if (v == ~p2) {
            continue;
        }
        u32 v3 = a->mUnk_a00[v].mUnk_08;
        u32 v4 = a->mUnk_a00[r7].mUnk_08;
        s32 v5 = a->mUnk_20;
        s32 j = p0;
        for (; j < v5; j++) {
            s32 t = p1;
            u32 v6;
            Unk02017a30C *v7 = a->mUnk_24[j].mUnk_14.mUnk_00;
            if (v7 != 0) {
                v6 = a->mUnk_24[j].mUnk_14.mUnk_04;
                if (v6 == v7->mUnk_08) {
                    t = 1;
                }
            }
            if (t != 0) {
                v6 = a->mUnk_24[j].mUnk_14.mUnk_04;
                if (v3 >= v6 - 1) {
                    if (v6 + 1 >= v4) {
                        break;
                    }
                }
            }
        }
        if (j != v5) {
            continue;
        }
        s32 d = v - r7 - 2;
        if (d < 0) {
            d += 64;
        }
        s32 r4 = v - 1;
        if (r4 < 0) {
            r4 += 64;
        }
        Vec3 v8;
        u8 v10[24];
        Vec3 t1;
        Vec3 t2;
        u32 v11[24];
        v8.z = 0;
        v8.y = 0;
        v8.x = 0;
        Unk02017a30C *g1 = &a->mUnk_a00[r7];
        v1 = &g1->mUnk_0c;
        t1 = *v1;
        func_020b1434(&v8, &t1);
        Unk02017a30C *g2 = &a->mUnk_a00[v];
        v1 = &g2->mUnk_0c;
        t2 = *v1;
        func_020b1434(&v8, &t2);
        v8.x >>= 1;
        v8.y >>= 1;
        v8.z >>= 1;
        a->mUnk_a00[r4].mUnk_0c.x = v8.x;
        a->mUnk_a00[r4].mUnk_0c.y = v8.y;
        a->mUnk_a00[r4].mUnk_0c.z = v8.z;
        a->mUnk_a00[r4].mUnk_20 = 0;
        a->mUnk_a00[r4].mUnk_20 |= 0x10;
        s32 m1 = ~0;
        a->mUnk_1300[r7] = m1;
        a->mUnk_1300[r4] = m1;
        for (; i < n; i++) {
            s32 x = a->mUnk_9f8 - i;
            if (x < 0) {
                x += 64;
            }
            s32 w = a->mUnk_1300[x];
            if (w == ~0) {
                continue;
            }
            u32 v9 = a->mUnk_a00[w].mUnk_08;
            if (v3 > v9) {
                if (v9 > v4) {
                    a->mUnk_1300[x] = m1;
                    continue;
                }
            }
            if (v9 <= v4) {
                w += d;
                if (w < 0) {
                    w += 64;
                } else if (w >= 64) {
                    w -= 64;
                }
                a->mUnk_1300[x] = w;
            }
        }
        for (s32 k = 0; k < v5; k++) {
            s32 t = 0;
            Unk02017a30C *v7 = a->mUnk_24[k].mUnk_14.mUnk_00;
            if (v7 != 0) {
                u32 v12 = a->mUnk_24[k].mUnk_14.mUnk_04;
                if (v12 == v7->mUnk_08) {
                    t = 1;
                }
            }
            v10[k] = t;
            v11[k] = a->mUnk_24[k].mUnk_14.mUnk_04;
        }
        s32 h = a->mUnk_9f8 - n;
        if (h < 0) {
            h += 64;
        }
        r4--;
        if (r4 < 0) {
            r4 += 64;
        }
        while (r7 != h) {
            a->mUnk_a00[r4].mUnk_08 = a->mUnk_a00[r7].mUnk_08;
            a->mUnk_a00[r4].mUnk_0c = a->mUnk_a00[r7].mUnk_0c;
            a->mUnk_a00[r4].mUnk_18 = a->mUnk_a00[r7].mUnk_18;
            a->mUnk_a00[r4].mUnk_1c = a->mUnk_a00[r7].mUnk_1c;
            a->mUnk_a00[r4].mUnk_0c = a->mUnk_a00[r7].mUnk_0c;
            a->mUnk_a00[r4].mUnk_20 = a->mUnk_a00[r7].mUnk_20;
            a->mUnk_1300[r4] = a->mUnk_1300[r7];
            r4--;
            if (r4 < 0) {
                r4 += 64;
            }
            r7--;
            if (r7 < 0) {
                r7 += 64;
            }
        }
        for (s32 k = 0; k < v5; k++) {
            if (v10[k] != 0) {
                if (v11[k] <= v4) {
                    for (s32 l = 0; l < n - d; l++) {
                        s32 x = a->mUnk_9f8 - l;
                        if (x < 0) {
                            x += 64;
                        }
                        if (v11[k] == a->mUnk_a00[x].mUnk_08) {
                            Unk02017a30C *g = &a->mUnk_a00[x];
                            a->mUnk_24[k].mUnk_14.mUnk_00 = g;
                            if (g != 0) {
                                a->mUnk_24[k].mUnk_14.mUnk_04 = a->mUnk_a00[x].mUnk_08;
                                a->mUnk_24[k].mUnk_14.mUnk_0c = a->mUnk_a00[x].mUnk_1c;
                                v1 = &g->mUnk_0c;
                                a->mUnk_24[k].mUnk_14.mUnk_10 = *v1;
                                a->mUnk_24[k].mUnk_14.mUnk_08 = 1;
                            }
                            break;
                        }
                    }
                }
            }
        }
        a->mUnk_9fa += d;
        if (a->mUnk_9fa >= 64) {
            a->mUnk_9fa -= 64;
        }
        break;
    }
}

static inline Unk02017a30C *func_02015d6c_inline(Unk02017a30 *a, s32 i) {
    if (i < 0) {
        i = 0;
    }
    if (i >= func_02016740(a)) {
        i = func_02016740(a) - 1;
    }
    s32 x = a->mUnk_9f8 - i;
    if (x < 0) {
        x += 64;
    }
    return &a->mUnk_a00[x];
}

static inline Vec3 *func_0201676c_inline(Unk02017a30C *n1) {
    return (Vec3 *) (&n1->mUnk_0c);
}

void func_0201676c(Unk02017a30 *a, Vec3 *b, s32 c, s32 d, u8 e) {
    Vec3 v1;
    Vec3 v3;
    Vec3 v5;
    Vec3 v2;
    Vec3 v4;
    Vec3 v6;
    Vec3 *v7;
    s32 r6 = 0;
    s32 n = func_02016740(a);
    s32 v8;
    s32 f;
    s32 h;
    Unk02017a30C *i;
    s32 j;
    if (n == 0) {
        v8 = r6;
        a->mUnk_9fa = v8;
        a->mUnk_9f8 = a->mUnk_9fa;
    } else {
        Unk02017a30C *n7 = func_02015d6c_inline(a, 0);
        Vec3 *q7 = &n7->mUnk_0c;
        v1 = *q7;
        v2 = *b;
        func_020b141c(&v1, &v2);
        v8 = VEC_Mag(&v1);
        if (v8 < 0x200) {
            return;
        }
        if (n7->mUnk_20 & 2 && c) {
            return;
        }
        if (n == 1) {
            r6 = 1;
        } else {
            Unk02017a30C *n1 = func_02015d6c_inline(a, 1);
            u8 f1 = n1->mUnk_20;
            u8 f7 = n7->mUnk_20;
            if ((f7 & 2) != 0 != ((f1 & 2) != 0) || (f7 & 4) != 0 != ((f1 & 4) != 0) ||
                (f7 & 8) != 0 != ((f1 & 8) != 0) || n7->mUnk_18 >= 0x2000) {
                r6 = 1;
            } else {
                v3 = *func_0201676c_inline(n1);
                v4 = *b;
                func_020b141c(&v3, &v4);
                v8 = VEC_Mag(&v3);
                r6 = 0;
            }
        }
    }
    if (r6 != 0) {
        a->mUnk_9f8++;
        if (a->mUnk_9f8 == 64) {
            a->mUnk_9f8 = 0;
        }
        if (a->mUnk_9fa == a->mUnk_9f8) {
            a->mUnk_9fa++;
            if (a->mUnk_9fa == 64) {
                a->mUnk_9fa = 0;
            }
        }
        a->mUnk_9fc++;
    }
    Unk02017a30C *g = &a->mUnk_a00[a->mUnk_9f8];
    g->mUnk_08 = a->mUnk_9fc;
    g->mUnk_18 = 0;
    g->mUnk_1c = 0;
    g->mUnk_0c = *b;
    g->mUnk_20 = 1;
    if (c) {
        g->mUnk_20 |= 2;
    }
    if (d) {
        g->mUnk_20 |= 4;
    }
    if (e) {
        g->mUnk_20 |= 8;
    }
    g->mUnk_18 = v8;
    s32 m1 = ~0;
    a->mUnk_1300[a->mUnk_9f8] = m1;
    func_02016b30(a);
    s32 v9 = 0;
    s32 v10 = -1;
    s32 v11 = 0x2000;
    s32 v12 = func_02016740(a);
    s32 z = 0;
    for (s32 k = 0; k < v12; k++) {
        s32 r7 = a->mUnk_9f8 - k;
        if (r7 < 0) {
            r7 += 64;
        }
        a->mUnk_a00[r7].mUnk_1c = v9;
        v9 += a->mUnk_a00[r7].mUnk_18;
        if (k > 3) {
            if (a->mUnk_1300[r7] == ~z) {
                u8 v14 = g->mUnk_20;
                u8 v13 = a->mUnk_a00[r7].mUnk_20;
                j = (v14 & 2) ? (1) : (z);
                if (((v13 & 2) ? (1) : (z)) == j) {
                    h = (v14 & 4) ? (1) : (z);
                    if (((v13 & 4) ? (1) : (z)) == h) {
                        f = (v14 & 8) ? (1) : (z);
                        if (((v13 & 8) ? (1) : (z)) == f) {
                            i = (Unk02017a30C *) (&a->mUnk_a00[r7]);
                            v7 = &i->mUnk_0c;
                            v5 = *v7;
                            v6 = *b;
                            func_020b141c(&v5, &v6);
                            s32 m = func_020b126c(&v5);
                            if (v11 > m) {
                                v11 = m;
                                v10 = r7;
                            }
                        }
                    }
                }
            }
        }
    }

    a->mUnk_1300[v10] = a->mUnk_9f8;
}

s32 func_02016740(Unk02017a30 *a) {
    s32 h = a->mUnk_9f8;
    if (h == -1) {
        return 0;
    }
    if (h < a->mUnk_9fa) {
        return h - a->mUnk_9fa + 65;
    }
    return h - a->mUnk_9fa + 1;
}

void func_0201665c(Unk02017a30 *a) {
    s32 i = 0;
    a->mUnk_9ec = a->mUnk_9f0 = a->mUnk_9f4 = 0;
    a->mUnk_9e4 = 0;
    a->mUnk_9e8 = 0;
    a->mUnk_9f8 = -1;
    a->mUnk_9fa = 0;
    a->mUnk_9fc = 0;
    Unk02017a30C *v1 = &a->mUnk_a00[63];
    s32 z = 0;
    for (; i < 64; i++) {
        Unk02017a30C *n = &a->mUnk_a00[i];
        if (n) {
            n->mUnk_00 = i > 0 ? &a->mUnk_a00[i - 1] : v1;
            n->mUnk_04 = i < 63 ? &a->mUnk_a00[i + 1] : &a->mUnk_a00[0];
            n->mUnk_08 = z;
            n->mUnk_18 = z;
            n->mUnk_1c = z;
            n->mUnk_20 = z;
        }
        a->mUnk_1300[i] = ~0;
    }
    s32 v2 = a->mUnk_20;
    s32 z2;
    s32 j = z2 = 0;
    for (; j < v2; j++) {
        a->mUnk_24[j].mUnk_14.mUnk_00 = 0;
        a->mUnk_24[j].mUnk_14.mUnk_08 = z2;
        a->mUnk_24[j].mUnk_14.mUnk_0c = z2;
        a->mUnk_24[j].mUnk_14.mUnk_10.x = a->mUnk_24[j].mUnk_14.mUnk_10.y = a->mUnk_24[j].mUnk_14.mUnk_10.z = z2;
    }
}

// non-matching: size, frame: param b copied to r7 and the product b * t in r3 vs param b stored at [sp,#0] and the
// product in r7; the call result kept in a stack word vs in r7; 0x3bc bytes vs 0x3b0 bytes, 202 words differ (first
// +0x4)
s32 func_020162ac(Unk02017a30 *a, s32 b, Vec3 *c, u8 d, u8 e, u8 f) {
    Vec3 *v1;
    s32 t = a->mUnk_1c;
    s32 r7 = b * t;
    if (b == 255) {
        s32 u = a->mUnk_20 * a->mUnk_1c;
        s32 n = func_02016740(a);
        if (n < 2) {
            v1 = &a->mUnk_04;
            *c = *v1;
            return 1;
        }
        s32 i = 1;
        for (; i < n; i++) {
            Unk02017a30C *p = func_02015d6c_inline(a, i - 1);
            Unk02017a30C *q = func_02015d6c_inline(a, i);
            if (q->mUnk_1c > u) {
                s32 r = func_020c1734(u - p->mUnk_1c, q->mUnk_1c - p->mUnk_1c);
                if (r <= 0) {
                    v1 = &p->mUnk_0c;
                    *c = *v1;
                } else if (r >= 0x1000) {
                    v1 = &q->mUnk_0c;
                    *c = *v1;
                } else {
                    Vec3 w;
                    w = q->mUnk_0c;
                    Vec3 z1;
                    z1 = p->mUnk_0c;
                    func_020b141c(&w, &z1);
                    func_020b12fc(&w, r);
                    Vec3 z2;
                    z2 = p->mUnk_0c;
                    func_020b1434(&w, &z2);
                    *c = w;
                }
                break;
            }
        }
        if (i == n) {
            v1 = &func_02015d6c_inline(a, n - 1)->mUnk_0c;
            *c = *v1;
        }
        return 1;
    }
    a->mUnk_24[b].mUnk_30 = e;
    s32 v2 = 0;
    Unk02017a30C *n = a->mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        if (a->mUnk_24[b].mUnk_14.mUnk_04 == n->mUnk_08) {
            v2 = 1;
        }
    }
    if (v2 != 0) {
        Unk02017a30C *m = n->mUnk_04;
        s32 l = n->mUnk_1c;
        if (l > 0) {
            if (e != 0) {
                if (n->mUnk_20 & 2) {
                    v1 = &n->mUnk_0c;
                    *c = *v1;
                    return 1;
                }
                if (m->mUnk_20 & 4) {
                    v1 = &n->mUnk_0c;
                    *c = *v1;
                    return 1;
                }
            }
            s32 k = m->mUnk_1c;
            if (k < r7 && r7 <= l) {
                r7 = func_020c1734(r7 - k, l - k);
                if (r7 <= 0) {
                    v1 = &m->mUnk_0c;
                    *c = *v1;
                } else if (r7 >= 0x1000) {
                    v1 = &n->mUnk_0c;
                    *c = *v1;
                } else {
                    Vec3 w;
                    w = n->mUnk_0c;
                    Vec3 z1;
                    z1 = m->mUnk_0c;
                    func_020b141c(&w, &z1);
                    func_020b12fc(&w, r7);
                    Vec3 z2;
                    z2 = m->mUnk_0c;
                    func_020b1434(&w, &z2);
                    *c = w;
                }
                if (f != 0 && b > 0) {
                    Vec3 u;
                    u = m->mUnk_0c;
                    Vec3 v;
                    v = n->mUnk_0c;
                    func_020b141c(&u, &v);
                    if (func_020b126c(&u) > 0) {
                        func_020b12cc(&u);
                        u.x = MUL_FIXED12_ROUNDED(u.x, 0x1000);
                        u.z = MUL_FIXED12_ROUNDED(u.z, 0x1000);
                        b &= 1;
                        if (b != 0) {
                            c->x -= u.z;
                            c->z += u.x;
                        } else {
                            c->x += u.z;
                            c->z -= u.x;
                        }
                    }
                }
                return 1;
            }
        }
        v1 = &n->mUnk_0c;
        *c = *v1;
        return 1;
    }
    if (a->mUnk_24[b].mUnk_14.mUnk_08 != 0) {
        v1 = &a->mUnk_24[b].mUnk_14.mUnk_10;
        *c = *v1;
    } else {
        void *h = (u8 *) a + 0x28 + b * 0x68;
        if (func_02007818(h)) {
            *c = *func_020077c8((Unk02003260G *) h);
        } else {
            v1 = &a->mUnk_04;
            *c = *v1;
        }
    }
    return 1;
}

s32 func_02016298(Unk02017a30 *a, s32 b, Vec3 *c) {
    return func_020162ac(a, b, c, 0, 1, 1);
}

s32 func_02016284(Unk02017a30 *a, s32 b, Vec3 *c) {
    return func_020162ac(a, b, c, 0, 0, 1);
}

s32 func_02016270(Unk02017a30 *a, s32 b, Vec3 *c) {
    return func_020162ac(a, b, c, 0, 1, 0);
}

s32 func_0201625c(Unk02017a30 *a, s32 b, Vec3 *c) {
    return func_020162ac(a, b, c, 0, 0, 0);
}

s32 func_020161f4(Unk02017a30 *a, s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    Unk02017a30C *n = a->mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = a->mUnk_24[b].mUnk_14.mUnk_04;
        if (v1 == n->mUnk_08) {
            t = 1;
        }
    }
    if (t != 0) {
        while (n->mUnk_1c > 0) {
            u8 f = n->mUnk_20;
            if (f & 2) {
                return 0;
            }
            if (f & 4) {
                return 0;
            }
            if (f & 8) {
                return 0;
            }
            n = n->mUnk_04;
        }
    }
    return 1;
}

s32 func_02016144(Unk02017a30 *a, s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    s32 q = b * 0x68;
    Unk02017a30C *n = a->mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = a->mUnk_24[b].mUnk_14.mUnk_04;
        if (v1 == n->mUnk_08) {
            t = 1;
        }
    }
    if (t != 0) {
        if ((n->mUnk_20 & 2) != 0 || (n->mUnk_04->mUnk_20 & 4) != 0) {
            s32 r = 0;
            for (; n->mUnk_1c > 0;) {
                n = n->mUnk_04;
                u8 f = n->mUnk_20;
                if ((f & 2) == 0 && (f & 4) == 0) {
                    r = 1;
                    Unk02003260A **h = (Unk02003260A **) ((u8 *) a + 0x28 + q);
                    Unk02003260A *o = func_02007818(h) ? *h : 0;
                    if (o != 0) {
                        if (o->vfunc_94(&n->mUnk_0c, o->mUnk_3ec)) {
                            r = 0;
                        }
                    }
                    break;
                }
            }
            return r;
        }
        return 0;
    }
    return 0;
}

Vec3 func_020160c0(Unk02017a30 *a, s32 b) {
    if (b == 255) {
        return a->mUnk_04;
    }
    if (func_02016144(a, b)) {
        Unk02017a30C *m = a->mUnk_24[b].mUnk_14.mUnk_00->mUnk_04;
        u8 f;
        while (((f = m->mUnk_20) & 2) || (f & 4)) {
            if (m->mUnk_1c == 0) {
                return m->mUnk_0c;
            }
            m = m->mUnk_04;
        }
        return m->mUnk_0c;
    }
    Vec3 v;
    func_02016270(a, b, &v);
    return v;
}

void func_02016048(Unk02017a30 *a, s32 b) {
    if (b == 255) {
        return;
    }
    s32 t = 0;
    Unk02017a30C *n = a->mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = a->mUnk_24[b].mUnk_14.mUnk_04;
        if (v1 == n->mUnk_08) {
            t = 1;
        }
    }
    if (t != 0) {
        Unk02017a30C *m = n->mUnk_04;
        while ((m->mUnk_20 & 2) || (m->mUnk_20 & 4)) {
            if (m->mUnk_1c == 0) {
                break;
            }
            m = m->mUnk_04;
        }
        a->mUnk_24[b].mUnk_14.mUnk_00 = m;
        if (m != 0) {
            a->mUnk_24[b].mUnk_14.mUnk_04 = m->mUnk_08;
            a->mUnk_24[b].mUnk_14.mUnk_0c = m->mUnk_1c;
            Vec3 *p = &m->mUnk_0c;
            a->mUnk_24[b].mUnk_14.mUnk_10 = *p;
            a->mUnk_24[b].mUnk_14.mUnk_08 = 1;
        }
    }
}

void func_02015d6c(Unk02017a30 *a) {
    Vec3 v1, v2, v3, v4;
    s32 n = func_02016740(a);
    u32 i;
    s32 k;
    s32 d1;
    u8 *v6;
    if (n < 2) {
        return;
    }
    s32 v7 = 1;
    enum Unk02015d6cA { Unk02015d6cA_0 };
    Unk02015d6cA t5 = (Unk02015d6cA) func_02015d6c_inline(a, n - 1);
    Unk02017a30C *v5 = (Unk02017a30C *) t5;
    for (i = 1; i < a->mUnk_20; i++) {
        Unk02017a30B *e = &a->mUnk_24[i];
        if (func_02007818(&e->mUnk_04)) {
            k = i * a->mUnk_1c;
            s32 v8 = 0;
            Unk02017a30C *v9 = e->mUnk_14.mUnk_00;
            if (v9 != 0) {
                u32 v10 = e->mUnk_14.mUnk_04;
                if (v10 == v9->mUnk_08) {
                    v8 = v7;
                }
            }
            if (v8 != 0) {
                Unk02017a30C *m = v9->mUnk_04;
                if (v9->mUnk_1c != 0) {
                    Vec3 *p = func_020077c8((Unk02003260G *) &e->mUnk_04);
                    Vec3 *q = &v9->mUnk_0c;
                    v1 = *q;
                    v2 = *p;
                    func_020b141c(&v1, &v2);
                    d1 = func_020b126c(&v1);
                    q = &m->mUnk_0c;
                    v3 = *q;
                    func_020b144c(&v1, &v3);
                    v4 = *p;
                    func_020b141c(&v1, &v4);
                    s32 d2 = func_020b126c(&v1);
                    s32 r2 = e->mUnk_00 == 1 ? v7 : 0;
                    v6 = &v9->mUnk_20;
                    s32 v11 = *v6 & 2;
                    if (v11 != 0 && d1 > d2) {
                        e->mUnk_14.mUnk_00 = m;
                        if (m != 0) {
                            e->mUnk_14.mUnk_04 = m->mUnk_08;
                            e->mUnk_14.mUnk_0c = m->mUnk_1c;
                            q = &m->mUnk_0c;
                            e->mUnk_14.mUnk_10 = *q;
                            e->mUnk_14.mUnk_08 = v7;
                        }
                    } else if (m->mUnk_1c >= k) {
                        if (e->mUnk_30 == 0 || (v11 == 0 && (m->mUnk_20 & 4) == 0)) {
                            if (r2 != 0 || d1 < 0x2000) {
                                e->mUnk_14.mUnk_00 = m;
                                if (m != 0) {
                                    e->mUnk_14.mUnk_04 = m->mUnk_08;
                                    e->mUnk_14.mUnk_0c = m->mUnk_1c;
                                    q = &m->mUnk_0c;
                                    e->mUnk_14.mUnk_10 = *q;
                                    e->mUnk_14.mUnk_08 = v7;
                                }
                            }
                        }
                    }
                }
            } else if (e->mUnk_32 != 0) {
                Unk02017a30C *h = func_02015d6c_inline(a, 0);
                e->mUnk_14.mUnk_00 = h;
                if (h != 0) {
                    e->mUnk_14.mUnk_04 = h->mUnk_08;
                    e->mUnk_14.mUnk_0c = h->mUnk_1c;
                    Vec3 *q = &h->mUnk_0c;
                    e->mUnk_14.mUnk_10 = *q;
                    e->mUnk_14.mUnk_08 = v7;
                }
                e->mUnk_32 = 0;
            } else {
                if (e->mUnk_14.mUnk_08 != 0) {
                    k = e->mUnk_14.mUnk_0c;
                }
                e->mUnk_14.mUnk_00 = v5;
                if (v5 != 0) {
                    e->mUnk_14.mUnk_04 = v5->mUnk_08;
                    e->mUnk_14.mUnk_0c = v5->mUnk_1c;
                    Vec3 *q = &v5->mUnk_0c;
                    e->mUnk_14.mUnk_10 = *q;
                    e->mUnk_14.mUnk_08 = v7;
                }
                for (s32 j = v7; j < n; j++) {
                    Unk02017a30C *h = func_02015d6c_inline(a, j);
                    if (h->mUnk_1c > k) {
                        e->mUnk_14.mUnk_00 = h;
                        if (h != 0) {
                            e->mUnk_14.mUnk_04 = h->mUnk_08;
                            e->mUnk_14.mUnk_0c = h->mUnk_1c;
                            Vec3 *q = &h->mUnk_0c;
                            e->mUnk_14.mUnk_10 = *q;
                            e->mUnk_14.mUnk_08 = v7;
                        }
                        break;
                    }
                }
            }
        } else {
            e->mUnk_14.mUnk_00 = 0;
            e->mUnk_14.mUnk_08 = 0;
            e->mUnk_14.mUnk_0c = 0;
            e->mUnk_14.mUnk_10.x = e->mUnk_14.mUnk_10.y = e->mUnk_14.mUnk_10.z = 0;
        }
    }
}

void func_02015cb4(Unk02017a30 *a) {
    if (a->mUnk_9e8 < 40) {
        a->mUnk_1c = 0x3000;
        return;
    }
    s32 v1 = 0;
    s32 v2 = 0;
    Unk02003260A *z = 0;
    for (u32 i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 1) {
            Unk02003260A *o =
                func_02007818((u8 *) &a->mUnk_24[i] + 4) ? (Unk02003260A *) a->mUnk_24[i].mUnk_04.mUnk_00 : z;
            if (o) {
                Unk02040018E *p = o->mUnk_2f8;
                if (p) {
                    s32 q = o->mUnk_3ec + 8;
                    s32 w = -q;
                    if (func_0204fe90((Unk0204fe90 *) p, o->vfunc_130(), w, w) == 0) {
                        v1 = i;
                        v2 = q;
                    }
                }
            }
        }
    }
    if (v1 != 0) {
        a->mUnk_1c = (0xc000 - v2) / v1;
        if (a->mUnk_1c > 0x3000) {
            a->mUnk_1c = 0x3000;
        }
    }
}
