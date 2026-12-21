#include "code_020bfaf0.h"
#include "code_020c0380.h"
#include "code_020c6d70.h"
#include "cpu_copy_fill_2.h"
#include "code_020c6fb0.h"

static inline s16 func_020bfaf0_inline(Unk020c07bcB *p, u32 n) {
    s32 d;
    s32 e;
    s32 f;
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

// non-matching: size, frame: sub sp #108 vs #124; 0x8 bytes smaller; 271 words differ (first +0x20)
void func_020bfaf0(LoadCommand *a) {
    NNSSndStrmPlayer *b;
    u32 n;
    u32 v;
    s32 i;
    s32 j;
    u32 q;
    u32 r;
    u32 l;
    u32 k;
    u32 m;
    u32 t;
    u32 z;
    u32 w;
    u32 x;
    u8 *p;
    u32 s;
    u8 *h;
    u8 *c;
    Unk020c07bcB *u;

    b = a->mPlayer;
    if (b->mUnk_10c_5) {
        if (b->mFinishCounter != 0 && b->mFinishCounter > 0) {
            b->mFinishCounter--;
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
        r = b->mUnk_158 - q * b->mUnk_d8;
        if (q < b->mUnk_d0 - 1) {
            k = b->mUnk_d4;
            l = b->mUnk_d8;
        } else {
            k = b->mUnk_dc;
            l = b->mUnk_e0;
        }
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
        t = m;
        w = r;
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
                if (r == 0) {
                    x += 4;
                }
                w = r >> 1;
                if (r != 0) {
                    w += 4;
                }
                t = t << 1;
                break;
        }
        s = b->mUnk_cc + b->mUnk_be * (q * b->mUnk_d4) + w;
        j = 0;
        if (a->mUnk_10 > 0) {
            u = &b->mUnk_f4[0];
            do {
                p = (u8 *) a->mUnk_14[j] + v;
                if (j >= b->mUnk_be) {
                    if (b->mUnk_10c_6) {
                        MI_CpuFill8(p, 0, t);
                    } else {
                        MI_CpuCopy8((u8 *) a->mUnk_14[0] + v, p, t);
                    }
                } else {
                    if (b->mUnk_bc == 2) {
                        func_020c6ea4(&data_020f5ac4);
                        h = data_020f5ab4;
                    } else {
                        h = p;
                    }
                    if (b->mUnk_164(b, h, x, s + j * k) != x) {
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
                        c = data_020f5ab4;
                        if (r == 0) {
                            c = c + 4;
                            u->mUnk_00 = *(s16 *) data_020f5ab4;
                            *(u16 *) &u->mUnk_02 = *(u16 *) (data_020f5ab4 + 2);
                        }
                        i = r;
                        if (r & 1) {
                            *(s16 *) p = func_020bfaf0_inline(u, *c >> 4);
                            p += 2;
                            i++;
                            c++;
                        }
                        while ((u32) i < ((r + m) & ~1)) {
                            *(s16 *) p = func_020bfaf0_inline(u, *c & 15);
                            ((s16 *) p)[1] = func_020bfaf0_inline(u, *c >> 4);
                            i += 2;
                            p += 4;
                            c++;
                        }
                        if ((u32) i < r + m) {
                            *(s16 *) p = func_020bfaf0_inline(u, *c & 15);
                        }
                        func_020c6e34(&data_020f5ac4);
                    }
                }
                u++;
                j++;
            } while (j < a->mUnk_10);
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
        b->mUnk_130(a->mUnk_0c, a->mUnk_10, a->mUnk_14, a->mUnk_2c, b->mUnk_134, b->mUnk_bc != 0);
    }
    for (i = 0; i < a->mUnk_10; i++) {
        DC_FlushRange(a->mUnk_14[i], a->mUnk_2c);
    }
    if (a->mUnk_0c == 0) {
        b->mPrepareFlag = 1;
    }
}
