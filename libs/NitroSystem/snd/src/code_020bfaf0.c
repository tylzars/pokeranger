#include "code_020bfaf0.h"
#include "code_020c0380.h"
#include "code_020c6d70.h"
#include "cpu_copy_fill_2.h"
#include "code_020c6fb0.h"

static const s8 data_020df5c4[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};

static const s16 data_020df5d4[89] = {
    7,    8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
    31,   34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
    130,  143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
    544,  598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
    2272, 2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

static inline s16 func_020bfaf0_inline(Unk020c07bcB *p, u32 n) {
    s32 f;
    s32 d;
    s32 e;
    s32 g;

    d = p->mUnk_00;
    e = p->mUnk_02;
    f = data_020df5d4[e];
    g = f >> 3;
    if (n & 4) {
        g += f;
    }
    if (n & 2) {
        g += f >> 1;
    }
    if (n & 1) {
        g += f >> 2;
    }
    if (n & 8) {
        d -= g;
        if (d < -0x8000) {
            d = -0x8000;
        }
    } else {
        d += g;
        if (d > 0x7fff) {
            d = 0x7fff;
        }
    }
    e += data_020df5c4[n];
    if (e < 0) {
        e = 0;
    } else if (e > 88) {
        e = 88;
    }
    p->mUnk_00 = d;
    p->mUnk_02 = e;
    return d;
}

void func_020bfaf0(LoadCommand *a) {
    NNSSndStrmPlayer *b;
    u32 z;
    u32 v;
    u32 n;
    u32 k;
    u32 r;
    u32 s;
    u32 m;
    u32 t;
    u32 x;
    s32 i;
    u32 q;
    u32 l;
    u32 w;

    b = a->mPlayer;
    if (b->mUnk_10c_5) {
        if (b->mFinishCounter > 0) {
            (*(u32 *) &b->mFinishCounter)--;
        }
    }
    n = a->mUnk_2c;
    v = 0;
    while (n != 0) {
        if (b->mUnk_10c_5) {
            for (i = 0; i < a->mUnk_10; i++) {
                MI_CpuFill8((u8 *) a->mUnk_14[i] + v, 0, n);
            }
            break;
        }
        q = b->mUnk_158 / b->mUnk_d8;
        if (q < b->mUnk_d0 - 1) {
            k = b->mUnk_d4;
            l = b->mUnk_d8;
        } else {
            k = b->mUnk_dc;
            l = b->mUnk_e0;
        }
        r = b->mUnk_158 - q * b->mUnk_d8;
        m = n;
        if (b->mUnk_bc != 0) {
            m = n >> 1;
        }
        if (b->mUnk_10c_4) {
            if (r == 0) {
                b->mUnk_10c_4 = 0;
            } else {
                m = r;
                r = 0;
            }
        }
        z = 0;
        if (r + m >= l) {
            m = l - r;
            if (q >= b->mUnk_d0 - 1) {
                if (b->mUnk_bd != 0) {
                    z = 1;
                } else {
                    b->mUnk_10c_5 = 1;
                }
            }
        }
        w = r;
        t = m;
        switch (b->mUnk_bc) {
            case 0:
                x = m;
                break;
            case 1:
                w = r << 1;
                t = m << 1;
                x = t;
                break;
            case 2:
                x = ((r + m + 1) >> 1) - (r >> 1);
                w = r >> 1;
                if (r == 0) {
                    x += 4;
                } else {
                    w += 4;
                }
                t = t << 1;
                break;
        }
        s = b->mUnk_be * (q * b->mUnk_d4) + w;
        s += b->mUnk_cc;
        for (i = 0; i < a->mUnk_10; i++) {
            u8 *h = (u8 *) a->mUnk_14[i] + v;
            s16 *p = (s16 *) h;
            Unk020c07bcB *u = &b->mUnk_f4[i];
            if (i < b->mUnk_be) {
                u32 y;
                if (b->mUnk_bc == 2) {
                    func_020c6ea4(&data_020f5ac4);
                    h = data_020f5ab4;
                }
                y = b->mUnk_164(b, h, x, s + i * k);
                if (y != x) {
                    t = 0;
                    m = 0;
                    z = 0;
                    b->mUnk_10c_5 = 1;
                    if (b->mUnk_bc == 2) {
                        func_020c6e34(&data_020f5ac4);
                    }
                    break;
                }
                if (b->mUnk_bc == 2) {
                    u32 o = r + m;
                    u8 *e = data_020f5ab4;
                    u8 *c = e;
                    u32 j;
                    if (r == 0) {
                        c = e + 4;
                        *u = *(Unk020c07bcB *) e;
                    }
                    j = r;
                    if (r & 1) {
                        *p = func_020bfaf0_inline(u, (*c >> 4) & 15);
                        p++;
                        j++;
                        c++;
                    }
                    o &= ~1;
                    while (j < o) {
                        *p++ = func_020bfaf0_inline(u, *c & 15);
                        j++;
                        *p++ = func_020bfaf0_inline(u, (*c >> 4) & 15);
                        j++;
                        c++;
                    }
                    if (j < r + m) {
                        *p = func_020bfaf0_inline(u, *c & 15);
                    }
                    func_020c6e34(&data_020f5ac4);
                }
            } else if (b->mUnk_10c_6) {
                MI_CpuFill8(h, 0, t);
            } else {
                MI_CpuCopy8((u8 *) a->mUnk_14[0] + v, h, t);
            }
        }
        if (b->mUnk_10c_4) {
            b->mUnk_10c_4 = 0;
        } else {
            if (z != 0) {
                b->mUnk_158 = b->mUnk_c4;
            } else {
                b->mUnk_158 = b->mUnk_158 + m;
            }
            v = v + t;
            n = n - t;
            if (b->mUnk_10c_5) {
                if (b->mUnk_138 != 0) {
                    func_020c0380(b);
                }
            }
        }
    }
    if (b->mUnk_130 != 0) {
        b->mUnk_130(a->mUnk_0c, a->mUnk_10, a->mUnk_14, a->mUnk_2c, b->mUnk_bc == 0 ? Unk020bfaf0A_0 : Unk020bfaf0A_1,
                    b->mUnk_134);
    }
    for (i = 0; i < a->mUnk_10; i++) {
        DC_FlushRange(a->mUnk_14[i], a->mUnk_2c);
    }
    if (a->mUnk_0c == 0) {
        b->mPrepareFlag = 1;
    }
}
