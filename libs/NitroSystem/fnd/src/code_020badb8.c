#include "code_020badb8.h"
#include "code_020b9328.h"
#include "cpu_copy_fill_2.h"

#pragma thumb off

static const s8 data_020df574[16] = {0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4};
const u8 data_020df584[0x40] = {
    6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
};

s32 func_020bc0c8(u32 a) {
    u32 b;
    s32 c;
    if (a & 0xffff0000) {
        if (a & 0xff000000) {
            c = 24;
        } else {
            c = 16;
        }
    } else {
        if (a & 0xff00) {
            c = 8;
        } else {
            c = 0;
        }
    }
    b = a >> c;
    if ((b & 0xf0) != 0) {
        b >>= 4;
        return data_020df574[b] + c + 4;
    }
    return data_020df574[b] + c;
}

s32 func_020bc094(Unk020ba6f4 *a) {
    s32 b;
    if (a->mUnk_04 == 0) {
        return 0;
    }
    b = a->mUnk_04 - 1;
    return func_020bc0c8(a->mUnk_00[b]) + (b << 5);
}

void func_020bc070(Unk020ba6f4 *a) {
    if (a == 0) {
        return;
    }
    func_020bbcf8(a);
    func_020bc018(a);
}

void func_020bc018(Unk020ba6f4 *a) {
    if (a == 0) {
        return;
    }
    if (a->mUnk_00 != 0 && (a->mUnk_10 & 2) == 0) {
        func_020b7f60(a->mUnk_00);
    }
    a->mUnk_10 |= 0x8000;
    if (a->mUnk_10 & 1) {
        func_020b7f60(a);
    }
}

void func_020bbf98(Unk020ba6f4 *a, s32 b) {
    s32 c;
    if (a->mUnk_04 >= b) {
        return;
    }
    if (b > a->mUnk_08) {
        func_020bbdc8(a, b);
    }
    if (a->mUnk_00 == 0) {
        return;
    }
    c = a->mUnk_04;
    if (c >= b) {
        return;
    }
    do {
        a->mUnk_00[c] = 0;
        c++;
    } while (c < b);
}

void func_020bbf4c(Unk020ba6f4 *a) {
    s32 b = a->mUnk_04;
    u32 *p;
    if (b <= 0) {
        return;
    }
    p = &a->mUnk_00[b - 1];
    while (b > 0) {
        if (*p-- != 0) {
            return;
        }
        a->mUnk_04 = a->mUnk_04 - 1;
        b = a->mUnk_04;
    }
}

void func_020bbf38(Unk020ba6f4 *a) {
    MI_CpuFill8(a, 0, 20);
}

Unk020ba6f4 *func_020bbeec(void) {
    Unk020ba6f4 *a = func_020b7fa8(20);
    if (a == 0) {
        return 0;
    }
    a->mUnk_10 = 1;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_08 = 0;
    a->mUnk_00 = 0;
    return a;
}

Unk020bbe90 *func_020bbeb8(void) {
    Unk020bbe90 *a = func_020b7fa8(0x110);
    if (a == 0) {
        return 0;
    }
    func_020bbe90(a);
    a->mUnk_108 = 1;
    return a;
}

void func_020bbe90(Unk020bbe90 *a) {
    MI_CpuFill8(a, 0, 0x110);
    a->mUnk_00 = 0;
    a->mUnk_108 = 0;
}

void func_020bbe48(Unk020bbe90 *a) {
    s32 i;
    Unk020ba6f4 *p = a->mUnk_04;
    for (i = 0; i < 12; i++) {
        func_020bc070(p);
        p++;
    }
    if (a->mUnk_108 & 1) {
        func_020b7f60(a);
    }
}

Unk020ba6f4 *func_020bbdc8(Unk020ba6f4 *a, s32 b) {
    u32 *p;
    if (b > a->mUnk_08) {
        if (a->mUnk_10 & 2) {
            return 0;
        }
        p = func_020b7fa8((b + 1) << 2);
        if (p == 0) {
            return 0;
        }
        if (a->mUnk_00 != 0) {
            MI_CpuCopy8(a->mUnk_00, p, a->mUnk_04 << 2);
            func_020b7f60(a->mUnk_00);
        }
        a->mUnk_00 = p;
        a->mUnk_08 = b;
    }
    return a;
}

