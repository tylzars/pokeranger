#include "code_020b7f44.h"
#include "code_020c76dc.h"
#include "code_020badb8.h"
#include "code_020b9328.h"
#include "hash_digest_and_scan_match.h"

s32 func_020b8470(u8 *a, s32 b, u8 *c, s32 d, u8 *e, s32 f, u32 g) {
    Unk020ba6f4 h;
    Unk020ba6f4 i;
    Unk020ba6f4 j;
    Unk020ba6f4 k;
    Unk020bbe90 *l;
    s32 m;
    if (a == 0 || c == 0 || e == 0) {
        return -3;
    }
    l = func_020bbeb8();
    func_020bbf38(&h);
    func_020bbf38(&i);
    func_020bbf38(&j);
    func_020bbf38(&k);
    if (func_020bbb74(c, d, &h) == 0) {
        return -2;
    }
    if (func_020bbc88(&j, g) == 0) {
        return -2;
    }
    if (func_020bbb74(e, f, &k) == 0) {
        return -2;
    }
    func_020ba0c4(&i, &h, &j, &k, l);
    if ((func_020bc094(&i) + 7) / 8 > b) {
        return -1;
    }
    m = func_020bbaf8(&i, a);
    func_020bc018(&h);
    func_020bc018(&i);
    func_020bc018(&j);
    func_020bc018(&k);
    if (l != 0) {
        func_020bbe48(l);
    }
    return m;
}

static inline u32 func_020b839c_inline(u32 i) {
    return i - 1;
}

// non-matching: regs, order: the pointer after the first byte is lr and the length is r5 vs r5 and lr; 17 words differ
// (first +0x10)
s32 func_020b839c(u8 **a, u32 *b, s32 c, u32 *d) {
    u8 *e = *a;
    u32 f = 0;
    u32 g = 0;
    u8 h = *e;
    u32 i;
    u8 j;
    e++;
    i = *b;
    if (h != c) {
        return f;
    }
    if (i < 1) {
        return f;
    }
    j = *e;
    i = func_020b839c_inline(i);
    if ((j & 0x80) != 0) {
        j = j & 0x7f;
        if (i < j + 1) {
            return f;
        }
        f = i - j;
        if (d != 0) {
            do {
                g = (e[1] & 0x7f) + (g << 7);
                e++;
                j--;
            } while (j != 0);
        } else {
            e += j;
        }
    } else {
        e++;
        g = j;
        if (i < 1) {
            return f;
        }
        f = i - 1;
    }
    *a = e;
    *b = f;
    if (d != 0) {
        *d = g;
    }
    return 1;
}

s32 func_020b82d8(u8 *a, u32 b, u8 **c, u32 *d) {
    u8 *e;
    u8 *f;
    s32 g;
    if (b < 10) {
        return 0;
    }
    e = a + b;
    if (*a != 1) {
        return 0;
    }
    f = a + 1;
    for (g = 0; g < 8; g++) {
        if (*f++ != 0xff) {
            return 0;
        }
    }
    if (f != e) {
        do {
            if (*f != 0xff) {
                break;
            }
            f++;
        } while (f != e);
    }
    if (f == e) {
        return 0;
    }
    if (*f != 0) {
        return 0;
    }
    *d = e - (f + 1);
    *c = f + 1;
    return 1;
}

s32 func_020b8134(u8 *a, u32 b, u8 **c, u32 *d, u8 **e, u32 *f) {
    u32 g;
    if (func_020b839c(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (func_020b839c(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (func_020b839c(&a, &b, 6, &g) == 0) {
        return 0;
    }
    if (c != 0) {
        *c = a;
    }
    if (d != 0) {
        *d = g;
    }
    a += g;
    if (b < g) {
        return 0;
    }
    b = b - g;
    if (func_020b839c(&a, &b, 5, &g) == 0) {
        return 0;
    }
    a += g;
    if (b < g) {
        return 0;
    }
    b = b - g;
    if (func_020b839c(&a, &b, 4, &g) == 0) {
        return 0;
    }
    if (e != 0) {
        *e = a;
    }
    if (f != 0) {
        *f = g;
    }
    return 1;
}

s32 func_020b8034(u8 *a, u8 *b, u8 *c) {
    u8 d[256];
    u8 *e;
    u32 f = 0;
    u8 *g;
    u32 h = 0;
    s32 i;
    u8 *k;
    if (func_020b82d8(d, func_020b8470(d, 0x100, b, 0x80, c, 0x80, 0x10001), &e, &f) == 0) {
        return 0;
    }
    if (func_020b8134(e, f, 0, 0, &g, &h) == 0) {
        return 0;
    }
    if (h != 20) {
        return 0;
    }
    k = g;
    for (i = 0; i < 20; i++) {
        if (*k != *a) {
            return 0;
        }
        a++;
        k++;
    }
    return 1;
}

s32 func_020b7ff0(u8 *a, s32 b, u8 *c, u8 *d) {
    u8 e[20];
    ComputeHashDigest(e, a, b);
    return func_020b8034(e, c, d);
}

void *func_020b7fa8(u32 a) {
    if (data_020f5010 != 0) {
        return data_020f5010(a);
    }
    return func_020c78e8(0, -1, a);
}

void func_020b7f60(void *a) {
    if (data_020f5014 != 0) {
        data_020f5014(a);
        return;
    }
    func_020c7874(0, -1, a);
}

void func_020b7f44(void *(*a)(u32), void (*b)(void *)) {
    data_020f5010 = a;
    data_020f5014 = b;
}
