#include "code_020d5fb0.h"
#include "double_digits_math_functions.h"

extern const u8 data_020f14e4[];
extern const u8 data_020f1514[];
extern const u8 data_020f153c[];
extern const u8 data_020f1554[];
extern const u8 data_020f1564[];
extern const u8 data_020f156c[];
extern const u8 data_020f1574[];
extern const u8 data_020f157c[];
extern const u8 data_020f1584[];
extern const u8 data_020f1588[];
extern const u8 data_020f158c[];
extern const u8 data_020f1590[];
extern const u8 data_020f1594[];
extern const u8 data_020f1598[];
extern const u8 data_020f159c[];
extern const u8 data_020f15a0[];
extern const u8 data_020f15a4[];
extern const u8 data_020f15a8[];
extern const u8 data_020f15ac[];
extern const u8 data_020f15b0[];
extern const u8 data_020f15b4[];

// non-matching: size: the byte pointer is r3, not r2; the loop reloads the byte once less per pass; mov r0, #32 sits
// before the loop, not after it; 4 bytes smaller
u32 func_020d69b8(u32 x, ...) {
    u8 *p;
    u32 n;

    if (x != 0) {
        p = (u8 *) &x;
        n = 0;
        while (*p == 0) {
            p++;
            n += 8;
        }
        *p = ~*p;
        if (*p & 1) {
            do {
                n++;
                *p = *p >> 1;
            } while (*p & 1);
        }
        return n;
    }
    return 32;
}

// non-matching: regs: the loop pointer is r3 and the end pointer ip, swapped, from +0x0 on
s32 func_020d6948(Unk020d5ef4 *out, s32 n) {
    u8 *d;
    u8 *p;

    d = out->mUnk_05;
    if (d[n] > 5) {
        return 1;
    }
    p = d + n;
    if (d[n] < 5) {
        return -1;
    }
    p++;
    d += out->mUnk_04;
    while (p < d) {
        if (*p != 0) {
            return 1;
        }
        p++;
    }
    return (out->mUnk_05[n - 1] & 1) ? 1 : -1;
}

void func_020d6944(void) {}

// non-matching: size: 4 bytes larger, an extra bx lr after the final b; registers and order identical
void func_020d68f8(Unk020d5ef4 *out, s32 n) {
    u8 *q;
    u8 *p;
    u8 z;

    q = out->mUnk_05;
    p = q + n - 1;
    z = 0;
    for (;;) {
        if (*p < 9) {
            *p = *p + 1;
            return;
        }
        if (p == q) {
            *p = 1;
            out->mUnk_02++;
            return;
        }
        *p-- = z;
    }
}

// non-matching: size: each return ends pop {lr}; bx lr, not pop {pc}; 0x10 bytes larger, other instructions identical
void func_020d68a4(Unk020d5ef4 *out, s32 n) {
    s32 r;

    if (n <= 0) {
        return;
    }
    if (n >= out->mUnk_04) {
        return;
    }
    r = func_020d6948(out, n);
    out->mUnk_04 = n;
    if (r < 0) {
        return;
    }
    func_020d68f8(out, n);
}

// non-matching: size, frame: the return ends pop {lr}; bx lr, not pop {pc}; 4 bytes larger, other instructions
// identical
void func_020d67d8(Unk020d5ef4 *out, u64 v) {
    u8 *p;
    u8 *q;
    u8 t;
    u8 c;

    out->mUnk_00[0] = 0;
    out->mUnk_04 = 0;
    while (v != 0) {
        c = out->mUnk_04;
        out->mUnk_04++;
        out->mUnk_05[c] = v % 10;
        v /= 10;
    }
    p = out->mUnk_05;
    q = p + out->mUnk_04 - 1;
    while (p < q) {
        t = *p;
        *p = *q;
        *q = t;
        p++;
        q--;
    }
    out->mUnk_02 = out->mUnk_04 - 1;
}

// non-matching: size: the mla destination is r7, not sl, and the two pointers are r9 and sl, not r8 and r7; each return
// ends pop {lr}; bx lr, not pop {pc}
void func_020d6640(Unk020d5ef4 *out, Unk020d5ef4 *a, Unk020d5ef4 *b) {
    u8 buf[0x44];
    u8 *end;
    u8 *q;
    s32 n;
    s32 i;
    u32 acc;
    s32 k;
    s32 lo;
    s32 hi;
    u8 *pa;
    u8 *pb;

    acc = 0;
    n = a->mUnk_04 + b->mUnk_04 - 1;
    end = buf + n + 1;
    q = end;
    out->mUnk_00[0] = 0;
    while (n > 0) {
        lo = b->mUnk_04 - 1;
        hi = a->mUnk_04;
        pa = a->mUnk_05;
        k = n - lo - 1;
        if (k < 0) {
            k = 0;
            lo = n - 1;
        }
        pa += k;
        hi -= k;
        pb = b->mUnk_05 + lo;
        lo++;
        if (lo > hi) {
            lo = hi;
        }
        while (lo > 0) {
            acc += *pa * *pb;
            lo--;
            pa++;
            pb--;
        }
        *--q = acc % 10;
        acc /= 10;
        n--;
    }
    out->mUnk_02 = a->mUnk_02 + b->mUnk_02;
    if (acc != 0) {
        *--q = acc;
        out->mUnk_02++;
    }
    i = 0;
    while (i < 32 && q < end) {
        out->mUnk_05[i++] = *q++;
    }
    out->mUnk_04 = i;
    if (q >= end) {
        return;
    }
    if (*q < 5) {
        return;
    }
    if (*q == 5) {
        u8 *r = q + 1;
        while (r < end) {
            if (*r != 0) {
                goto up;
            }
            r++;
        }
        if ((q[-1] & 1) == 0) {
            return;
        }
    }
up:
    func_020d68f8(out, out->mUnk_04);
}