Unk020ba6f4 *func_020bbd30(Unk020ba6f4 *a, Unk020ba6f4 *b) {
    if (a == b) {
        return a;
    }
    if ((b->mUnk_04 > a->mUnk_08 ? func_020bbdc8(a, b->mUnk_04) : a) == 0) {
        return 0;
    }
    MI_CpuCopy8(b->mUnk_00, a->mUnk_00, b->mUnk_04 << 2);
    a->mUnk_04 = b->mUnk_04;
    if (a->mUnk_04 == 0) {
        if (a->mUnk_00 != 0) {
            a->mUnk_00[0] = 0;
        }
    }
    a->mUnk_0c = b->mUnk_0c;
    return a;
}

void func_020bbcf8(Unk020ba6f4 *a) {
    if (a->mUnk_00 != 0) {
        MI_CpuFill8(a->mUnk_00, 0, a->mUnk_08 << 2);
    }
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
}

s32 func_020bbc88(Unk020ba6f4 *a, u32 b) {
    if ((a->mUnk_08 >= 1 ? a : func_020bbdc8(a, 2)) == 0) {
        return 0;
    }
    a->mUnk_0c = 0;
    a->mUnk_04 = 0;
    a->mUnk_00[0] = b;
    if (a->mUnk_00[0] != 0) {
        a->mUnk_04 = 1;
    }
    return 1;
}

Unk020ba6f4 *func_020bbb74(u8 *a, s32 b, Unk020ba6f4 *c) {
    u32 d;
    s32 e;
    s32 f;
    u32 g;
    if (c == 0) {
        c = func_020bbeec();
    }
    if (c == 0) {
        return 0;
    }
    d = 0;
    if (b == 0) {
        c->mUnk_04 = d;
        return c;
    }
    e = (b + 2) << 3;
    if ((((e + 31) / 32) <= c->mUnk_08 ? c : func_020bbdc8(c, e / 32 + 1)) == 0) {
        return 0;
    }
    g = b;
    g -= 1;
    f = (g >> 2) + 1;
    c->mUnk_04 = f;
    g = (u32) g & 3;
    while (b-- != 0) {
        d = *a++ | (d << 8);
        if (g-- == 0) {
            f--;
            c->mUnk_00[f] = d;
            d = 0;
            g = 3;
        }
    }
    func_020bbf4c(c);
    return c;
}

s32 func_020bbaf8(Unk020ba6f4 *a, u8 *b) {
    s32 c;
    s32 d;
    c = (func_020bc094(a) + 7) / 8;
    d = c - 1;
    if (c > 0) {
        do {
            *b = a->mUnk_00[d / 4] >> ((d % 4) * 8);
            b++;
        } while (d-- > 0);
    }
    return c;
}

s32 func_020bbaa4(Unk020ba6f4 *a, Unk020ba6f4 *b) {
    s32 c = a->mUnk_04 - b->mUnk_04;
    u32 *e;
    u32 *f;
    if (c != 0) {
        return c;
    }
    c = a->mUnk_04 - 1;
    e = a->mUnk_00;
    f = b->mUnk_00;
    for (; c >= 0; c--) {
        u32 x = e[c];
        u32 y = f[c];
        if (x != y) {
            if (x > y) {
                return 1;
            }
            return -1;
        }
    }
    return 0;
}

s32 func_020bba08(Unk020ba6f4 *a, s32 b) {
    s32 c = b / 32;
    s32 d = b % 32;
    s32 e;
    if (a->mUnk_04 <= c) {
        if (((c + 1) > a->mUnk_08 ? func_020bbdc8(a, c + 1) : a) == 0) {
            return 0;
        }
        for (e = a->mUnk_04; e < c + 1; e++) {
            a->mUnk_00[e] = 0;
        }
        a->mUnk_04 = c + 1;
    }
    a->mUnk_00[c] |= 1 << d;
    return 1;
}

