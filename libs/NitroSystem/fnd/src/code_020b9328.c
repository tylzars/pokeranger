#include "code_020b9328.h"
#include "code_020b85d4.h"
#include "code_020ba154.h"
#include "code_020badb8.h"
#include "code_020b916c.h"

static const u8 data_020df568[12] = {0, 8, 1, 1, 1, 4, 1, 0};
static const u8 data_020df55c[12] = {0, 8, 1, 1, 1, 1, 1, 0};
static const u8 data_020df550[12] = {0, 8, 1, 1, 1, 16, 1, 0};

static const u8 *data_020f11a0[7] = {
    data_020df584 + 63, data_020df584 + 62, data_020df584 + 60, data_020df584 + 56,
    data_020df584 + 48, data_020df584 + 32, data_020df584,
};

s32 func_020ba120(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4B *d) {
    return func_020ba154(0, a, b, c, d);
}

void func_020ba0c4(void *a, void *b, void *c, Unk020ba6f4 *d, void *e) {
    if (d->mUnk_04 > 0 && (*d->mUnk_00 & 1) != 0) {
        func_020b85d4(a, b, c, d, e, 0);
        return;
    }
    func_020b8dd8(a, b, c, d, e);
}

s32 func_020b9f68(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4B *c) {
    Unk020ba6f4 *e;
    s32 g;
    s32 x;
    s32 f;
    Unk020ba6f4 *d;
    u32 h[24];
    Unk020ba6f4 *i;
    x = c->mUnk_00;
    i = c->mUnk_04;
    d = &i[x];
    if (b != a) {
        e = a;
    } else {
        e = &c->mUnk_04[x + 1];
    }
    f = b->mUnk_04;
    if (f <= 0) {
        a->mUnk_04 = 0;
        return 1;
    }
    g = f * 2;
    if (((g <= e->mUnk_08) ? (e) : (func_020bbdc8(e, g))) == 0) {
        return 0;
    }
    e->mUnk_04 = g;
    e->mUnk_0c = 0;
    if (f == 4) {
        func_020b9e7c(e->mUnk_00, b->mUnk_00, 4, h);
    } else if (f == 8) {
        func_020b9e7c(e->mUnk_00, b->mUnk_00, 8, h + 8);
    } else {
        if (((g <= d->mUnk_08) ? (d) : (func_020bbdc8(d, g))) == 0) {
            return 0;
        }
        func_020b9e7c(e->mUnk_00, b->mUnk_00, f, d->mUnk_00);
    }
    if (g > 0) {
        if (e->mUnk_00[g - 1] == 0) {
            e->mUnk_04--;
        }
    }
    if (e != a) {
        func_020bbd30(a, e);
    }
    return 1;
}

void func_020b9e7c(u32 *a, u32 *b, s32 c, u32 *d) {
    s32 i;
    s32 g;
    s32 h;
    u32 *f;
    u32 *e;
    u32 *k;
    h = c * 2;
    g = c;
    g--;
    a[h - 1] = 0;
    a[0] = a[h - 1];
    f = b;
    e = a + 1;
    if (g > 0) {
        f++;
        e[g] = func_020bb618(e, f, g, b[0]);
        e += 2;
    }
    i = c - 2;
    while (i > 0) {
        k = f;
        g--;
        f++;
        e[g] = func_020bb7b8(e, f, g, *k);
        i--;
        e += 2;
    }
    func_020bb374(a, a, a, h);
    func_020bb4c4(d, b, c);
    func_020bb374(a, a, d, h);
}

