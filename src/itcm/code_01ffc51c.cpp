#include "itcm/code_01ffc51c.h"
#include "main/code_02058450.h"
#include "main/code_02003260.h"
#include "main/code_0204fc00.h"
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

// non-matching: size, frame: sub sp #420 vs #500; 0x1c70 vs 0x1cfc; no ldm and stm at +0xa8 vs ldm and stm at +0xa8;
// ldr at +0x90 vs ldr at +0x98
extern "C" s32 func_01ffc51c(void *param_0, Vec3 *b, Vec3 *c) {
    Unk02058450E *a = (Unk02058450E *) param_0;
    Vec3 u, v, w;
    s32 d[4];
    s32 g[2];
    s32 h[4];
    s32 q[2], k0[2], k1[2], k2[2], k3[2], k4[2];
    s32 f, r, r6, y0, n1, n2, t, o, s, l, i, j, k, p, W, m, n, i1, j1;
    s32 x2, z2, x3, z3, a2, b2, c2;
    s32 x6, z6, z7, x7, x8, z8, m0, m3, x9, z9, l1, u1, v1, t1, t2, l2, w2;
    s32 x4, x5, z4, z5;
    s64 A, B, S, V, D1, D2;
    Unk02058450D e;
    Unk02058450D *p2;

    u.x = b->x;
    u.y = b->y;
    u.z = b->z;
    v.x = c->x;
    v.y = c->y;
    v.z = c->z;
    func_020b141c(&u, &v);
    func_020b126c(&u);
    a->mUnk_14 = 0;
    a->mUnk_15 = 0;
    a->mUnk_3c = 0;
    a->mUnk_40 = 0;
    if (a->mUnk_00 != 0) {
        return 0;
    }
    r = a->mUnk_08;
    w = a->mUnk_44->mUnk_19ec;
    y0 = w.z;
    d[0] = b->x - w.x;
    d[1] = b->z - y0;
    n1 = c->x - w.x;
    n2 = c->z - y0;
    d[2] = c->x - b->x;
    d[3] = c->z - b->z;
    g[0] = d[0] >> 12;
    t = r + 0x800;
    h[2] = (d[0] + t) >> 12;
    h[0] = (d[0] - t) >> 12;
    h[1] = (d[1] - t) >> 12;
    g[1] = d[1] >> 12;
    h[3] = (d[1] + t) >> 12;
    func_01ffc51c_inline(a, &h[0], &h[1]);
    func_01ffc51c_inline(a, &h[2], &h[3]);
    f = func_01ffe218(a, d, h, g);
    if (f == 0x1000) {
        a->mUnk_18 = *b;
        a->mUnk_30 = a->mUnk_18;
        a->mUnk_24 = a->mUnk_30;
        a->mUnk_14 = 1;
        a->mUnk_15 = 1;
        return 1;
    }
    if (f != 0) {
        if ((f & 1) != 0) {
            if ((f & 4) != 0) {
                q[0] = -2896;
                q[1] = -2896;
            } else if ((f & 0x40) != 0) {
                q[0] = 2896;
                q[1] = -2896;
            } else {
                q[1] = -4096;
                q[0] = 0;
            }
        } else if ((f & 0x10) != 0) {
            if ((f & 4) != 0) {
                q[1] = 2896;
                q[0] = -2896;
            } else if ((f & 0x40) != 0) {
                q[0] = 2896;
                q[1] = 2896;
            } else {
                q[0] = 0;
                q[1] = 4096;
            }
        } else if ((f & 4) != 0) {
            q[0] = -4096;
            q[1] = 0;
        } else if ((f & 0x40) != 0) {
            q[0] = 4096;
            q[1] = 0;
        } else if ((f & 2) != 0) {
            q[0] = -2896;
            q[1] = -2896;
        } else if ((f & 0x80) != 0) {
            q[0] = 2896;
            q[1] = -2896;
        } else if ((f & 8) != 0) {
            q[1] = 2896;
            q[0] = -2896;
        } else if ((f & 0x20) != 0) {
            q[0] = 2896;
            q[1] = 2896;
        }
        k0[0] = q[0];
        k0[1] = q[1];
        d[2] = q[0];
        d[3] = q[1];
        k1[0] = q[0];
        k1[1] = q[1];
        k1[0] = (((s64) q[0] * a->mUnk_08 + 0x800) >> 12);
        k1[1] = (((s64) q[1] * a->mUnk_08 + 0x800) >> 12);
        k2[0] = k1[0];
        k2[1] = k1[1];
        k3[0] = d[0];
        k3[1] = d[1];
        n1 = d[0] + k1[0];
        n2 = d[1] + k1[1];
        k3[0] = n1;
        k3[1] = n2;
        k4[0] = n1;
        k4[1] = n2;
    }
    if (d[2] == 0) {
        if (d[3] < 0) {
            o = 1;
        } else if (d[3] > 0) {
            o = 5;
        } else {
            o = 0;
        }
    } else if (d[2] < 0) {
        if (d[3] < 0) {
            o = 2;
        } else if (d[3] > 0) {
            o = 4;
        } else {
            o = 3;
        }
    } else if (d[2] > 0) {
        if (d[3] < 0) {
            o = 8;
        } else if (d[3] > 0) {
            o = 6;
        } else {
            o = 7;
        }
    }
    if (o == 0) {
        return 0;
    }
    t = a->mUnk_08 + 0x800;
    if (d[0] < n1) {
        x4 = d[0];
        x5 = n1;
    } else {
        x4 = n1;
        x5 = d[0];
    }
    if (d[1] < n2) {
        z4 = d[1];
        z5 = n2;
    } else {
        z4 = n2;
        z5 = d[1];
    }
    h[1] = (z4 - t) >> 12;
    h[0] = (x4 - t) >> 12;
    h[2] = (x5 + t) >> 12;
    h[3] = (z5 + t) >> 12;
    g[0] = d[0] >> 12;
    g[1] = d[1] >> 12;
    func_01ffc51c_inline(a, &h[0], &h[1]);
    func_01ffc51c_inline(a, &h[2], &h[3]);
    A = d[2] << 6;
    B = d[3] << 6;
    d[2] = A;
    d[3] = B;
    d[0] = d[0] << 6;
    d[1] = d[1] << 6;
    l = 0x18c0000;
    r6 = a->mUnk_08 << 6;
    s = 0;
    {
        s32 r7 = (((s64) r6 * r6 + 0x800) >> 12);
        if (B == 0) {
            S = 0;
        } else {
            S = func_020c1734(A, B);
        }
        if (d[2] == 0) {
            V = 0;
        } else {
            V = func_020c1734(B, d[2]);
        }
        x2 = n1 << 6;
        z2 = n2 << 6;
        for (j = h[1]; j <= h[3]; j++) {
            s32 z0 = j << 18;
            s32 z1 = (j + 1) << 18;
            for (i = h[0]; i <= h[2]; i++) {
                s32 x0, x1;
                e = func_020586a8(a, i, j);
                if (e.mUnk_00 == 0 && e.mUnk_04 == 0) {
                    continue;
                }
                x0 = i << 18;
                x1 = (i + 1) << 18;
                p = 0;
                if ((e.mUnk_00 & ~0xf00000) == 0) {
                    if ((e.mUnk_00 & 0x100000) != 0) {
                        continue;
                    }
                    if ((e.mUnk_00 & 0x200000) != 0) {
                        continue;
                    }
                    if ((e.mUnk_00 & 0x400000) != 0) {
                        continue;
                    }
                    if ((e.mUnk_00 & 0x800000) != 0) {
                        continue;
                    }
                } else {
                    if (i == g[0] && j == g[1]) {
                        continue;
                    }
                    if (o == 1) {
                        if (d[1] < z1) {
                            continue;
                        }
                        if (d[0] + r6 < x0) {
                            continue;
                        }
                        if (x1 < d[0] - r6) {
                            continue;
                        }
                        if (d[0] < x0) {
                            s32 s = x0 - d[0];
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 3;
                        } else if (x1 < d[0]) {
                            s32 s = d[0] - x1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 5;
                        } else {
                            k = 4;
                            W = r6;
                        }
                        if (W > 0) {
                            p = z1 + W + 63;
                        } else if (W < 0) {
                            p = z1 + W - 63;
                        } else {
                            p = z1;
                        }
                        t = func_020c1734((z1 + W - d[1]) << 6, B);
                    } else if (o == 5) {
                        if (d[1] > z0) {
                            continue;
                        }
                        if (d[0] + r6 < x0) {
                            continue;
                        }
                        if (x1 < d[0] - r6) {
                            continue;
                        }
                        if (d[0] < x0) {
                            s32 s = x0 - d[0];
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 1;
                        } else if (x1 < d[0]) {
                            s32 s = d[0] - x1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 7;
                        } else {
                            k = 8;
                            W = r6;
                        }
                        if (-W > 0) {
                            p = z0 - W + 63;
                        } else if (-W < 0) {
                            p = z0 - W - 63;
                        } else {
                            p = z0;
                        }
                        t = func_020c1734((z0 - W - d[1]) << 6, B);
                    } else if (o == 3) {
                        if (d[0] < x1) {
                            continue;
                        }
                        if (d[1] + r6 < z0) {
                            continue;
                        }
                        if (z1 < d[1] - r6) {
                            continue;
                        }
                        if (d[1] < z0) {
                            s32 s = z0 - d[1];
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 7;
                        } else if (z1 < d[1]) {
                            s32 s = d[1] - z1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 5;
                        } else {
                            k = 6;
                            W = r6;
                        }
                        if (W > 0) {
                            p = x1 + W + 63;
                        } else if (W < 0) {
                            p = x1 + W - 63;
                        } else {
                            p = x1;
                        }
                        t = func_020c1734((x1 + W - d[0]) << 6, d[2]);
                    } else if (o == 7) {
                        if (d[0] > x0) {
                            continue;
                        }
                        if (d[1] + r6 < z0) {
                            continue;
                        }
                        if (z1 < d[1] - r6) {
                            continue;
                        }
                        if (d[1] < z0) {
                            s32 s = z0 - d[1];
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 1;
                        } else if (z1 < d[1]) {
                            s32 s = d[1] - z1;
                            W = FX_Sqrt(r7 - (s32) (((s64) s * s + 0x800) >> 12));
                            if (W == 0) {
                                continue;
                            }
                            k = 3;
                        } else {
                            k = 2;
                            W = r6;
                        }
                        if (-W > 0) {
                            p = x0 - W + 63;
                        } else if (-W < 0) {
                            p = x0 - W - 63;
                        } else {
                            p = x0;
                        }
                        t = func_020c1734((x0 - W - d[0]) << 6, d[2]);
                    } else if (o == 2) {
                        a2 = z1 + a->mUnk_08 * 64;
                        D1 = a2 - d[1];
                        b2 = x1 + a->mUnk_08 * 64;
                        D2 = b2 - d[0];
                        x3 = d[0] + (s32) ((S * D1 + 0x800) >> 12);
                        z3 = d[1] + (s32) ((V * D2 + 0x800) >> 12);
                        if (z3 < z1) {
                            if (z3 > z0) {
                                k = 6;
                                if (r6 > 0) {
                                    x1 = b2 + 63;
                                } else if (r6 < 0) {
                                    x1 = b2 - 63;
                                }
                                p = x1;
                                t = func_020c1734(D2 << 6, d[2]);
                            } else {
                                if (func_01ffe930(x1, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
                                    continue;
                                }
                                k = 7;
                            }
                        } else if (x3 < x1) {
                            if (x3 > x0) {
                                p = a2;
                                k = 4;
                                t = func_020c1734(D1 << 6, B);
                            } else {
                                if (func_01ffe930(x0, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
                                    continue;
                                }
                                k = 3;
                            }
                        } else {
                            if (func_01ffe930(x1, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
                                continue;
                            }
                            k = 5;
                        }
                    } else if (o == 8) {
                        a2 = z1 + a->mUnk_08 * 64;
                        D1 = a2 - d[1];
                        c2 = x0 - a->mUnk_08 * 64;
                        D2 = c2 - d[0];
                        x3 = d[0] + (s32) ((S * D1 + 0x800) >> 12);
                        z3 = d[1] + (s32) ((V * D2 + 0x800) >> 12);
                        if (z3 < z1) {
                            if (z3 > z0) {
                                k = 2;
                                p = c2;
                                t = func_020c1734(D2 << 6, d[2]);
                            } else {
                                if (func_01ffe930(x0, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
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
                                t = func_020c1734(D1 << 6, B);
                            } else {
                                if (func_01ffe930(x1, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
                                    continue;
                                }
                                k = 5;
                            }
                        } else {
                            if (func_01ffe930(x0, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
                                continue;
                            }
                            k = 3;
                        }
                    } else if (o == 4) {
                        a2 = z0 - a->mUnk_08 * 64;
                        D1 = a2 - d[1];
                        b2 = x1 + a->mUnk_08 * 64;
                        D2 = b2 - d[0];
                        x3 = d[0] + (s32) ((S * D1 + 0x800) >> 12);
                        z3 = d[1] + (s32) ((V * D2 + 0x800) >> 12);
                        if (z3 > z0) {
                            if (z3 < z1) {
                                k = 6;
                                if (r6 > 0) {
                                    x1 = b2 + 63;
                                } else if (r6 < 0) {
                                    x1 = b2 - 63;
                                }
                                p = x1;
                                t = func_020c1734(D2 << 6, d[2]);
                            } else {
                                if (func_01ffe930(x1, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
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
                                t = func_020c1734(D1 << 6, B);
                            } else {
                                if (func_01ffe930(x0, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
                                    continue;
                                }
                                k = 1;
                            }
                        } else {
                            if (func_01ffe930(x1, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
                                continue;
                            }
                            k = 7;
                        }
                    } else if (o == 6) {
                        a2 = z0 - a->mUnk_08 * 64;
                        D1 = a2 - d[1];
                        c2 = x0 - a->mUnk_08 * 64;
                        D2 = c2 - d[0];
                        x3 = d[0] + (s32) ((S * D1 + 0x800) >> 12);
                        z3 = d[1] + (s32) ((V * D2 + 0x800) >> 12);
                        if (z3 > z0) {
                            if (z3 < z1) {
                                k = 2;
                                if (-r6 > 0) {
                                    x0 = c2 + 63;
                                } else if (-r6 < 0) {
                                    x0 = c2 - 63;
                                }
                                p = x0;
                                t = func_020c1734(D2 << 6, d[2]);
                            } else {
                                if (func_01ffe930(x0, z1, r6, d[0], d[1], x2, z2, &t) == 0) {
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
                                t = func_020c1734(D1 << 6, B);
                            } else {
                                if (func_01ffe930(x1, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
                                    continue;
                                }
                                k = 7;
                            }
                        } else {
                            if (func_01ffe930(x0, z0, r6, d[0], d[1], x2, z2, &t) == 0) {
                                continue;
                            }
                            k = 1;
                        }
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
        a->mUnk_30.x = w.x + (x2 >> 6);
        a->mUnk_30.y = c->y;
        a->mUnk_30.z = y0 + (z2 >> 6);
        a->mUnk_18 = a->mUnk_30;
        a->mUnk_24 = a->mUnk_18;
        p2 = func_01ffc51c_inline2(a, a->mUnk_30.x >> 12, a->mUnk_30.z >> 12);
        a->mUnk_3c = p2->mUnk_00;
        a->mUnk_40 = p2->mUnk_04;
        a->mUnk_14 = 1;
        return 1;
    }
    if ((o == 3 && s == 6) || (o == 7 && s == 2)) {
        n = m;
        m = d[1];
    } else if ((o == 1 && s == 4) || (o == 5 && s == 8)) {
        n = d[0];
    } else if (s == 2 || s == 6) {
        n = m;
        m = d[1] + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
    } else if (s == 4 || s == 8) {
        n = d[0] + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
    } else {
        n = d[0] + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
        m = d[1] + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
    }
    x6 = x2 - n;
    z6 = z2 - m;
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
            n = d[0] + (((s32) ((A * l + 0x800) >> 12) >> 6) & ~63);
            m = d[1] + (((s32) ((B * l + 0x800) >> 12) >> 6) & ~63);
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
    a->mUnk_24.z = y0 + (z7 >> 6);
    a->mUnk_18.x = w.x + (n >> 6);
    a->mUnk_18.y = b->y;
    a->mUnk_18.z = y0 + (m >> 6);
    a->mUnk_30.x = w.x + (x8 >> 6);
    a->mUnk_30.y = b->y;
    a->mUnk_30.z = y0 + (z8 >> 6);
    p2 = func_01ffc51c_inline2(a, i1, j1);
    a->mUnk_3c = p2->mUnk_00;
    a->mUnk_40 = p2->mUnk_04;
    a->mUnk_14 = 1;
    return 1;
}