s32 func_020bb998(Unk020ba6f4 *a, s32 b) {
    s32 c;
    s32 d;
    if (b < 0) {
        return 0;
    }
    c = b / 32;
    d = b % 32;
    if (a->mUnk_04 <= c) {
        return 0;
    }
    if ((1 << d) & a->mUnk_00[c]) {
        return 1;
    }
    return 0;
}

u32 func_020bb7b8(u32 *a, u32 *b, s32 c, u32 d) {
    u32 f;
    u32 g;
    u32 e = 0;
    if (c <= 0) {
        return e;
    }
    f = d & 0xffff;
    g = (d >> 16) & 0xffff;
    for (;;) {
        {
            u32 h;
            u32 x;
            u32 y;
            u32 m;
            u32 n;
            u32 l;
            u32 v;
            x = b[0] & 0xffff;
            y = (b[0] >> 16) & 0xffff;
            m = f * y;
            n = g * x + m;
            l = x * f;
            h = y * g;
            if (n < m) {
                h += 0x10000;
            }
            h += n >> 16 & 0xffff;
            l += (n & 0xffff) << 16;
            if (l < ((n & 0xffff) << 16)) {
                h++;
            }
            v = l + e;
            if (v < e) {
                h++;
            }
            v += a[0];
            if (v < a[0]) {
                h++;
            }
            a[0] = v;
            e = h;
        }
        if (c - 1 == 0) {
            break;
        }
        {
            u32 h;
            u32 x;
            u32 y;
            u32 m;
            u32 n;
            u32 l;
            u32 v;
            x = b[1] & 0xffff;
            y = (b[1] >> 16) & 0xffff;
            m = f * y;
            n = g * x + m;
            l = x * f;
            h = y * g;
            if (n < m) {
                h += 0x10000;
            }
            h += n >> 16 & 0xffff;
            l += (n & 0xffff) << 16;
            if (l < ((n & 0xffff) << 16)) {
                h++;
            }
            v = l + e;
            if (v < e) {
                h++;
            }
            v += a[1];
            if (v < a[1]) {
                h++;
            }
            a[1] = v;
            e = h;
        }
        if (c - 2 == 0) {
            break;
        }
        {
            u32 h;
            u32 x;
            u32 y;
            u32 m;
            u32 n;
            u32 l;
            u32 v;
            x = b[2] & 0xffff;
            y = (b[2] >> 16) & 0xffff;
            m = f * y;
            n = g * x + m;
            l = x * f;
            h = y * g;
            if (n < m) {
                h += 0x10000;
            }
            h += n >> 16 & 0xffff;
            l += (n & 0xffff) << 16;
            if (l < ((n & 0xffff) << 16)) {
                h++;
            }
            v = l + e;
            if (v < e) {
                h++;
            }
            v += a[2];
            if (v < a[2]) {
                h++;
            }
            a[2] = v;
            e = h;
        }
        if (c - 3 == 0) {
            break;
        }
        {
            u32 h;
            u32 x;
            u32 y;
            u32 m;
            u32 n;
            u32 l;
            u32 v;
            x = b[3] & 0xffff;
            y = (b[3] >> 16) & 0xffff;
            m = f * y;
            n = g * x + m;
            l = x * f;
            h = y * g;
            if (n < m) {
                h += 0x10000;
            }
            h += n >> 16 & 0xffff;
            l += (n & 0xffff) << 16;
            if (l < ((n & 0xffff) << 16)) {
                h++;
            }
            v = l + e;
            if (v < e) {
                h++;
            }
            v += a[3];
            if (v < a[3]) {
                h++;
            }
            a[3] = v;
            e = h;
        }
        c -= 4;
        if (c == 0) {
            break;
        }
        b += 4;
        a += 4;
    }
    return e;
}

