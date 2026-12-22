#include "main/code_02055b20.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_02053f70.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"

#pragma thumb off

s32 func_02055d08(Unk02055b20B *a, s32 b, s32 c) {
    s32 r = 0;
    s32 i;
    s32 j;
    if (a->mUnk_30 == 0) {
        return 0;
    }
    a->mUnk_38++;
    a->mUnk_3c--;
    if (a->mUnk_3c < 0) {
        for (i = 0; i < 100 && a->mUnk_3c < 0; i++) {
            switch (a->mUnk_34->mUnk_00) {
                case 1:
                    a->mUnk_3c = a->mUnk_34->mUnk_04w - 1;
                    a->mUnk_34++;
                    break;

                case 2:
                    a->mUnk_3c = 1;
                    break;

                case 3:
                    a->mUnk_34 += a->mUnk_34->mUnk_04w;
                    break;

                case 5: {
                    Unk02055b20A *q = a->mUnk_34;
                    u16 *p = a->mUnk_20 + q->mUnk_02 * 16 + q->mUnk_03;
                    s32 n = q->mUnk_04 - q->mUnk_03;
                    u16 *e = p + n;
                    u16 t = *e;
                    while (e > p) {
                        *e = e[-1];
                        e--;
                    }

                    *p = t;
                    a->mUnk_34++;
                    r = 1;
                    break;
                }

                case 6: {
                    Unk02055b20A *q = a->mUnk_34;
                    u16 *p = a->mUnk_20 + q->mUnk_02 * 16 + q->mUnk_03;
                    s32 n = q->mUnk_04 - q->mUnk_03;
                    u16 *e = p + n;
                    u16 t = *p;
                    while (p < e) {
                        *p = p[1];
                        p++;
                    }

                    *e = t;
                    a->mUnk_34++;
                    r = 1;
                    break;
                }

                case 7:
                    if (b != -1) {
                        Unk02055b20A *q = a->mUnk_34;
                        u16 v1 = q->mUnk_02h;
                        u16 v2 = q->mUnk_04h;
                        u16 v3 = q->mUnk_06h;
                        s32 e = v1 & 15;
                        s32 g = v2 & 15;
                        s32 h = v2 >> 4;
                        s32 k = v3 & 15;
                        s32 l = v3 >> 4;
                        s32 m = e;
                        s32 f = v1 >> 4;
                        s32 n;
                        u32 o;
                        s32 v;
                        s32 w;
                        s32 x;
                        s32 u;
                        u8 *y;
                        if (e > g) {
                            m = g;
                            g = e;
                        }
                        if (f > h) {
                            s32 z = f;
                            f = h;
                            h = z;
                        }
                        n = a->mUnk_18;
                        f -= a->mUnk_1a;
                        g -= n;
                        m -= n;
                        x = a->mUnk_2e * (g - m + 1);
                        h -= a->mUnk_1a;
                        o = h - f + 1;
                        v = a->mUnk_1c - n + 1;
                        for (u = 0; u < o; u++) {
                            w = a->mUnk_2e * (k + (l + u << 4));
                            y = a->mUnk_28 + w;
                            MI_CpuCopy8(a->mUnk_08 + a->mUnk_2e * (v * (f + u) + m), y, x);
                            DC_FlushRange(y, x);
                            if (b == 2) {
                                func_020b6674(data_020f5008, 64, (s32) y, c + w, x);
                            } else if (b == 3) {
                                func_020b6674(data_020f5008, 65, (s32) y, c + w, x);
                            }
                        }
                    }
                    a->mUnk_34++;
                    r = 4;
                    break;

                case 8:
                    if (b != -1) {
                        Unk02055b20A *q;
                        u16 v1;
                        u16 v2;
                        u32 k;
                        u32 w;
                        u16 v3;
                        u16 v4;
                        s32 e;
                        s32 m;
                        s32 f;
                        s32 g;
                        s32 h;
                        u32 v;
                        u32 u;
                        u32 o;
                        u16 *y;
                        u16 *z;
                        q = a->mUnk_34;
                        v3 = q->mUnk_06h;
                        v1 = q->mUnk_02h;
                        e = v1 & 15;
                        m = e;
                        v2 = q->mUnk_04h;
                        g = v2 & 15;
                        f = v1 >> 4;
                        v4 = q[1].mUnk_00;
                        h = v2 >> 4;
                        if (e > g) {
                            m = g;
                            g = e;
                        }
                        if (f > h) {
                            s32 t = f;
                            f = h;
                            h = t;
                        }
                        v = g - m + 1;
                        o = h - f + 1;
                        for (u = 0; u < o; u++) {
                            k = f + u;
                            k = m + (k << 4);
                            j = a->mUnk_2c * (v4 + u);
                            y = a->mUnk_24 + j;
                            y += v3;
                            z = y;
                            for (w = 0; w < v; w++, z++) {
                                *z = k + w;
                            }

                            DC_FlushRange(y, v);
                        }
                    }
                    a->mUnk_34 += 2;
                    r = 2;
                    break;
            }
        }

        return r;
    }
    return 0;
}

