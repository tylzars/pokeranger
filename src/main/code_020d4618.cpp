#include "main/code_020d4618.h"
#include "main/code_020d59ac.h"
#include "double_digits_math_functions.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *func_020d4de0(s32 a, u8 *b, Unk020d4de0 c) {
    u8 i;
    u32 h;
    u8 *p;
    s32 e;
    s32 f;
    s32 g;
    u8 j;
    s32 d;
    s32 l;
    u8 k;

    d = 0;
    k = c.mUnk_03;
    l = c.mUnk_08;
    i = c.mUnk_05;
    j = c.mUnk_01;
    e = d;
    f = c.mUnk_12;
    p = b;
    *--p = 0;
    if (a == 0) {
        if (f == 0) {
            if (k == 0 || i != 'o') {
                return p;
            }
        }
    }
    switch (i) {
        case 'd':
        case 'i':
            h = 10;
            if (a < 0) {
                d = 1;
                a = -a;
            }
            break;
        case 'u':
            h = 10;
            j = 0;
            break;
        case 'x':
        case 'X':
            h = 16;
            j = 0;
            break;
        case 'o':
            h = 8;
            j = 0;
            break;
    }
    do {
        g = (u32) a % h;
        a = (u32) a / h;
        if (g < 10) {
            g += '0';
        } else if (i == 'x') {
            g += 87;
        } else {
            g += 55;
        }
        *--p = g;
        e++;
    } while (a != 0);
    if (h == 8 && k != 0 && *p != '0') {
        *--p = '0';
        e++;
    }
    if (c.mUnk_00 == 2) {
        f = l;
        if (d != 0 || j != 0) {
            f--;
        }
        if (h == 16 && k != 0) {
            f -= 2;
        }
    }
    if (f + (b - p) > 0x1fd) {
        return 0;
    }
    while (e < f) {
        *--p = '0';
        e++;
    }
    if (h == 16 && k != 0) {
        *--p = i;
        *--p = '0';
    }
    if (d != 0) {
        *--p = '-';
    } else if (j == 1) {
        *--p = '+';
    } else if (j == 2) {
        *--p = ' ';
    }
    return p;
}

u8 *func_020d4af8(s64 a, u8 *b, Unk020d4de0 c) {
    s32 g;
    u8 i;
    u64 h;
    u8 *p;
    s32 e;
    s32 d;
    s32 f;
    u8 j;
    u8 k;
    s32 l;

    d = 0;
    f = c.mUnk_12;
    j = c.mUnk_01;
    k = c.mUnk_03;
    l = c.mUnk_08;
    i = c.mUnk_05;
    e = d;
    p = b;
    *--p = 0;
    if (a == 0) {
        if (f == 0) {
            if (k == 0 || i != 'o') {
                return p;
            }
        }
    }
    switch (i) {
        case 'd':
        case 'i':
            h = 10;
            if (a < 0) {
                d = 1;
                a = -a;
            }
            break;
        case 'u':
            h = 10;
            j = 0;
            break;
        case 'x':
        case 'X':
            h = 16;
            j = 0;
            break;
        case 'o':
            h = 8;
            j = 0;
            break;
    }
    do {
        g = (u64) a % h;
        a = (u64) a / h;
        if (g < 10) {
            g += '0';
        } else if (i == 'x') {
            g += 87;
        } else {
            g += 55;
        }
        *--p = g;
        e++;
    } while (a != 0);
    if (h == 8 && k != 0 && *p != '0') {
        *--p = '0';
        e++;
    }
    if (c.mUnk_00 == 2) {
        f = l;
        if (d != 0 || j != 0) {
            f--;
        }
        if (h == 16 && k != 0) {
            f -= 2;
        }
    }
    if (f + (b - p) > 0x1fd) {
        return 0;
    }
    while (e < f) {
        *--p = '0';
        e++;
    }
    if (h == 16 && k != 0) {
        *--p = i;
        *--p = '0';
    }
    if (d != 0) {
        *--p = '-';
    } else if (j == 1) {
        *--p = '+';
    } else if (j == 2) {
        *--p = ' ';
    }
    return p;
}