void func_020b9d3c(u32 *a, u32 *b, u32 *c, s32 d, u32 e) {
    u32 *f;
    u32 g;
    u32 h;
    s32 i;
    g = 0;
    i = 0;
    f = b + d;
    if (d > 0) {
        do {
            h = func_020bb7b8(b, c, d, b[0] * e);
            h += g;
            g = h < g ? 1 : 0;
            *f += h;
            if (*f < h) {
                g++;
            }
            i++;
            b++;
            f++;
        } while (i < d);
    }
    i = d - 1;
    if (g == 0) {
        if (b[i] == c[i] && i > 0) {
            do {
                if (b[i] != c[i]) {
                    break;
                }
                i--;
            } while (i > 0);
        }
        g = b[i] >= c[i];
    }
    if (g != 0) {
        func_020bb260(a, b, c, d);
        return;
    }
    for (i = 0; i < d; i++) {
        a[i] = b[i];
    }
}

u32 func_020b9ca8(u32 a) {
    u32 b;
    u32 c;
    u32 e;
    u32 d;
    u32 f;
    s32 g;
    u32 h;
    u32 k;
    b = -a % a;
    c = a;
    d = 0;
    e = 1;
    g = -1;
    if (b != 0) {
        do {
            h = c % b;
            k = c / b;
            f = k * e + d;
            d = e;
            c = b;
            e = f;
            b = h;
            g = -g;
        } while (h != 0);
    }
    if (g < 0) {
        d = a - d;
    }
    if (c != 1) {
        k = 0;
    } else {
        k = d % a;
    }
    return k;
}

s32 func_020b9b34(Unk020ba6f4 *a, const u8 **b, s32 c, Unk020ba6f4B *d) {
    s32 h;
    s32 i;
    const u8 *f;
    u8 *w;
    Unk020ba6f4 *e;
    s32 g;
    s32 j;
    e = &d->mUnk_04[d->mUnk_00];
    f = 0;
    g = a->mUnk_04;
    j = g << 5;
    if (g == 0) {
        return 0;
    }
    if (g == 1) {
        if (g == 1 && a->mUnk_00[0] == 0x10001) {
            f = data_020df550;
        } else if (a->mUnk_00[0] == 17 && g == 1) {
            f = data_020df568;
        } else if (a->mUnk_00[0] == 3 && g == 1) {
            f = data_020df55c;
        }
        h = 1;
        i = 1;
        j = 32;
    } else if (j >= 256) {
        h = 5;
        i = 16;
        j = 7;
    } else if (j >= 128) {
        i = 8;
        j = 8;
        h = 4;
    } else {
        h = 3;
        i = 4;
        j = 11;
    }
    j = (g * j * 2 + 7) / 4;
    if (f == 0) {
        if ((j <= e->mUnk_08 ? e : func_020bbdc8(e, j)) == 0) {
            return 0;
        }
        w = (u8 *) e->mUnk_00;
        j = func_020b995c(w + 4, a, h) + 2;
        w[0] = j >> 8;
        w[1] = j;
        w[2] = h;
        w[3] = i;
        f = w;
    } else {
        j = 8;
    }
    *b = f;
    return j + 2;
}