u32 func_020bb618(u32 *a, u32 *b, s32 c, u32 d) {
    u32 g;
    u32 f;
    u32 e = 0;
    u32 x;
    u32 y;
    u32 m;
    u32 n;
    u32 h;
    u32 i;
    if (c <= 0) {
        return e;
    }
    for (;;) {
        u32 j;
        y = (b[0] >> 16) & 0xffff;
        m = (d & 0xffff) * y;
        x = b[0] & 0xffff;
        n = (d >> 16 & 0xffff) * x + m;
        j = x * (d & 0xffff);
        h = y * (d >> 16 & 0xffff);
        if (n < m) {
            h += 0x10000;
        }
        h += n >> 16 & 0xffff;
        j += (n & 0xffff) << 16;
        if (j < ((n & 0xffff) << 16)) {
            h++;
        }
        j = (u32) (j + e);
        if (j < e) {
            h++;
        }
        a[0] = j;
        e = h;
        if (c - 1 == 0) {
            break;
        }
        i = (b[1] >> 16) & 0xffff;
        m = (d & 0xffff) * i;
        x = b[1] & 0xffff;
        n = (d >> 16 & 0xffff) * x + m;
        j = x * (d & 0xffff);
        f = i * (d >> 16 & 0xffff);
        if (n < m) {
            f += 0x10000;
        }
        f += n >> 16 & 0xffff;
        j += (n & 0xffff) << 16;
        if (j < ((n & 0xffff) << 16)) {
            f++;
        }
        j += e;
        a[1] = j;
        if (j < e) {
            f++;
        }
        e = f;
        if (c - 2 == 0) {
            break;
        }
        i = (b[2] >> 16) & 0xffff;
        m = (d & 0xffff) * i;
        x = b[2] & 0xffff;
        n = (d >> 16 & 0xffff) * x + m;
        j = x * (d & 0xffff);
        f = i * (d >> 16 & 0xffff);
        if (n < m) {
            f += 0x10000;
        }
        f += n >> 16 & 0xffff;
        j += (n & 0xffff) << 16;
        if (j < ((n & 0xffff) << 16)) {
            f++;
        }
        j = (u32) (j + e);
        if (j < e) {
            f++;
        }
        a[2] = j;
        e = f;
        if (c - 3 == 0) {
            break;
        }
        i = (b[3] >> 16) & 0xffff;
        m = (d & 0xffff) * i;
        x = b[3] & 0xffff;
        n = (d >> 16 & 0xffff) * x + m;
        j = x * (d & 0xffff);
        g = i * (d >> 16 & 0xffff);
        if (n < m) {
            g += 0x10000;
        }
        g += n >> 16 & 0xffff;
        j += (n & 0xffff) << 16;
        if (j < ((n & 0xffff) << 16)) {
            g++;
        }
        j += e;
        a[3] = j;
        if (j < e) {
            g++;
        }
        e = g;
        c -= 4;
        if (c == 0) {
            break;
        }
        b += 4;
        a += 4;
    }
    return e;
}

void func_020bb4c4(u32 *a, u32 *b, s32 c) {
    u32 x;
    u32 y;
    u32 m;
    u32 l;
    u32 h;
    if (c <= 0) {
        return;
    }
    for (;;) {
        x = b[0] & 0xffff;
        y = (b[0] >> 16) & 0xffff;
        m = x * y;
        l = x * x;
        h = y * y;
        h += ((m & 0xffff8000) >> 15);
        l += ((m & 0xffff) << 17);
        if (l < ((m & 0xffff) << 17)) {
            h++;
        }
        a[0] = l;
        a[1] = h;
        if (c - 1 == 0) {
            break;
        }
        x = b[1] & 0xffff;
        y = (b[1] >> 16) & 0xffff;
        m = x * y;
        l = x * x;
        h = y * y;
        h += ((m & 0xffff8000) >> 15);
        l += ((m & 0xffff) << 17);
        if (l < ((m & 0xffff) << 17)) {
            h++;
        }
        a[2] = l;
        a[3] = h;
        if (c - 2 == 0) {
            break;
        }
        x = b[2] & 0xffff;
        y = (b[2] >> 16) & 0xffff;
        m = x * y;
        l = x * x;
        h = y * y;
        h += ((m & 0xffff8000) >> 15);
        l += ((m & 0xffff) << 17);
        if (l < ((m & 0xffff) << 17)) {
            h++;
        }
        a[4] = l;
        a[5] = h;
        if (c - 3 == 0) {
            break;
        }
        x = b[3] & 0xffff;
        y = (b[3] >> 16) & 0xffff;
        m = x * y;
        l = x * x;
        h = y * y;
        h += ((m & 0xffff8000) >> 15);
        l += ((m & 0xffff) << 17);
        if (l < ((m & 0xffff) << 17)) {
            h++;
        }
        a[6] = l;
        a[7] = h;
        c -= 4;
        if (c == 0) {
            break;
        }
        b += 4;
        a += 8;
    }
}

