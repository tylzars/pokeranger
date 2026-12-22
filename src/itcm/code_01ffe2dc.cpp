#include "itcm/code_01ffe2dc.h"
#include "main/code_020586a8.h"

#pragma thumb off

static inline s32 func_01ffe2dc_inline(s32 a, s32 b, s32 c, s32 d) {
    s32 e = a - b;
    s32 f = c - d;
    return (s32) (((s64) e * e + 0x800) >> 12) + (s32) (((s64) f * f + 0x800) >> 12);
}

extern "C" s32 func_01ffe2dc(Unk02058450E *a, s32 *b, s32 *c, s32 *d, s32 e) {
    s32 h, i, j, l;
    s32 k, n, m, r, f, g;

    s32 x = e << 6;
    f = b[0] << 6;
    g = b[1] << 6;
    h = g + x;
    i = g - x;
    j = f + x;
    l = f - x;
    r = MUL_FIXED12_ROUNDED(x, x);
    k = 0;
    for (n = c[1]; n <= c[3]; n++) {
        for (m = c[0]; m <= c[2]; m++) {
            s32 p = n << 18;
            s32 o = (n + 1) << 18;
            Unk02058450D u = GetMaskedCellAttr(a, m, n);
            s32 s = u.mUnk_00;
            s32 t = u.mUnk_04;
            if (s == 0 && t == 0) {
                continue;
            }
            s32 q = (m * 64) << 12;
            {
                s32 w = (m + 1) << 18;
                if ((s & ~0xf00000) != 0) {
                    if (m == d[0] && n == d[1]) {
                        continue;
                    }
                    if (m == d[0]) {
                        if (n > d[1]) {
                            if (p < h) {
                                k |= 1;
                            }
                        } else if (n < d[1]) {
                            if (o > i) {
                                k |= 16;
                            }
                        }
                    } else if (n == d[1]) {
                        if (m > d[0]) {
                            if (q < j) {
                                k |= 4;
                            }
                        } else if (m < d[0]) {
                            if (w > l) {
                                k |= 64;
                            }
                        }
                    } else if (m > d[0]) {
                        if (n > d[1]) {
                            if (r > func_01ffe2dc_inline(q, f, p, g)) {
                                k |= 2;
                            }
                        } else if (n < d[1]) {
                            if (r > func_01ffe2dc_inline(q, f, o, g)) {
                                k |= 8;
                            }
                        }
                    } else if (m < d[0]) {
                        if (n > d[1]) {
                            if (r > func_01ffe2dc_inline(w, f, p, g)) {
                                k |= 128;
                            }
                        } else if (n < d[1]) {
                            if (r > func_01ffe2dc_inline(w, f, o, g)) {
                                k |= 32;
                            }
                        }
                    }
                } else {
                    if (s & 0x100000) {
                        if (p < g) {
                            if (q > f) {
                                if (r > func_01ffe2dc_inline(q, f, p, g)) {
                                    k |= 8;
                                }
                            } else if (w < f) {
                                if (r > func_01ffe2dc_inline(w, f, p, g)) {
                                    k |= 32;
                                }
                            } else if (p > i) {
                                k |= 16;
                            }
                        }
                    } else if (s & 0x200000) {
                        if (o > g) {
                            if (q > f) {
                                if (r > func_01ffe2dc_inline(q, f, o, g)) {
                                    k |= 2;
                                }
                            } else if (w < f) {
                                if (r > func_01ffe2dc_inline(w, f, o, g)) {
                                    k |= 128;
                                }
                            } else if (o < h) {
                                k |= 1;
                            }
                        }
                    }
                    if (s & 0x400000) {
                        if (q < f) {
                            if (p > g) {
                                if (r > func_01ffe2dc_inline(q, f, p, g)) {
                                    k |= 128;
                                }
                            } else if (o < g) {
                                if (r > func_01ffe2dc_inline(q, f, o, g)) {
                                    k |= 32;
                                }
                            } else if (q > l) {
                                k |= 64;
                            }
                        }
                    } else if (s & 0x800000) {
                        if (w > f) {
                            if (p > g) {
                                if (r > func_01ffe2dc_inline(w, f, p, g)) {
                                    k |= 2;
                                }
                            } else if (o < g) {
                                if (r > func_01ffe2dc_inline(w, f, o, g)) {
                                    k |= 8;
                                }
                            } else if (w < j) {
                                k |= 4;
                            }
                        }
                    }
                }
            }
            if (k == 255) {
                return k;
            }
        }
    }
    return k;
}