s32 func_020b995c(u8 *a, Unk020ba6f4 *b, s32 c) {
    u8 *n;
    u32 f;
    u32 g;
    u32 e;
    u32 *j;
    u32 d;
    u32 h;
    u32 i;
    s32 k;
    s32 l;
    u8 *m;
    u32 p;
    const u8 *q;
    if (c > 6) {
        c = 6;
    }
    p = (1 << c) - 1;
    q = data_020f11a0[c];
    h = 0;
    k = (c + b->mUnk_04 * 32 - 1) / c;
    k = k * 2 + 2;
    m = a + k;
    a[k] = 0;
    m[-1] = 0;
    n = m - 2;
    j = b->mUnk_00;
    l = b->mUnk_04;
    e = *j;
    j = j + 1;
    if (l > 1) {
        f = *j;
        j = j + 1;
    } else {
        f = 0;
    }
    d = 0;
    g = e;
    for (;;) {
        i = g & p;
        k = q[i];
        if (k != 0) {
            d += k;
            h += k;
            if (h >= 32) {
                if (l <= 1) {
                    goto L1;
                }
                l--;
                e = f;
                if (l <= 1) {
                    f = 0;
                } else {
                    f = *j++;
                }
                h -= 32;
            }
            if (h == 0) {
                g = e;
            } else {
                g = (e >> h) | (f << (32 - h));
            }
            continue;
        }
    L1:
        if (i == 0) {
            break;
        }
        n[0] = d;
        n[-1] = i;
        n -= 2;
        if (d >= 256) {
            while (d >= 256) {
                *n-- = 255;
                *n-- = 0;
                d -= 256;
            }
        }
        d = c;
        h += c;
        if (h >= 32) {
            if (l <= 1) {
                break;
            }
            l--;
            e = f;
            if (l <= 1) {
                f = 0;
            } else {
                f = *j++;
            }
            h -= 32;
        }
        if (h == 0) {
            g = e;
        } else {
            g = (e >> h) | (f << (32 - h));
        }
    }
    n++;
    k = 2;
    while (n[0] != 0 || n[1] != 0) {
        a[0] = n[0];
        a[1] = n[1];
        n += 2;
        k += 2;
        a += 2;
    }
    a[0] = 0;
    a[1] = 0;
    return k;
}

s32 func_020b97a0(Unk020b9328 *a, Unk020ba6f4 *b, Unk020ba6f4B *c) {
    Unk020ba6f4 x;
    Unk020ba6f4 *y;
    u32 d;
    if (b->mUnk_04 == 0) {
        return 0;
    }
    y = &a->mUnk_0c;
    if (func_020bbd30(&a->mUnk_20, b) == 0) {
        return 0;
    }
    func_020bbf38(&x);
    a->mUnk_00 = 1;
    a->mUnk_08 = (func_020bc094(b) + 31) / 32;
    if (func_020bbc88(y, 0) == 0) {
        return 0;
    }
    if (func_020bba08(y, 32) != 0) {
        d = b->mUnk_00[0];
        if (func_020bbc88(&x, func_020b9ca8(d)) == 0) {
            goto end;
        }
        if (func_020bb15c(&x, &x, 32) == 0) {
            goto end;
        }
        if (x.mUnk_04 != 0 && (x.mUnk_04 != 1 || x.mUnk_00[0] != 0)) {
            func_020badb8(&x, 1);
        } else {
            if (func_020bbc88(&x, -1) == 0) {
                goto end;
            }
        }
        a->mUnk_48 = func_020b916c(x.mUnk_04 >= 2 ? x.mUnk_00[1] : 0, x.mUnk_04 >= 1 ? x.mUnk_00[0] : 0, d);
        func_020bbc88(&a->mUnk_0c, 0);
        if (func_020bba08(&a->mUnk_0c, a->mUnk_08 << 6) == 0) {
            goto end;
        }
        func_020ba120(&a->mUnk_0c, &a->mUnk_0c, &a->mUnk_20, c);
        func_020bbf98(&a->mUnk_0c, a->mUnk_08);
    }
end:
    func_020bc018(&x);
    return 1;
}

Unk020b9328 *func_020b976c(void) {
    Unk020b9328 *a;
    a = func_020b7fa8(0x50);
    if (a == 0) {
        return 0;
    }
    func_020b9730(a);
    a->mUnk_4c = 1;
    return a;
}

void func_020b9730(Unk020b9328 *a) {
    a->mUnk_00 = 0;
    a->mUnk_08 = 0;
    func_020bbf38(&a->mUnk_0c);
    func_020bbf38(&a->mUnk_20);
    func_020bbf38(&a->mUnk_34);
    a->mUnk_4c = 0;
}

void func_020b96f0(Unk020b9328 *a) {
    func_020bc018(&a->mUnk_0c);
    func_020bc018(&a->mUnk_20);
    func_020bc018(&a->mUnk_34);
    if ((a->mUnk_4c & 1) != 0) {
        func_020b7f60(a);
    }
}