u32 func_020bb374(u32 *a, u32 *b, u32 *c, s32 d) {
    u32 e;
    u32 x;
    u32 y;
    u32 z;
    if (d <= 0) {
        return 0;
    }
    e = 0;
    do {
        x = b[0] + e;
        e = x < e ? 1 : 0;
        y = x + c[0];
        e += y < x ? 1 : 0;
        a[0] = y;
        if (d - 1 <= 0) {
            break;
        }
        x = b[1] + e;
        e = x < e ? 1 : 0;
        y = x + c[1];
        a[1] = y;
        e += y < x ? 1 : 0;
        if (d - 2 <= 0) {
            break;
        }
        x = b[2] + e;
        e = x < e ? 1 : 0;
        y = x + c[2];
        a[2] = y;
        e += y < x ? 1 : 0;
        if (d - 3 <= 0) {
            break;
        }
        x = b[3] + e;
        e = x < e ? 1 : 0;
        y = x + c[3];
        a[3] = y;
        e += y < x ? 1 : 0;
        d -= 4;
        if (d <= 0) {
            break;
        }
        b += 4;
        c += 4;
        a += 4;
    } while (1);
    return e;
}

u32 func_020bb260(u32 *a, u32 *b, u32 *c, s32 d) {
    u32 e;
    u32 x;
    u32 y;
    if (d <= 0) {
        return 0;
    }
    e = 0;
    do {
        x = b[0];
        y = c[0];
        a[0] = x - y - e;
        if (x != y) {
            e = x < y ? 1 : 0;
        }
        if (d - 1 <= 0) {
            break;
        }
        x = b[1];
        y = c[1];
        a[1] = x - y - e;
        if (x != y) {
            e = x < y ? 1 : 0;
        }
        if (d - 2 <= 0) {
            break;
        }
        x = b[2];
        y = c[2];
        a[2] = x - y - e;
        if (x != y) {
            e = x < y ? 1 : 0;
        }
        if (d - 3 <= 0) {
            break;
        }
        x = b[3];
        y = c[3];
        a[3] = x - y - e;
        if (x != y) {
            e = x < y ? 1 : 0;
        }
        d -= 4;
        if (d <= 0) {
            break;
        }
        b += 4;
        c += 4;
        a += 4;
    } while (1);
    return e;
}

s32 func_020bb15c(Unk020ba6f4 *a, Unk020ba6f4 *b, s32 c) {
    s32 d = c / 32;
    s32 e;
    s32 k;
    s32 f;
    u32 *g;
    u32 *h;
    u32 i;
    u32 j;
    if (((b->mUnk_04 + d + 1) > a->mUnk_08 ? func_020bbdc8(a, b->mUnk_04 + d + 1) : a) == 0) {
        return 0;
    }
    a->mUnk_0c = b->mUnk_0c;
    e = c % 32;
    g = b->mUnk_00;
    h = a->mUnk_00;
    h[b->mUnk_04 + d] = 0;
    k = 32 - e;
    if (e == 0) {
        for (f = b->mUnk_04 - 1; f >= 0; f--) {
            h[d + f] = g[f];
        }
    } else {
        for (f = b->mUnk_04 - 1; f >= 0; f--) {
            i = g[f];
            j = h[d + f + 1];
            j |= i >> k;
            h[d + f + 1] = j;
            h[d + f] = i << e;
        }
    }
    MI_CpuFill8(h, 0, d << 2);
    a->mUnk_04 = b->mUnk_04 + d + 1;
    func_020bbf4c(a);
    return 1;
}

