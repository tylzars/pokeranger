#include "itcm/code_01ffe2dc.h"
#include "main/code_020586a8.h"

#pragma thumb off

static inline s32 func_01ffe2dc_inline(s32 a, s32 b, s32 c, s32 d) {
    s32 e = a - b;
    s32 f = c - d;
    return (s32) (((s64) e * e + 0x800) >> 12) + (s32) (((s64) f * f + 0x800) >> 12);
}

// non-matching: size, frame: the loop registers r5, r6 vs r8, r9; the pair s, t in one stack slot vs two; 0x650 vs
// 0x654 bytes
extern "C" s32 func_01ffe2dc(Unk02058450E *a, s32 *b, s32 *c, s32 *d, s32 e) {
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 f;
    s32 s;
    s32 t;
    Unk02058450D u;

    f = b[0] << 6;
    g = b[1] << 6;
    h = g + (e << 6);
    i = g - (e << 6);
    j = f + (e << 6);
    l = f - (e << 6);
    r = (s32) (((s64) (e << 6) * (e << 6) + 0x800) >> 12);
    k = 0;
    for (n = c[1]; n <= c[3]; n++) {
        for (m = c[0]; m <= c[2]; m++) {
            o = (n + 1) << 18;
            p = n << 18;
            u = func_020586a8(a, m, n);
            s = u.mUnk_00;
            t = u.mUnk_04;
            if (s == 0 && t == 0) {
                continue;
            }
            q = m << 18;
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