Unk02096248D func_02055b20(s32 a, s32 b, u32 c) {
    Unk02096248D t = data_020ddaf4;
    Unk02055b20A **p = (Unk02055b20A **) a;
    s32 i;
    Unk02055b20A *q;
    if (p != 0) {
        for (i = 1; (q = p[i]) != 0; i++) {
            while (q != 0) {
                switch (q->mUnk_00) {
                    case 1:
                        q++;
                        break;
                    case 2:
                        q = 0;
                        break;
                    case 3:
                        q = 0;
                        break;
                    case 5: {
                        u16 x = q->mUnk_03 + (q->mUnk_02 << 4);
                        u16 y = q->mUnk_04 - q->mUnk_03 + x;
                        if (t.mUnk_00 == -1) {
                            t.mUnk_00 = x;
                            t.mUnk_02 = y;
                        } else {
                            if (t.mUnk_00 > x) {
                                t.mUnk_00 = x;
                            }
                            if (t.mUnk_02 < y) {
                                t.mUnk_02 = y;
                            }
                        }
                        q++;
                        break;
                    }
                    case 6: {
                        u16 x = q->mUnk_03 + (q->mUnk_02 << 4);
                        u16 y = q->mUnk_04 - q->mUnk_03 + x;
                        if (t.mUnk_00 == -1) {
                            t.mUnk_00 = x;
                            t.mUnk_02 = y;
                        } else {
                            if (t.mUnk_00 > x) {
                                t.mUnk_00 = x;
                            }
                            if (t.mUnk_02 < y) {
                                t.mUnk_02 = y;
                            }
                        }
                        q++;
                        break;
                    }
                    case 7: {
                        u16 x = q->mUnk_02h;
                        u16 y = q->mUnk_04h;
                        s32 e = x & 15;
                        s32 f = x >> 4;
                        s32 g = y & 15;
                        s32 h = y >> 4;
                        if (t.mUnk_0c[0] == -1) {
                            t.mUnk_0c[0] = e;
                            t.mUnk_0c[1] = f;
                            t.mUnk_0c[2] = g;
                            t.mUnk_0c[3] = h;
                        } else {
                            if (t.mUnk_0c[0] > e) {
                                t.mUnk_0c[0] = e;
                            }
                            if (t.mUnk_0c[1] > f) {
                                t.mUnk_0c[1] = f;
                            }
                            if (t.mUnk_0c[2] < g) {
                                t.mUnk_0c[2] = g;
                            }
                            if (t.mUnk_0c[3] < h) {
                                t.mUnk_0c[3] = h;
                            }
                        }
                        q++;
                        break;
                    }
                    case 8:
                        q += 2;
                        break;
                }
            }
        }
    }
    return t;
}