s32 func_020bb040(Unk020ba6f4 *a, Unk020ba6f4 *b, s32 c) {
    s32 d = c / 32;
    s32 f;
    s32 e = c % 32;
    s32 g;
    u32 *h;
    u32 *i;
    u32 j;
    s32 k;
    f = 32 - e;
    if (d > b->mUnk_04) {
        func_020bbc88(a, 0);
        return 1;
    }
    if (a != b) {
        if ((b->mUnk_04 - d + 2 > a->mUnk_08 ? func_020bbdc8(a, b->mUnk_04 - d + 2) : a) == 0) {
            return 0;
        }
        a->mUnk_0c = b->mUnk_0c;
    }
    h = b->mUnk_00 + d;
    i = a->mUnk_00;
    g = b->mUnk_04 - d;
    a->mUnk_04 = g;
    if (e == 0) {
        for (k = g + 1; k > 0; k--) {
            *i++ = *h++;
        }
    } else {
        j = *h++;
        for (k = 1; k < g; k++) {
            u32 v = j >> e;
            j = *h++;
            *i++ = v | (j << f);
        }
        *i = j >> e;
        i[1] = 0;
    }
    func_020bbf4c(a);
    return 1;
}

s32 func_020baf18(Unk020ba6f4 *a, u32 b) {
    u32 *p;
    u32 c;
    s32 d;
    if (b == 0) {
        return 1;
    }
    if (a->mUnk_0c != 0) {
        if (a->mUnk_04 > 1) {
            s32 r;
            a->mUnk_0c = 0;
            r = func_020badb8(a, b);
            a->mUnk_0c = 1;
            return r;
        }
        p = a->mUnk_00;
        c = p[0];
        if (c > b) {
            p[0] = c - b;
        } else if (c < b) {
            a->mUnk_0c = 0;
            a->mUnk_00[0] = b - c;
        } else {
            a->mUnk_0c = 0;
            a->mUnk_04 = 0;
        }
        return 1;
    }
    if ((a->mUnk_04 + 1 > a->mUnk_08 ? func_020bbdc8(a, a->mUnk_04 + 1) : a) == 0) {
        return 0;
    }
    a->mUnk_00[a->mUnk_04] = 0;
    d = 0;
    do {
        u32 s = b + a->mUnk_00[d];
        a->mUnk_00[d] = s;
        if (b > s) {
            b = 1;
            d++;
        } else {
            break;
        }
    } while (1);
    if (d >= a->mUnk_04) {
        a->mUnk_04 = a->mUnk_04 + 1;
    }
    return 1;
}

s32 func_020badb8(Unk020ba6f4 *a, u32 b) {
    u32 *p;
    u32 c;
    s32 d;
    if (b == 0) {
        return 1;
    }
    if (a->mUnk_0c != 0) {
        s32 r;
        a->mUnk_0c = 0;
        r = func_020baf18(a, b);
        a->mUnk_0c = 1;
        return r;
    }
    if (a->mUnk_04 <= 1) {
        if (a->mUnk_04 == 0) {
            if ((a->mUnk_08 >= 1 ? a : func_020bbdc8(a, 1)) == 0) {
                return 0;
            }
            a->mUnk_00[0] = b;
            a->mUnk_0c = 1;
            a->mUnk_04 = 1;
            return 1;
        }
        p = a->mUnk_00;
        c = p[0];
        if (c == b) {
            a->mUnk_04 = 0;
        } else if (c > b) {
            p[0] = c - b;
        } else {
            a->mUnk_0c = 1;
            a->mUnk_00[0] = b - c;
        }
        return 1;
    }
    d = 0;
    for (;;) {
        p = a->mUnk_00;
        if (p[d] >= b) {
            p[d] = p[d] - b;
            break;
        }
        p[d] = p[d] - b;
        d++;
        b = 1;
    }
    if (a->mUnk_00[d] == 0) {
        if (d == a->mUnk_04 - 1) {
            a->mUnk_04 = a->mUnk_04 - 1;
        }
    }
    return 1;
}
