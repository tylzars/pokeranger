#include "itcm/code_01ffc51c.h"
#include "main/code_02058450.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "itcm/code_01ffe218.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020586a8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "code_020c1734.h"

#pragma thumb off

static inline void func_01ffc51c_inline(Unk02058450E *a, s32 *x, s32 *z) {
    Unk02058450M *m = a->mUnk_44->mUnk_354;
    if (m != 0) {
        if (*x < 0) {
            *x = 0;
        } else if (*x > m->mUnk_04 - 1) {
            *x = m->mUnk_04 - 1;
        }
        if (*z < 0) {
            *z = 0;
        } else if (*z > m->mUnk_08 - 1) {
            *z = m->mUnk_08 - 1;
        }
    }
}

static inline Unk02058450D *func_01ffc51c_inline2(Unk02058450E *a, s32 x, s32 z) {
    Unk02003260C *p = a->mUnk_44;
    Unk02058450M *m = p->mUnk_354;
    if (m != 0 && x >= 0 && x < m->mUnk_04 && z >= 0 && z < m->mUnk_08) {
        u16 *w = m->mUnk_00 + m->mUnk_04 * z;
        u16 e = w[x];
        if ((e & 0x8000) > 0) {
            return p->mUnk_1ae8[e & 0x7fff].mUnk_0c;
        }
        return &m->mUnk_0c[e & 0xff];
    }
    return &p->mUnk_0c;
}

static inline Unk01ffc51cA func_01ffc51c_inline3(s32 f) {
    Unk01ffc51cA q;
    if (f & 1) {
        if (f & 4) {
            q.mUnk_00 = -2896;
            q.mUnk_04 = -2896;
        } else if (f & 0x40) {
            q.mUnk_00 = 2896;
            q.mUnk_04 = -2896;
        } else {
            q.mUnk_00 = 0;
            q.mUnk_04 = -4096;
        }
    } else if (f & 0x10) {
        if (f & 4) {
            q.mUnk_00 = -2896;
            q.mUnk_04 = 2896;
        } else if (f & 0x40) {
            q.mUnk_00 = 2896;
            q.mUnk_04 = 2896;
        } else {
            q.mUnk_00 = 0;
            q.mUnk_04 = 4096;
        }
    } else if (f & 4) {
        q.mUnk_00 = -4096;
        q.mUnk_04 = 0;
    } else if (f & 0x40) {
        q.mUnk_00 = 4096;
        q.mUnk_04 = 0;
    } else if (f & 2) {
        q.mUnk_00 = -2896;
        q.mUnk_04 = -2896;
    } else if (f & 0x80) {
        q.mUnk_00 = 2896;
        q.mUnk_04 = -2896;
    } else if (f & 8) {
        q.mUnk_00 = -2896;
        q.mUnk_04 = 2896;
    } else if (f & 0x20) {
        q.mUnk_00 = 2896;
        q.mUnk_04 = 2896;
    }
    return q;
}

static inline Unk01ffc51cA func_01ffc51c_inline4(const Unk01ffc51cA &a, const Unk01ffc51cA &b) {
    Unk01ffc51cA c = a;
    c.mUnk_00 += b.mUnk_00;
    c.mUnk_04 += b.mUnk_04;
    return c;
}

static inline Unk01ffc51cA func_01ffc51c_inline5(const Unk01ffc51cA &a, s32 b) {
    Unk01ffc51cA c = a;
    c.mUnk_00 = MUL_FIXED12_ROUNDED(c.mUnk_00, b);
    c.mUnk_04 = MUL_FIXED12_ROUNDED(c.mUnk_04, b);
    return c;
}

static inline s32 func_01ffc51c_inline6(const Unk02058450D &a) {
    return a.mUnk_00;
}

static inline void func_01ffc51c_inline7(s32 *h, s32 x, s32 z, s32 x2, s32 z2) {
    h[0] = x >> 12;
    h[1] = z >> 12;
    h[2] = x2 >> 12;
    h[3] = z2 >> 12;
}