// non-matching: size: each return ends ldmfd {lr}; bx lr, not ldmfd {pc}; 0xc bytes larger, other instructions in the
// same order
void func_020d658c(Unk020d5ef4 *out, const u8 *s, s16 e) {
    s32 n;

    out->mUnk_02 = e;
    out->mUnk_00[0] = 0;
    n = 0;
    while (n < 32 && *s != 0) {
        out->mUnk_05[n++] = *s++ - '0';
    }
    out->mUnk_04 = n;
    if (*s == 0) {
        return;
    }
    if (*s < 5) {
        return;
    }
    if (*s <= 5) {
        s++;
        while (*s != 0) {
            if (*s != '0') {
                goto up;
            }
            s++;
        }
        if ((out->mUnk_05[n - 1] & 1) == 0) {
            return;
        }
    }
up:
    func_020d68f8(out, out->mUnk_04);
}

// non-matching: size, frame: each return ends pop {lr}; bx lr, not pop {pc}; 0x58 bytes larger, other instructions in
// the same order
void func_020d6208(Unk020d5ef4 *out, s32 e) {
    Unk020d5ef4 a;
    Unk020d5ef4 b;

    switch (e) {
        case -64:
            func_020d658c(out, data_020f14e4, -20);
            return;
        case -53:
            func_020d658c(out, data_020f1514, -16);
            return;
        case -32:
            func_020d658c(out, data_020f153c, -10);
            return;
        case -16:
            func_020d658c(out, data_020f1554, -5);
            return;
        case -8:
            func_020d658c(out, data_020f1564, -3);
            return;
        case -7:
            func_020d658c(out, data_020f156c, -3);
            return;
        case -6:
            func_020d658c(out, data_020f1574, -2);
            return;
        case -5:
            func_020d658c(out, data_020f157c, -2);
            return;
        case -4:
            func_020d658c(out, data_020f1584, -2);
            return;
        case -3:
            func_020d658c(out, data_020f1588, -1);
            return;
        case -2:
            func_020d658c(out, data_020f158c, -1);
            return;
        case -1:
            func_020d658c(out, data_020f1590, -1);
            return;
        case 0:
            func_020d658c(out, data_020f1594, 0);
            return;
        case 1:
            func_020d658c(out, data_020f1598, 0);
            return;
        case 2:
            func_020d658c(out, data_020f159c, 0);
            return;
        case 3:
            func_020d658c(out, data_020f15a0, 0);
            return;
        case 4:
            func_020d658c(out, data_020f15a4, 1);
            return;
        case 5:
            func_020d658c(out, data_020f15a8, 1);
            return;
        case 6:
            func_020d658c(out, data_020f15ac, 1);
            return;
        case 7:
            func_020d658c(out, data_020f15b0, 2);
            return;
        case 8:
            func_020d658c(out, data_020f15b4, 2);
            return;
    }
    func_020d6208(&a, e / 2);
    func_020d6640(out, &a, &a);
    if (e & 1) {
        b = *out;
        if (e > 0) {
            func_020d658c(&a, data_020f1598, 0);
        } else {
            func_020d658c(&a, data_020f1590, -1);
        }
        func_020d6640(out, &b, &a);
    }
}

static inline int func_020d5fb0_inline(double v) {
    u32 *p = (u32 *) &v;

    if (p[0] != 0) {
        return func_020d69b8(p[0]);
    }
    return func_020d69b8(p[1] | 0x100000) + 32;
}

void func_020d5fb0(Unk020d5ef4 *out, double x) {
    Unk020d5ef4 a;
    Unk020d5ef4 b;
    int e;
    double m;
    u8 sign;
    int n;
    int shift;

    sign = (*((u32 *) &x + 1) & 0x80000000) != 0;
    if (x == 0.0) {
        out->mUnk_00[0] = sign;
        out->mUnk_02 = 0;
        out->mUnk_04 = 1;
        out->mUnk_05[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= FP_INFINITE) {
        out->mUnk_00[0] = sign;
        out->mUnk_02 = 0;
        out->mUnk_04 = 1;
        out->mUnk_05[0] = __fpclassifyd(x) == FP_NAN ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = 0.0 - x;
    }
    m = frexp(x, &e);
    n = func_020d5fb0_inline(m);
    shift = 53 - n;
    func_020d6208(&b, e - shift);
    func_020d67d8(&a, (u64) ldexp(m, shift));
    func_020d6640(out, &a, &b);
    out->mUnk_00[0] = sign;
}