void func_020b96c8(Unk020b9328B *a) {
    func_020bbf38(&a->mUnk_00);
    func_020bbf38(&a->mUnk_14);
    a->mUnk_28 = 0;
    a->mUnk_30 = 0;
}

void func_020b9694(Unk020b9328B *a) {
    func_020bc018(&a->mUnk_00);
    func_020bc018(&a->mUnk_14);
    if ((a->mUnk_30 & 1) != 0) {
        func_020b7f60(a);
    }
}

s32 func_020b9650(Unk020b9328B *a, Unk020ba6f4 *b, Unk020ba6f4B *c) {
    func_020bbd30(&a->mUnk_00, b);
    func_020bbc88(&a->mUnk_14, 0);
    a->mUnk_28 = func_020bc094(b);
    a->mUnk_2c = 0;
    return 1;
}

s32 func_020b95a4(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020b9328B *d, Unk020ba6f4B *e) {
    Unk020ba6f4 *f;
    s32 g;
    f = &e->mUnk_04[e->mUnk_00++];
    g = 0;
    if (c != 0) {
        if (b == c) {
            if (func_020b9f68(f, b, e) == 0) {
                goto end;
            }
        } else {
            if (func_020ba818(f, b, c, e) == 0) {
                goto end;
            }
        }
    } else {
        f = b;
    }
    func_020b9328(0, a, f, d, e);
    g = 1;
end:
    e->mUnk_00--;
    return g;
}

s32 func_020b9328(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020b9328B *d, Unk020ba6f4B *e) {
    s32 f;
    s32 m;
    Unk020ba6f4 *g;
    Unk020ba6f4 *h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 n;
    s32 o;
    f = e->mUnk_00;
    g = &e->mUnk_04[e->mUnk_00++];
    h = &e->mUnk_04[e->mUnk_00++];
    m = 0;
    if (a == 0) {
        a = &e->mUnk_04[e->mUnk_00++];
    }
    if (b == 0) {
        b = &e->mUnk_04[e->mUnk_00++];
    }
    if (func_020bbaa4(c, &d->mUnk_00) < 0) {
        func_020bbc88(a, 0);
        func_020bbd30(b, c);
        e->mUnk_00 = f;
        return 1;
    }
    i = func_020bc094(c);
    j = d->mUnk_28 * 2;
    if (j > i) {
        i = j;
        k = 0;
    } else {
        k = (i - j) / 2;
    }
    l = i / 2;
    if (i != d->mUnk_2c) {
        d->mUnk_2c = func_020b92ac(&d->mUnk_14, d, i, e);
    }
    if (func_020bb040(g, c, l - k) == 0) {
        goto end;
    }
    if (func_020ba818(h, g, &d->mUnk_14, e) == 0) {
        goto end;
    }
    if (func_020bb040(a, h, l + k) == 0) {
        goto end;
    }
    k = 0;
    a->mUnk_0c = k;
    if (func_020ba818(h, &d->mUnk_00, a, e) == 0) {
        goto end;
    }
    if (func_020baa5c(b, c, h) == 0) {
        goto end;
    }
    n = k;
    b->mUnk_0c = n;
    while (func_020bbaa4(b, &d->mUnk_00) >= 0) {
        k = 1;
        if (n++ > 2) {
            goto end;
        }
        if (func_020baa5c(b, b, &d->mUnk_00) == 0) {
            goto end;
        }
        if (func_020baf18(a, k) == 0) {
            goto end;
        }
    }
    o = 1;
    if (b->mUnk_04 != 0) {
        if (b->mUnk_04 != 1 || b->mUnk_00[0] != 0) {
            o = 0;
        }
    }
    b->mUnk_0c = o ? 0 : c->mUnk_0c;
    m = 1;
    a->mUnk_0c = c->mUnk_0c ^ d->mUnk_00.mUnk_0c;
end:
    e->mUnk_00 = f;
    return m;
}