static inline void func_01ffc51c_inline8(s32 *g, const Unk01ffc51cA &p) {
    g[0] = p.mUnk_00 >> 12;
    g[1] = p.mUnk_04 >> 12;
}

static inline s32 func_01ffc51c_inline9(s32 a) {
    a <<= 6;
    return a;
}

static inline void func_01ffc51c_inline10(Vec3 *a, Vec3 *b) {
    Vec3 c;
    c.x = b->x;
    c.y = b->y;
    c.z = b->z;
    func_020b141c(a, &c);
}

extern "C" s32 func_01ffc51c(void *param_0, Vec3 *b, Vec3 *c) {
    Unk02058450E *a = (Unk02058450E *) param_0;
    Vec3 u;
    Unk01ffc51cA d;
    Unk01ffc51cA w1;
    s32 g[2];
    Unk01ffc51cA n0;
    s32 S0, r, f, l, m, j, i, k, p, m0, m3, x9, l1, r7, i1, j1;
    s64 A, B;
    s32 s, x1, x0, z0, z1, r6;
    s32 x7, z7, x6, z6, n;
    s32 o, W;
    s32 x3, z3;
    s32 x8, z8, z9, u1, v1, t1, t2, l2, w2;
    Unk02058450D *p2;

    u.x = b->x;
    u.y = b->y;
    u.z = b->z;
    func_01ffc51c_inline10(&u, c);
    func_020b126c(&u);
    a->mUnk_14 = 0;
    a->mUnk_15 = 0;
    a->mUnk_3c = 0;
    a->mUnk_40 = 0;
    if (a->mUnk_00 != 0) {
        return 0;
    }
    r = a->mUnk_08;
    Vec3 w = a->mUnk_44->mUnk_19ec;
    s32 h[4];
    d.mUnk_00 = b->x - w.x;
    d.mUnk_04 = b->z - w.z;
    n0.mUnk_00 = c->x - w.x;
    n0.mUnk_04 = c->z - w.z;
    w1.mUnk_00 = c->x - b->x;
    w1.mUnk_04 = c->z - b->z;
    s32 x10 = d.mUnk_00;
    s32 z10 = d.mUnk_04;
    s32 x11 = d.mUnk_00;
    s32 z11 = d.mUnk_04;
    s32 t10 = a->mUnk_08 + 0x800;
    func_01ffc51c_inline8(g, d);
    x10 -= t10;
    z10 -= t10;
    x11 += t10;
    z11 += t10;
    func_01ffc51c_inline7(h, x10, z10, x11, z11);
    func_01ffc51c_inline(a, &h[0], &h[1]);
    func_01ffc51c_inline(a, &h[2], &h[3]);
    f = func_01ffe218(a, &d.mUnk_00, h, g);
    if (f == 0x1000) {
        a->mUnk_24 = a->mUnk_30 = a->mUnk_18 = *b;
        a->mUnk_14 = 1;
        a->mUnk_15 = 1;
        return 1;
    }
    if (f != 0) {
        w1 = func_01ffc51c_inline3(f);
        n0 = func_01ffc51c_inline4(d, func_01ffc51c_inline5(w1, a->mUnk_08));
    }
    if (w1.mUnk_00 == 0) {
        if (w1.mUnk_04 < 0) {
            o = 1;
        } else if (w1.mUnk_04 > 0) {
            o = 5;
        } else {
            o = 0;
        }
    } else if (w1.mUnk_00 < 0) {
        if (w1.mUnk_04 < 0) {
            o = 2;
        } else if (w1.mUnk_04 > 0) {
            o = 4;
        } else {
            o = 3;
        }
    } else if (w1.mUnk_00 > 0) {
        if (w1.mUnk_04 < 0) {
            o = 8;
        } else if (w1.mUnk_04 > 0) {
            o = 6;
        } else {
            o = 7;
        }
    }
    if (o == 0) {
        return 0;
    }
    s32 x5, z5, t0, r9, x4, z4;
    z5 = d.mUnk_04;
    x5 = d.mUnk_00;
    r9 = a->mUnk_08;
    if (x5 < n0.mUnk_00) {
        x4 = x5;
        x5 = n0.mUnk_00;
    } else {
        x4 = n0.mUnk_00;
    }
    if (z5 < n0.mUnk_04) {
        z4 = z5;
        z5 = n0.mUnk_04;
    } else {
        z4 = n0.mUnk_04;
    }
    t0 = r9 + 0x800;
    x4 -= t0;
    z4 -= t0;
    x5 += t0;
    z5 += t0;
    func_01ffc51c_inline7(h, x4, z4, x5, z5);
    func_01ffc51c_inline8(g, d);
    func_01ffc51c_inline(a, &h[0], &h[1]);
    func_01ffc51c_inline(a, &h[2], &h[3]);
    w1.mUnk_00 <<= 6;
    w1.mUnk_04 <<= 6;
    d.mUnk_00 <<= 6;
    d.mUnk_04 <<= 6;
    l = 0x18c0000;
    r6 = r << 6;
    r7 = (((s64) r6 * r6 + 0x800) >> 12);
    s = 0;
    B = w1.mUnk_04;
    A = w1.mUnk_00;
    {
        s32 V0;
        if (w1.mUnk_04 == 0) {
            S0 = 0;
        } else {
            S0 = func_020c1734(A, B);
        }
        if (w1.mUnk_00 == 0) {
            V0 = 0;
        } else {
            V0 = func_020c1734(B, w1.mUnk_00);
        }
        for (j = h[1]; j <= h[3]; j++) {
            i = h[0];
            z0 = j << 18;
            z1 = (j + 1) << 18;
            for (; i <= h[2]; i++) {
                Unk02058450D e = GetMaskedCellAttr(a, i, j);
                s32 t;
                if (e.mUnk_00 == 0 && e.mUnk_04 == 0) {
                    continue;
                }
                x0 = i << 18;
                x1 = (i + 1) << 18;
                p = 0;
                if ((func_01ffc51c_inline6(e) & ~0xf00000) != 0) {
                    if (i == g[0] && j == g[1]) {
                        continue;
                    }
                    if (o == 1) {
                        if (d.mUnk_04 < z1) {
                            continue;
                        }
                        if (d.mUnk_00 + r6 < x0) {
                            continue;
                        }
                        if (x1 < d.mUnk_00 - r6) {
                            continue;
                        }
                        if (d.mUnk_00 < x0) {
                            s32 s = x0 - d.mUnk_00;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 3;
                        } else if (x1 < d.mUnk_00) {
                            s32 s = d.mUnk_00 - x1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 5;
                        } else {
                            W = r6;
                            k = 4;
                        }
                        if (W > 0) {
                            p = z1 + W + 63;
                        } else if (W < 0) {
                            p = z1 + W - 63;
                        } else {
                            p = z1;
                        }
                        t = func_020c1734((z1 + W - d.mUnk_04) << 6, B);
                    } else if (o == 5) {
                        if (d.mUnk_04 > z0) {
                            continue;
                        }
                        if (d.mUnk_00 + r6 < x0) {
                            continue;
                        }
                        if (x1 < d.mUnk_00 - r6) {
                            continue;
                        }
                        if (d.mUnk_00 < x0) {
                            s32 s = x0 - d.mUnk_00;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 1;
                        } else if (x1 < d.mUnk_00) {
                            s32 s = d.mUnk_00 - x1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 7;
                        } else {
                            W = r6;
                            k = 8;
                        }
                        if (-W > 0) {
                            p = z0 - W + 63;
                        } else if (-W < 0) {
                            p = z0 - W - 63;
                        } else {
                            p = z0;
                        }
                        t = func_020c1734((z0 - W - d.mUnk_04) << 6, B);
                    } else if (o == 3) {
                        if (d.mUnk_00 < x1) {
                            continue;
                        }
                        if (d.mUnk_04 + r6 < z0) {
                            continue;
                        }
                        if (z1 < d.mUnk_04 - r6) {
                            continue;
                        }
                        if (d.mUnk_04 < z0) {
                            s32 s = z0 - d.mUnk_04;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 7;
                        } else if (z1 < d.mUnk_04) {
                            s32 s = d.mUnk_04 - z1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 5;
                        } else {
                            W = r6;
                            k = 6;
                        }
                        if (W > 0) {
                            p = x1 + W + 63;
                        } else if (W < 0) {
                            p = x1 + W - 63;
                        } else {
                            p = x1;
                        }
                        t = func_020c1734((x1 + W - d.mUnk_00) << 6, w1.mUnk_00);
                    } else if (o == 7) {
                        if (d.mUnk_00 > x0) {
                            continue;
                        }
                        if (d.mUnk_04 + r6 < z0) {
                            continue;
                        }
                        if (z1 < d.mUnk_04 - r6) {
                            continue;
                        }
                        if (d.mUnk_04 < z0) {
                            s32 s = z0 - d.mUnk_04;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 1;
                        } else if (z1 < d.mUnk_04) {
                            s32 s = d.mUnk_04 - z1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 3;
                        } else {
                            W = r6;
                            k = 2;
                        }
                        if (-W > 0) {
                            p = x0 - W + 63;
                        } else if (-W < 0) {
                            p = x0 - W - 63;
                        } else {
                            p = x0;
                        }
                        t = func_020c1734((x0 - W - d.mUnk_00) << 6, w1.mUnk_00);
                    } else if (o == 2) {
                        s32 a2 = z1 + func_01ffc51c_inline9(r);
                        x3 = d.mUnk_00 + (s32) (((s64) S0 * (a2 - d.mUnk_04) + 0x800) >> 12);
                        s32 b2 = x1 + func_01ffc51c_inline9(r);
                        z3 = d.mUnk_04 + (s32) (((s64) V0 * (b2 - d.mUnk_00) + 0x800) >> 12);
                        if (z3 < z1) {
                            if (z3 > z0) {
                                k = 6;
                                if (r6 > 0) {
                                    x1 = b2 + 63;
                                } else if (r6 < 0) {
                                    x1 = b2 - 63;
                                }
                                p = x1;
                                t = func_020c1734((b2 - d.mUnk_00) << 6, w1.mUnk_00);
                            } else {
                                if (func_01ffe930(x1, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 7;
                            }
                        } else if (x3 < x1) {
                            if (x3 > x0) {
                                p = a2;
                                k = 4;
                                t = func_020c1734((a2 - d.mUnk_04) << 6, B);
                            } else {
                                if (func_01ffe930(x0, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 3;
                            }
                        } else {
                            if (func_01ffe930(x1, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6, &t) ==
                                0) {
                                continue;
                            }
                            k = 5;
                        }
                    } else if (o == 8) {
                        s32 a2 = z1 + func_01ffc51c_inline9(r);
                        x3 = d.mUnk_00 + (s32) (((s64) S0 * (a2 - d.mUnk_04) + 0x800) >> 12);
                        s32 c2 = x0 - func_01ffc51c_inline9(r);
                        z3 = d.mUnk_04 + (s32) (((s64) V0 * (c2 - d.mUnk_00) + 0x800) >> 12);
                        if (z3 < z1) {
                            if (z3 > z0) {
                                k = 2;
                                p = c2;
                                t = func_020c1734((c2 - d.mUnk_00) << 6, w1.mUnk_00);
                            } else {
                                if (func_01ffe930(x0, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 1;
                            }
                        } else if (x3 > x0) {
                            if (x3 < x1) {
                                k = 4;
                                if (r6 > 0) {
                                    p = a2 + 63;
                                } else if (r6 < 0) {
                                    p = a2 - 63;
                                } else {
                                    p = z1;
                                }
                                t = func_020c1734((a2 - d.mUnk_04) << 6, B);
                            } else {
                                if (func_01ffe930(x1, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 5;
                            }
                        } else {
                            if (func_01ffe930(x0, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6, &t) ==
                                0) {
                                continue;
                            }
                            k = 3;
                        }
                    } else if (o == 4) {
                        s32 a2 = z0 - func_01ffc51c_inline9(r);
                        x3 = d.mUnk_00 + (s32) (((s64) S0 * (a2 - d.mUnk_04) + 0x800) >> 12);
                        s32 b2 = x1 + func_01ffc51c_inline9(r);
                        z3 = d.mUnk_04 + (s32) (((s64) V0 * (b2 - d.mUnk_00) + 0x800) >> 12);
                        if (z3 > z0) {
                            if (z3 < z1) {
                                k = 6;
                                if (r6 > 0) {
                                    x1 = b2 + 63;
                                } else if (r6 < 0) {
                                    x1 = b2 - 63;
                                }
                                p = x1;
                                t = func_020c1734((b2 - d.mUnk_00) << 6, w1.mUnk_00);
                            } else {
                                if (func_01ffe930(x1, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 5;
                            }
                        } else if (x3 < x1) {
                            if (x3 > x0) {
                                k = 8;
                                if (-r6 > 0) {
                                    p = a2 + 63;
                                } else if (-r6 < 0) {
                                    p = a2 - 63;
                                } else {
                                    p = z0;
                                }
                                t = func_020c1734((a2 - d.mUnk_04) << 6, B);
                            } else {
                                if (func_01ffe930(x0, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 1;
                            }
                        } else {
                            if (func_01ffe930(x1, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6, &t) ==
                                0) {
                                continue;
                            }
                            k = 7;
                        }
                    } else if (o == 6) {
                        s32 a2 = z0 - func_01ffc51c_inline9(r);
                        x3 = d.mUnk_00 + (s32) (((s64) S0 * (a2 - d.mUnk_04) + 0x800) >> 12);
                        s32 c2 = x0 - func_01ffc51c_inline9(r);
                        z3 = d.mUnk_04 + (s32) (((s64) V0 * (c2 - d.mUnk_00) + 0x800) >> 12);
                        if (z3 > z0) {
                            if (z3 < z1) {
                                k = 2;
                                if (-r6 > 0) {
                                    x0 = c2 + 63;
                                } else if (-r6 < 0) {
                                    x0 = c2 - 63;
                                }
                                p = x0;
                                t = func_020c1734((c2 - d.mUnk_00) << 6, w1.mUnk_00);
                            } else {
                                if (func_01ffe930(x0, z1, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 3;
                            }
                        } else if (x3 > x0) {
                            if (x3 < x1) {
                                k = 8;
                                if (-r6 > 0) {
                                    p = a2 + 63;
                                } else if (-r6 < 0) {
                                    p = a2 - 63;
                                } else {
                                    p = z0;
                                }
                                t = func_020c1734((a2 - d.mUnk_04) << 6, B);
                            } else {
                                if (func_01ffe930(x1, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6,
                                                  &t) == 0) {
                                    continue;
                                }
                                k = 7;
                            }
                        } else {
                            if (func_01ffe930(x0, z0, r6, d.mUnk_00, d.mUnk_04, n0.mUnk_00 << 6, n0.mUnk_04 << 6, &t) ==
                                0) {
                                continue;
                            }
                            k = 1;
                        }
                    }
                } else {
                    if ((func_01ffc51c_inline6(e) & 0x100000) != 0) {
                        continue;
                    }
                    if ((func_01ffc51c_inline6(e) & 0x200000) != 0) {
                        continue;
                    }
                    if ((func_01ffc51c_inline6(e) & 0x400000) != 0) {
                        continue;
                    }
                    if ((func_01ffc51c_inline6(e) & 0x800000) != 0) {
                        continue;
                    }
                }
                if (t < 0) {
                    continue;
                }
                if (t > 0x40000) {
                    continue;
                }
                if (l <= t) {
                    continue;
                }
                m = p;
                s = k;
                l = t;
                i1 = i;
                j1 = j;
            }
        }
    }
    if (s == 0 || l > 0x40000) {
        if (f == 0) {
            return 0;
        }
        Vec3 y1;
        y1.x = w.x + ((n0.mUnk_00 << 6) >> 6);
        y1.y = c->y;
        y1.z = w.z + ((n0.mUnk_04 << 6) >> 6);
        a->mUnk_24 = a->mUnk_18 = a->mUnk_30 = y1;
        i1 = y1.x >> 12;
        j1 = y1.z >> 12;
        p2 = func_01ffc51c_inline2(a, i1, j1);
        a->mUnk_3c = p2->mUnk_00;
        a->mUnk_40 = p2->mUnk_04;
        a->mUnk_14 = 1;
    } else {
        if ((o == 3 && s == 6) || (o == 7 && s == 2)) {
            n = m;
            m = d.mUnk_04;
        } else if ((o == 1 && s == 4) || (o == 5 && s == 8)) {
            n = d.mUnk_00;
        } else if (s == 2 || s == 6) {
            n = m;
            m = d.mUnk_04 + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
        } else if (s == 4 || s == 8) {
            n = d.mUnk_00 + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
        } else {
            n = d.mUnk_00 + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
            m = d.mUnk_04 + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
        }
        x6 = (n0.mUnk_00 << 6) - n;
        z6 = (n0.mUnk_04 << 6) - m;
        if (s == 2) {
            z7 = m;
            x8 = n - x6;
            z8 = z7 + z6;
            x7 = i1 << 18;
        } else if (s == 6) {
            z7 = m;
            x8 = n - x6;
            z8 = z7 + z6;
            x7 = (i1 + 1) << 18;
        } else if (s == 4) {
            x7 = n;
            x8 = n + x6;
            z8 = m - z6;
            z7 = (j1 + 1) << 18;
        } else if (s == 8) {
            x7 = n;
            x8 = n + x6;
            z8 = m - z6;
            z7 = j1 << 18;
        } else {
            if (s == 1) {
                m0 = i1;
                m3 = j1;
            } else if (s == 3) {
                m0 = i1;
                m3 = j1 + 1;
            } else if (s == 5) {
                m0 = i1 + 1;
                m3 = j1 + 1;
            } else if (s == 7) {
                m0 = i1 + 1;
                m3 = j1;
            }
            x7 = m0 << 18;
            z7 = m3 << 18;
            while (1) {
                x9 = n - x7;
                z9 = m - z7;
                l1 = FX_Sqrt((s32) (((s64) x9 * x9 + 0x800) >> 12) + (s32) (((s64) z9 * z9 + 0x800) >> 12));
                if (l1 > r6) {
                    break;
                }
                if (l == 0) {
                    break;
                }
                l -= 256;
                if (l < 0) {
                    l = 0;
                }
                n = d.mUnk_00 + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
                m = d.mUnk_04 + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
            }
            u1 = func_020c1734(x9 << 6, l1);
            v1 = func_020c1734(z9 << 6, l1);
            t1 = (s32) (((s64) x6 * u1 + 0x800) >> 12) >> 6;
            t2 = (s32) (((s64) z6 * v1 + 0x800) >> 12) >> 6;
            l2 = FX_Sqrt((s32) (((s64) t1 * t1 + 0x800) >> 12) + (s32) (((s64) t2 * t2 + 0x800) >> 12));
            if (l2 < 64) {
                x8 = n + x6;
                z8 = m + z6;
            } else {
                w2 = l2 << 1;
                x8 = n + x6 + ((s32) (((s64) u1 * w2 + 0x800) >> 12) >> 6);
                z8 = m + z6 + ((s32) (((s64) v1 * w2 + 0x800) >> 12) >> 6);
            }
        }
        a->mUnk_24.x = w.x + (x7 >> 6);
        a->mUnk_24.y = b->y;
        a->mUnk_24.z = w.z + (z7 >> 6);
        a->mUnk_18.x = w.x + (n >> 6);
        a->mUnk_18.y = b->y;
        a->mUnk_18.z = w.z + (m >> 6);
        a->mUnk_30.x = w.x + (x8 >> 6);
        a->mUnk_30.y = b->y;
        a->mUnk_30.z = w.z + (z8 >> 6);
        p2 = func_01ffc51c_inline2(a, i1, j1);
        a->mUnk_3c = p2->mUnk_00;
        a->mUnk_40 = p2->mUnk_04;
        a->mUnk_14 = 1;
    }
    return 1;
}
