#include "code_020d5fb0.h"
#include "double_digits_math_functions.h"

u32 func_020d69b8(u32 x, ...) {
    u8 *p;
    u32 n;
    if (x != 0) {
        p = (u8 *) (&x);
        n = 0;
        while (*p == 0) {
            p++;
            n += 8;
        }

        *p = ~(*p);
        if (*p & 1) {
            do {
                n++;
                *p >>= 1;
            } while (*p & 1);
        }
        return n;
    }
    return 32;
}

s32 func_020d6948(DecimalDigits *out, s32 n) {
    u8 *p;
    u8 *q;
    p = out->mDigits + n;
    if (*p > 5) {
        return 1;
    }
    if (*p < 5) {
        return -1;
    }
    q = out->mDigits + out->mDigitCount;
    p++;
    while (p < q) {
        if (*p != 0) {
            return 1;
        }
        p++;
    }
    return (out->mDigits[n - 1] & 1) ? 1 : -1;
}

void func_020d68f8(DecimalDigits *out, s32 n) {
    u8 *q;
    u8 *p;
    u8 z;

    q = out->mDigits;
    p = q + n - 1;
    z = 0;
    for (;;) {
        if (*p < 9) {
            *p = *p + 1;
            return;
        }
        if (p == q) {
            *p = 1;
            out->mExponent++;
            return;
        }
        *p-- = z;
    }
}

void func_020d68a4(DecimalDigits *out, s32 n) {
    s32 r;

    if (n <= 0) {
        return;
    }
    if (n >= out->mDigitCount) {
        return;
    }
    r = func_020d6948(out, n);
    out->mDigitCount = n;
    if (r < 0) {
        return;
    }
    func_020d68f8(out, n);
}

void func_020d67d8(DecimalDigits *out, u64 v) {
    u8 *p;
    u8 *q;
    u8 t;
    u8 c;

    out->mSign[0] = 0;
    out->mDigitCount = 0;
    while (v != 0) {
        c = out->mDigitCount;
        out->mDigitCount++;
        out->mDigits[c] = v % 10;
        v /= 10;
    }
    p = out->mDigits;
    q = p + out->mDigitCount - 1;
    while (p < q) {
        t = *p;
        *p = *q;
        *q = t;
        p++;
        q--;
    }
    out->mExponent = out->mDigitCount - 1;
}

void func_020d6640(DecimalDigits *out, DecimalDigits *a, DecimalDigits *b) {
    u8 buf[0x44];
    u32 acc;
    s32 n;
    u8 *q;
    u8 *end;
    s32 i;
    s32 lo;
    s32 k;
    s32 l;
    u8 *pa;
    u8 *pb;
    acc = 0;
    n = a->mDigitCount + b->mDigitCount - 1;
    q = buf + n + 1;
    end = q;
    out->mSign[0] = 0;
    for (; n > 0; n--) {
        lo = b->mDigitCount - 1;
        k = n - lo - 1;
        if (k < 0) {
            k = 0;
            lo = n - 1;
        }
        pa = a->mDigits + k;
        pb = b->mDigits + lo;
        l = lo + 1;
        i = a->mDigitCount - k;
        if (l > i) {
            l = i;
        }
        for (; l > 0; l--, pa++, pb--) {
            acc += *pa * *pb;
        }

        *--q = acc % 10;
        acc /= 10;
    }
    out->mExponent = a->mExponent + b->mExponent;
    if (acc != 0) {
        *--q = acc;
        out->mExponent++;
    }
    i = 0;
    while (i < 32 && q < end) {
        out->mDigits[i] = *q;
        i++;
        q++;
    }

    out->mDigitCount = i;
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
    func_020d68f8(out, out->mDigitCount);
}

void func_020d658c(DecimalDigits *out, const char *str, s16 e) {
    const u8 *s = (const u8 *) str;
    s32 n;
    const u8 *a;
    u32 b;
    u32 d;
    out->mExponent = e;
    out->mSign[0] = 0;
    n = 0;
    while (n < 32 && *s != 0) {
        out->mDigits[n++] = *(s++) - '0';
    }

    out->mDigitCount = n;
    if (*s == 0) {
        return;
    }
    if (*s < 5) {
        return;
    }
    b = *s;
    if (b <= 5) {
        a = s;
        a += 1;
        s = a;
        d = *s;
        if (d != 0) {
            do {
                if (d != '0') {
                    goto up;
                }
                s++;
            } while ((d = *s) != 0);
        }
        if ((out->mDigits[n - 1] & 1) == 0) {
            return;
        }
    }
up:
    func_020d68f8(out, out->mDigitCount);
}

void func_020d6208(DecimalDigits *out, s32 e) {
    DecimalDigits a;
    DecimalDigits b;

    switch (e) {
        case -64:
            func_020d658c(out, "542101086242752217003726400434970855712890625", -20);
            return;
        case -53:
            func_020d658c(out, "11102230246251565404236316680908203125", -16);
            return;
        case -32:
            func_020d658c(out, "23283064365386962890625", -10);
            return;
        case -16:
            func_020d658c(out, "152587890625", -5);
            return;
        case -8:
            func_020d658c(out, "390625", -3);
            return;
        case -7:
            func_020d658c(out, "78125", -3);
            return;
        case -6:
            func_020d658c(out, "15625", -2);
            return;
        case -5:
            func_020d658c(out, "3125", -2);
            return;
        case -4:
            func_020d658c(out, "625", -2);
            return;
        case -3:
            func_020d658c(out, "125", -1);
            return;
        case -2:
            func_020d658c(out, "25", -1);
            return;
        case -1:
            func_020d658c(out, "5", -1);
            return;
        case 0:
            func_020d658c(out, "1", 0);
            return;
        case 1:
            func_020d658c(out, "2", 0);
            return;
        case 2:
            func_020d658c(out, "4", 0);
            return;
        case 3:
            func_020d658c(out, "8", 0);
            return;
        case 4:
            func_020d658c(out, "16", 1);
            return;
        case 5:
            func_020d658c(out, "32", 1);
            return;
        case 6:
            func_020d658c(out, "64", 1);
            return;
        case 7:
            func_020d658c(out, "128", 2);
            return;
        case 8:
            func_020d658c(out, "256", 2);
            return;
    }
    func_020d6208(&a, (e + (s32) ((u32) (e & 0x80000000) >> 31)) >> 1);
    func_020d6640(out, &a, &a);
    if (e & 1) {
        b = *out;
        if (e > 0) {
            func_020d658c(&a, "2", 0);
        } else {
            func_020d658c(&a, "5", -1);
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

void func_020d5fb0(DecimalDigits *out, double x) {
    DecimalDigits a;
    DecimalDigits b;
    int e;
    double m;
    u8 sign;
    int n;
    int shift;

    sign = (*((u32 *) &x + 1) & 0x80000000) != 0;
    if (x == 0.0) {
        out->mSign[0] = sign;
        out->mExponent = 0;
        out->mDigitCount = 1;
        out->mDigits[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= FP_INFINITE) {
        out->mSign[0] = sign;
        out->mExponent = 0;
        out->mDigitCount = 1;
        out->mDigits[0] = __fpclassifyd(x) == FP_NAN ? 'N' : 'I';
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
    out->mSign[0] = sign;
}