// non-matching: regs, order: r5, r6, r7, r8, r9 and sl hold different locals (the byte at +0x79 in r6 not r5, b in r8
// not r7, constants 32 and 0 in r7 and sl not r8 and r9); the byte-swap loop and the stores after it use other
// registers; same size
u8 *func_020d4738(double a, u8 *b, Unk020d4de0 c) {
    s32 m;
    u8 i;
    u8 j;
    u8 k;
    Unk020d4738 d;
    Unk020d4de0 e;
    Unk020d4618 f;
    u8 *p;
    u8 *q;
    u8 l;
    u8 t;
    s32 n;
    s32 o;
    s32 r;
    u8 v;
    u32 w;

    m = c.mUnk_12;
    i = c.mUnk_05;
    k = c.mUnk_03;
    j = c.mUnk_01;
    if (m > 0x1fd) {
        return 0;
    }
    d.mUnk_00 = 0;
    d.mUnk_02 = 32;
    func_020d5ef4(&d, a, &f);
    if (fabs(a) == 0.0) {
        p = b - 6;
        func_020d59ac(p, data_020f14dc);
        return p;
    }
    if (f.mUnk_05[0] == 'I') {
        if (f.mUnk_00 != 0) {
            p = b - 5;
            if (i == 'A') {
                func_020d59ac(p, data_020f14ac);
            } else {
                func_020d59ac(p, data_020f14b4);
            }
        } else {
            p = b - 4;
            if (i == 'A') {
                func_020d59ac(p, data_020f14bc);
            } else {
                func_020d59ac(p, data_020f14c0);
            }
        }
        return p;
    }
    if (f.mUnk_05[0] == 'N') {
        if (f.mUnk_00 != 0) {
            p = b - 5;
            if (i == 'A') {
                func_020d59ac(p, data_020f14c4);
            } else {
                func_020d59ac(p, data_020f14cc);
            }
        } else {
            p = b - 4;
            if (i == 'A') {
                func_020d59ac(p, data_020f14d4);
            } else {
                func_020d59ac(p, data_020f14d8);
            }
        }
        return p;
    }
    e.mUnk_00 = 1;
    e.mUnk_01 = 1;
    e.mUnk_02 = 0;
    e.mUnk_03 = 0;
    e.mUnk_04 = 0;
    e.mUnk_08 = 0;
    e.mUnk_12 = 1;
    e.mUnk_05 = 'd';
    q = (u8 *) &a;
    for (n = 0; n < 4; n++) {
        l = q[n];
        q[n] = q[7 - n];
        q[7 - n] = l;
    }
    w = (q[0] << 25) | (q[1] << 17);
    p = func_020d4de0(((w >> 21) & 0x7ff) - 0x3ff, b, e);
    if (i == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    o = m;
    r = m * 4 + 11;
    if (m >= 1) {
        do {
            if (r >= 64) {
                t = '0';
            } else {
                t = q[r >> 3] >> (7 - (r & 7));
                if ((r & ~7) != ((r - 4) & ~7)) {
                    t = t | (q[(r >> 3) - 1] << 8) >> (7 - (r & 7));
                }
                v = t & 15;
                if (v < 10) {
                    t = v + '0';
                } else if (i == 'a') {
                    t = v + 87;
                } else {
                    t = v + 55;
                }
            }
            o--;
            *--p = t;
            r -= 4;
        } while (o >= 1);
    }
    if (m != 0 || k != 0) {
        *--p = '.';
    }
    *--p = '1';
    if (i == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';
    if (f.mUnk_00 != 0) {
        *--p = '-';
        return p;
    }
    if (j == 1) {
        *--p = '+';
        return p;
    }
    if (j == 2) {
        *--p = ' ';
    }
    return p;
}

void func_020d4618(Unk020d4618 *a, s32 b) {
    u8 *p;
    u8 *s;
    u8 *q;
    u32 c;
    u32 d;
    s32 e;
    s32 f;

    if (b < 0) {
    zero:
        a->mUnk_02 = 0;
        a->mUnk_04 = 1;
        a->mUnk_05[0] = '0';
        return;
    }
    e = a->mUnk_04;
    if (b >= e) {
        return;
    }
    s = a->mUnk_05;
    p = s + b + 1;
    c = (u8) (*--p - '0');
    if (c == 5) {
        q = s + e;
        do {
            q--;
        } while (q > p && *q == '0');
        if (q == p) {
            f = p[-1] & 1;
        } else {
            f = 1;
        }
    } else {
        f = c > 5;
    }
    if (b != 0) {
        do {
            p--;
            d = (u8) (*p - '0' + f);
            f = d > 9;
            if (f != 0 || d == 0) {
                b--;
            } else {
                *p = d + '0';
                break;
            }
        } while (b != 0);
    }
    if (f != 0) {
        a->mUnk_02++;
        a->mUnk_04 = 1;
        a->mUnk_05[0] = '1';
        return;
    }
    if (b == 0) {
        goto zero;
    }
    a->mUnk_04 = b;
}
