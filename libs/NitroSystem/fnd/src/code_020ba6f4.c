#include "code_020ba6f4.h"
#include "code_020badb8.h"

s32 func_020bacdc(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c) {
    Unk020ba6f4 *t;
    if ((b->mUnk_0c ^ c->mUnk_0c) != 0) {
        if (b->mUnk_0c != 0) {
            t = b;
            b = c;
            c = t;
        }
        if (func_020bbaa4(b, c) < 0) {
            if (func_020baa5c(a, c, b) == 0) {
                return 0;
            }
            a->mUnk_0c = 1;
        } else {
            if (func_020baa5c(a, b, c) == 0) {
                return 0;
            }
            a->mUnk_0c = 0;
        }
        return 1;
    }
    if (b->mUnk_0c != 0) {
        a->mUnk_0c = 1;
    } else {
        a->mUnk_0c = 0;
    }
    if (func_020babc0(a, b, c) == 0) {
        return 0;
    }
    return 1;
}

s32 func_020babc0(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c) {
    Unk020ba6f4 *t;
    s32 e;
    s32 d;
    s32 f;
    u32 *g;
    u32 *h;
    u32 *k;
    u32 *o;
    u32 l;
    u32 m;
    s32 n;
    if (b->mUnk_04 < c->mUnk_04) {
        t = b;
        b = c;
        c = t;
    }
    d = b->mUnk_04;
    e = c->mUnk_04;
    if ((d + 1 <= a->mUnk_08 ? a : func_020bbdc8(a, d + 1)) == 0) {
        return 0;
    }
    a->mUnk_04 = d;
    g = b->mUnk_00;
    h = a->mUnk_00;
    k = c->mUnk_00;
    n = func_020bb374(h, g, k, e);
    h += e;
    g += e;
    if (n != 0) {
        while (e < d) {
            l = *g++;
            o = h;
            *h++ = l + 1;
            m = *o;
            e++;
            if (m >= l) {
                n = 0;
                break;
            }
        }
        if (e >= d) {
            if (n != 0) {
                *h++ = 1;
                a->mUnk_04++;
            }
        }
    }
    if (h != g) {
        while (e < d) {
            *h++ = *g++;
            e++;
        }
    }
    return 1;
}

// non-matching: size: the first loop counter at +0x50: r3 vs r0; the const 0 at +0x4c: ip vs r3; the loads at +0x5c: r1
// vs r9; +0x134 branch vs ldrlt; 4 bytes larger
s32 func_020baa5c(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c) {
    s32 e;
    s32 d;
    s32 f;
    u32 *g;
    u32 *h;
    u32 *k;
    u32 l;
    u32 m;
    s32 n;
    d = c->mUnk_04;
    e = b->mUnk_04;
    if (e < d) {
        return 0;
    }
    if ((e <= a->mUnk_08 ? a : func_020bbdc8(a, e)) == 0) {
        return 0;
    }
    n = 0;
    f = 0;
    g = b->mUnk_00;
    h = c->mUnk_00;
    k = a->mUnk_00;
    if (d > 0) {
        do {
            l = *g++;
            m = *h++;
            if (n != 0) {
                n = l <= m;
                l = l - m - 1;
            } else {
                n = l < m;
                l = l - m;
            }
            *k++ = l;
            f++;
        } while (f < d);
    }
    if (n != 0) {
        while (f < e) {
            l = *g++;
            m = l - 1;
            f++;
            *k++ = m;
            if (l > m) {
                break;
            }
        }
    }
    if (k != g) {
        while (f < e) {
            k[0] = g[0];
            if (f + 1 >= e) {
                break;
            }
            k[1] = g[1];
            if (f + 2 >= e) {
                break;
            }
            k[2] = g[2];
            if (f + 3 < e) {
                k[3] = g[3];
                g += 4;
                k += 4;
            }
            f += 4;
        }
    }
    a->mUnk_04 = e;
    func_020bbf4c(a);
    return 1;
}

s32 func_020ba918(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c) {
    Unk020ba6f4 *t;
    s32 g;
    s32 f;
    s32 e;
    s32 d;
    d = 0;
    e = 0;
    if (b->mUnk_0c != 0) {
        if (c->mUnk_0c != 0) {
            t = b;
            b = c;
            c = t;
        } else {
            d = 1;
            e = d;
        }
    } else if (c->mUnk_0c != 0) {
        d = 1;
    }
    if (d != 0) {
        if (func_020babc0(a, b, c) == 0) {
            return 0;
        }
        a->mUnk_0c = e;
        return 1;
    }
    g = c->mUnk_04;
    f = b->mUnk_04;
    if (f <= g) {
        f = g;
    }
    if ((f <= a->mUnk_08 ? a : func_020bbdc8(a, f)) == 0) {
        return 0;
    }
    if (func_020bbaa4(b, c) < 0) {
        if (func_020baa5c(a, c, b) == 0) {
            return 0;
        }
        a->mUnk_0c = 1;
    } else {
        if (func_020baa5c(a, b, c) == 0) {
            return 0;
        }
        a->mUnk_0c = 0;
    }
    return 1;
}

s32 func_020ba818(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4B *d) {
    s32 g;
    s32 e;
    s32 f;
    s32 h;
    Unk020ba6f4 *t;
    e = b->mUnk_04;
    f = c->mUnk_04;
    if (e == 0 || f == 0) {
        func_020bbc88(a, 0);
        return 1;
    }
    g = e + f;
    h = b->mUnk_0c ^ c->mUnk_0c;
    if (a == b || a == c) {
        t = &d->mUnk_04[d->mUnk_00 + 1];
    } else {
        t = a;
    }
    if ((g <= t->mUnk_08 ? t : func_020bbdc8(t, g)) == 0) {
        return 0;
    }
    t->mUnk_04 = g;
    func_020ba6f4(t->mUnk_00, b->mUnk_00, e, c->mUnk_00, f);
    a->mUnk_0c = h;
    func_020bbf4c(t);
    if (a != t) {
        func_020bbd30(a, t);
    }
    return 1;
}

void func_020ba6f4(u32 *a, u32 *b, s32 c, u32 *d, s32 e) {
    u32 *f;
    s32 h;
    u32 *g;
    if (c < e) {
        h = c;
        c = e;
        e = h;
        g = b;
        b = d;
        d = g;
    }
    f = a + c;
    a[c] = func_020bb618(a, b, c, d[0]);
    while (1) {
        if (e - 1 <= 0) {
            return;
        }
        f[1] = func_020bb7b8(a + 1, b, c, d[1]);
        if (e - 2 <= 0) {
            return;
        }
        f[2] = func_020bb7b8(a + 2, b, c, d[2]);
        if (e - 3 <= 0) {
            return;
        }
        f[3] = func_020bb7b8(a + 3, b, c, d[3]);
        e -= 4;
        if (e <= 0) {
            return;
        }
        f[4] = func_020bb7b8(a + 4, b, c, d[4]);
        f += 4;
        a += 4;
        d += 4;
    }
}
