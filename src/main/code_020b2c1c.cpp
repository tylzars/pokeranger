#include "main/code_020b2c1c.h"
#include "main/code_020b0be8.h"
#include "main/code_02001afc.h"
#include "main/code_0209b7a8.h"
#include "main/code_020569d0.h"
#include "card_backup_identify_and_requests.h"

#pragma thumb on

#pragma optimization_level 0
s32 func_020b3afc(Unk020b4178 *a) {
    s32 r;
    s32 x;
    s32 y;
    r = func_020b3b5c(a);
    if (r != 0) {
        return r;
    }
    x = func_020b2f98(a, 0);
    if (func_020b2cc4(data_020f4fd8, x, a->mUnk_04, a->mUnk_08) != 0) {
        y = func_020b2f98(a, 1);
        if (func_020b2cc4(data_020f4fd8, y, a->mUnk_04, a->mUnk_08) != 0) {
            return 0;
        }
        return 5;
    }
    return 5;
}

// non-matching: size: the copy of the local to the pointer (c, the u16 members) is a member-by-member sequence of
// ldr/str, ldrh/strh at +0x60 to +0x8e; the other side has ldmia/stmia of two pairs and two ldr/str; 20 bytes larger
s32 func_020b3a50(Unk020b4178 *a, u32 b, u32 c, u32 d, u32 e, u32 *f, u16 g, Unk020b4058 *h, ...) {
    u8 k;
    Unk020b4058 l;
    l.mUnk_00 = func_020b3c74(a);
    l.mUnk_04 = c;
    k = func_020b3bcc(a, (Unk020b3bccA *) &l.mUnk_0c, (Unk020b3bccB *) &l.mUnk_08);
    if (k == 0) {
        return 7;
    }
    if (e < ~1U) {
        e++;
    }
    l.mUnk_10 = e;
    if (d < 0xffff) {
        d++;
    }
    l.mUnk_0e = d;
    l.mUnk_14 = g;
    if (h != 0) {
        *h = l;
    }
    *f = func_020b3560(a, &l);
    if (func_020b2cc4(data_020f4fd8, b, &l, 24) == 0) {
        return 5;
    }
    return 0;
}

s32 func_020b39d4(Unk020b4178 *a, Unk020b3d7c *b, void *c, u32 d, u32 e, ...) {
    s32 y;
    func_020b3504(a, e, b->mUnk_24, c);
    y = b->mUnk_20 + func_020b2f34(a, b, d, 1) + 24;
    if (func_020b2cc4(data_020f4fd8, y, c, b->mUnk_24) == 0) {
        return 5;
    }
    if ((b->mUnk_1c & 1) != 0) {
        y = b->mUnk_20 + func_020b2f34(a, b, d, 0);
        if (func_020b2cc4(data_020f4fd8, y, c, b->mUnk_24) == 0) {
            return 5;
        }
    }
    return 0;
}

s32 func_020b3998(Unk020b392c *a, ...) {
    Unk020b392c *b = a;
    s32 r;
    if (b->mUnk_0c == 0) {
        return 1;
    }
    if (func_020cf5cc() == 0) {
        r = func_020b3afc(data_020f4fdc);
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}

void func_020b3974(Unk020b392c *a, ...) {
    Unk020b392c *b = a;
    if (func_020b3998(b) != 0) {
        b->mUnk_10 = 0;
    } else {
        b->mUnk_10 = 4;
    }
}

// non-matching: order: the pool load of data_020f4fd8 and its ldr come before the pool load of the callback and the two
// stack stores (str at +0x14 and +0x16); here the callback load and stack stores come first
void func_020b392c(Unk020b392c *a) {
    Unk020b392c *b = a;
    if (b->mUnk_08 != 0) {
        b->mUnk_10 = 3;
        func_020b2c1c(data_020f4fd8, b->mUnk_04, (void *) b->mUnk_00, b->mUnk_08, (void (*)(void *, ...)) func_020b3974,
                      a);
    } else if (func_020b3998(b) != 0) {
        b->mUnk_10 = 0;
    } else {
        b->mUnk_10 = 4;
    }
}

// non-matching: frame, order: the ldr of data_020f4fd8 into r0 and its dereference come before the callback pool load
// and the two stack stores; here the callback load and the stack stores (at +0x7c and +0x80) come first
void func_020b3888(Unk020b4178 *a, Unk020b3d7c *b, void *c, u32 d, u32 e, u8 f, ...) {
    s32 y;
    s32 z;
    a->mUnk_40.mUnk_11 = 2;
    y = b->mUnk_20 + func_020b2f34(a, b, d, 1) + 24;
    if ((b->mUnk_1c & 1) != 0) {
        a->mUnk_40.mUnk_00 = (s32) c;
        a->mUnk_40.mUnk_04 = b->mUnk_20 + func_020b2f34(a, b, d, 0);
        a->mUnk_40.mUnk_08 = b->mUnk_24;
    } else {
        a->mUnk_40.mUnk_08 = 0;
    }
    z = b->mUnk_24;
    if (f != 0) {
        a->mUnk_40.mUnk_0c = 1;
    } else {
        a->mUnk_40.mUnk_0c = 0;
    }
    func_020b3504(a, e, z, c);
    a->mUnk_40.mUnk_10 = 2;
    func_020b2c1c(data_020f4fd8, y, c, z, (void (*)(void *, ...)) func_020b392c, &a->mUnk_40);
}

s32 func_020b37e4(Unk020b4178 *a, Unk020b3d7c *b, u32 *c, u32 *d, u32 *e, ...) {
    u32 m = 0;
    u32 n = ~1U;
    u32 p;
    s32 r;
    Unk020b4058 l;
    u32 f = 0;
    u32 i;
    for (i = 0; i < b->mUnk_1e; i++) {
        r = func_020b40e8(a, b, &l, i);
        if (r == 0) {
            if (l.mUnk_00 == 0) {
                n = 0;
                p = i;
                f = 1;
            } else {
                func_020b3560(a, &l);
                if (l.mUnk_14 != 1) {
                    n = 0;
                    p = i;
                    f = 1;
                } else {
                    if (m < l.mUnk_10) {
                        m = l.mUnk_10;
                    }
                    if (n > l.mUnk_10) {
                        n = l.mUnk_10;
                        p = i;
                        *c = l.mUnk_0e;
                        f = 1;
                    }
                }
            }
        }
    }
    if (f != 0) {
        *e = m;
        *d = p;
    } else {
        r = 9;
    }
    return r;
}

s32 func_020b3674(Unk020b4178 *a, Unk020b3d7c *b, void *c, u8 d, u8 e, Unk020b4058 *f, ...) {
    s32 s;
    s32 x1;
    s32 x2;
    u32 g;
    u32 i;
    u32 h;
    s32 r;
    u32 n;
    s32 j;
    s32 k;
    s32 m;
    s32 o;
    s = func_020b4178(a, 0);
    if (s != 0) {
        s = func_020b4178(a, 1);
        if (s != 0) {
            s = func_020b3354(a);
            if (s != 0) {
                return s;
            }
            return 9;
        }
        x1 = func_020b2f98(a, 0);
        if (func_020b2cc4(data_020f4fd8, x1, a->mUnk_04, a->mUnk_08) == 0) {
            return 5;
        }
    } else {
        s = func_020b4178(a, 1);
        if (s != 0) {
            s = func_020b4178(a, 0);
            if (s != 0) {
                return s;
            }
            x2 = func_020b2f98(a, 1);
            if (func_020b2cc4(data_020f4fd8, x2, a->mUnk_04, a->mUnk_08) == 0) {
                return 5;
            }
        }
    }
    r = func_020b37e4(a, b, &g, &h, &i);
    if (r != 0) {
        return r;
    }
    j = GetCRC16(0, c, b->mUnk_24);
    k = b->mUnk_20 + func_020b2f34(a, b, h, 1);
    m = func_020b3a50(a, k, j, g, i, &n, 1, f);
    if (m != 0) {
        return 5;
    }
    if (d == 0) {
        o = func_020b39d4(a, b, c, h, n);
        if (o != 0) {
            return o;
        }
    } else if (e != 0) {
        func_020b3c88(a, b, c, h, n, 0);
        a->mUnk_3d = h;
    } else {
        func_020b3888(a, b, c, h, n, 0);
    }
    return 0;
}

s32 func_020b3648(Unk020b4178 *a, Unk020b3d7c *b, void *c, ...) {
    s32 r;
    r = func_020b3d04(a, b, (u8 *) c, a->mUnk_3d);
    a->mUnk_3d = 0xff;
    return r;
}

static inline u32 func_020b3504_inline(u32 *s) {
    *s = *s * 0x5d588b65;
    return *s;
}

// non-matching: regs, order: the ands with the mask comes before the second reload of the word at sp+4 and the lsrs;
// the ldr of the word at [r4] follows them; here the ldr of [r4], the lsrs and the ands come in another order
void func_020b35f0(void *a, u32 b, u32 c, u32 *d, ...) {
    u32 s[2];
    u32 *p;
    u32 i;
    s[0] = b;
    s[1] = b;
    p = d;
    for (i = 0; i < c / 4; i++) {
        *p ^= (func_020b3504_inline(&s[1]) >> 16) | (func_020b3504_inline(&s[1]) & 0xffff0000);
        p++;
    }
}

void func_020b35b8(Unk020b4178 *a, Unk020b3b5c *b) {
    u32 x;
    u32 y;
    x = a->mUnk_08 - 16;
    y = (u32) b + 16;
    func_020b35f0(a, b->mUnk_0c, x, (u32 *) y);
    a->mUnk_3c = a->mUnk_3c == 0;
}

// non-matching: size: the ands with the mask comes before the second reload of the word at sp+4 and the lsrs; the ldr
// of the word at [r4] follows them; here the ldr of [r4], the lsrs and the ands come in another order; the str at +0xe
// stores the value reloaded from sp+0 where the other side reuses the register; 4 bytes larger
u32 func_020b3560(void *a, Unk020b4058 *b, ...) {
    u32 s[2];
    u32 n;
    u32 *p;
    u32 i;
    s[1] = s[0] = b->mUnk_00;
    p = &b->mUnk_04;
    n = 5;
    for (i = 0; i < n; i++) {
        *p ^= (func_020b3504_inline(&s[1]) >> 16) | (func_020b3504_inline(&s[1]) & 0xffff0000);
        p++;
    }
    return s[1];
}

// non-matching: regs, order: the ands with the mask comes before the second reload of the word at sp+4 and the lsrs;
// the ldr of the word at [r4] follows them; here the ldr of [r4], the lsrs and the ands come in another order
u32 func_020b3504(void *a, u32 b, u32 c, void *d, ...) {
    u32 s[2];
    u32 *p;
    u32 i;
    s[0] = b;
    s[1] = b;
    p = (u32 *) d;
    for (i = 0; i < c / 4; i++) {
        *p ^= (func_020b3504_inline(&s[1]) >> 16) | (func_020b3504_inline(&s[1]) & 0xffff0000);
        p++;
    }
    return s[1];
}

Unk020b4178 *func_020b34c8(Unk020b4178 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_3c = 0;
    a->mUnk_3d = 0xff;
    data_020f4fdc = a;
    a->mUnk_40.mUnk_10 = 0;
    a->mUnk_40.mUnk_11 = 0;
    return a;
}

Unk020b4178 *func_020b34a8(Unk020b4178 *a) {
    if (a->mUnk_04 != 0) {
        func_020b0e6c(data_020f1870, 0, (s32) a->mUnk_04);
    }
    return a;
}

s32 func_020b33e8(Unk020b4178 *a, Unk02001c50B *b) {
    u32 x;
    s32 r;
    if (a->mUnk_04 != 0) {
        return 0;
    }
    if (((s8 *) b)[0] != 0) {
        func_020b2e8c(a, a->mUnk_0c, (const char *) b, 8);
    } else {
        func_020b2e8c(a, a->mUnk_0c, data_020f1124, 8);
    }
    if (((s8 *) b)[8] != 0) {
        func_020b2e8c(a, a->mUnk_2c, (const char *) b + 8, 4);
    } else {
        func_020b2e8c(a, a->mUnk_2c, data_020f1130, 4);
    }
    a->mUnk_00 = b->mUnk_00[4];
    x = a->mUnk_00 * 48 + 32;
    func_020b2dec(data_020f4fd8, b->mUnk_00[3]);
    a->mUnk_08 = func_020b30ac(a, x);
    a->mUnk_04 = (Unk020b3b5c *) func_020b0e98(data_020f1870, 0, a->mUnk_08);
    r = func_020b4178(a, 0);
    if (r != 0) {
        r = func_020b4178(a, 1);
    }
    return r;
}

void func_020b33d4(void *a, Unk020b3d7c *b) {
    func_020d342c(b, 0, 48);
    b->mUnk_00 = 0;
}

s32 func_020b3354(Unk020b4178 *a) {
    Unk020b3b5c *b = a->mUnk_04;
    Unk020b3d7c *e;
    u32 i;
    s32 r;
    a->mUnk_3c = 0;
    if (b == 0) {
        return 8;
    }
    func_020b2e8c(a, b, a->mUnk_0c, 8);
    func_020b2e8c(a, b->mUnk_08, a->mUnk_2c, 4);
    b->mUnk_1e = 0;
    b->mUnk_1c = a->mUnk_00;
    b->mUnk_1a = 0;
    e = func_020b3040(a);
    for (i = 0; i < a->mUnk_00; i++) {
        func_020b33d4(a, &e[i]);
    }
    r = func_020b3afc(a);
    return r;
}

Unk020b3d7c *func_020b3318(Unk020b4178 *a, ...) {
    Unk020b3d7c *e = func_020b3040(a);
    u32 i;
    for (i = 0; i < a->mUnk_00; i++) {
        if (e[i].mUnk_00 == 0) {
            return &e[i];
        }
    }
    return 0;
}

s32 func_020b31a8(Unk020b4178 *a, const char *b, u32 c, void *d, u32 e, u16 f, u8 g, Unk020b4058 *h, ...) {
    Unk020b3d7c *t;
    u32 x;
    u32 y;
    u32 i;
    u32 z;
    u32 o1;
    s32 r;
    s32 v1;
    s32 z2;
    u32 o2;
    s32 r2;
    s32 r3;
    s32 r4;
    t = func_020b3318(a);
    if (t != 0) {
        x = func_020b30ac(a, c + 24);
        if ((f & 1) != 0) {
            x += func_020b30ac(a, c);
        }
        if (e > 1) {
            x *= e;
        }
        y = func_020b2fbc(a, x);
        if (y == 0) {
            return 11;
        }
        func_020b2e8c(a, t, b, 28);
        t->mUnk_1c = f;
        t->mUnk_1e = e;
        t->mUnk_20 = y;
        t->mUnk_24 = c;
        t->mUnk_28 = x;
        t->mUnk_2c = 0;
        for (i = 1; i < e; i++) {
            z = t->mUnk_20 + func_020b2f34(a, t, i, 1);
            r = func_020b3a50(a, z, 0, 0, i, &o1, 0, h);
            if (r != 0) {
                return r;
            }
        }
        v1 = GetCRC16(0, d, t->mUnk_24);
        z2 = t->mUnk_20 + func_020b2f34(a, t, 0, 1);
        r2 = func_020b3a50(a, z2, v1, 0, e, &o2, 1, h);
        if (r2 != 0) {
            return r2;
        }
        if (g == 0) {
            r3 = func_020b39d4(a, t, d, 0, o2);
            if (r3 != 0) {
                return r3;
            }
            r4 = func_020b3afc(a);
            return r4;
        } else {
            func_020b3888(a, t, d, 0, o2, 1);
            return 0;
        }
    } else {
        return 10;
    }
}

s32 func_020b3150(Unk020b4178 *a, Unk020b3d7c *b, ...) {
    s32 z;
    u32 o;
    s32 r;
    u32 i;
    for (i = 0; i < b->mUnk_1e; i++) {
        z = func_020b2f34(a, b, i, 1) + b->mUnk_20;
        r = func_020b3a50(a, z, 0, 0, i, &o, 0, 0);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

Unk020b3d7c *func_020b310c(Unk020b4178 *a, const char *b, ...) {
    Unk020b3d7c *e = func_020b3040(a);
    u32 i;
    for (i = 0; i < a->mUnk_00; i++) {
        if (func_020d57d8(&e[i], b, 28) == 0) {
            return &e[i];
        }
    }
    return 0;
}

s32 func_020b30e8(Unk020b4178 *a, Unk020b3b5c *b, ...) {
    if (func_020d57d8(b, a->mUnk_0c, 8) != 0) {
        return 1;
    }
    return 0;
}

u32 func_020b30ac(void *a, u32 b, ...) {
    u32 s;
    u32 c;
    s = func_020cfc48(data_020f4fd8);
    c = b / s;
    if (b % s != 0) {
        c++;
    }
    c = c * s;
    b = c;
    return b;
}

u32 func_020b3080(Unk020b4178 *a, Unk020b3b5c *b, ...) {
    u32 x;
    u8 *p;
    u32 c;
    x = a->mUnk_08 - 20;
    p = (u8 *) b + 20;
    c = GetCRC16(0, p, x);
    return c;
}

Unk020b3b5c *func_020b3058(Unk020b4178 *a) {
    Unk020b3b5c *b = a->mUnk_04;
    if (b != 0) {
        if (a->mUnk_3c != 0) {
            func_020b35b8(a, b);
        }
        return b;
    }
    return 0;
}

Unk020b3d7c *func_020b3040(Unk020b4178 *a, ...) {
    u8 *r = (u8 *) func_020b3058(a);
    r += 32;
    return (Unk020b3d7c *) r;
}

u32 func_020b2fbc(Unk020b4178 *a, u32 b, ...) {
    Unk020b3d7c *e;
    u32 m;
    u32 t;
    u32 i;
    e = func_020b3040(a);
    m = a->mUnk_08 * 2;
    for (i = 0; i < a->mUnk_00; i++) {
        if (e[i].mUnk_00 != 0) {
            t = e[i].mUnk_20 + e[i].mUnk_28;
            if (t > m) {
                if ((data_020f4fd8->mUnk_00 != 0 ? CARD_GetBackupTotalSize() : 0) < t + b) {
                    return 0;
                }
                m = t;
            }
        }
    }
    return m;
}

// non-matching: size: the b.n to the next instruction after the last case body (at +0x1a) is missing; 2 bytes smaller
s32 func_020b2f98(Unk020b4178 *a, s32 b, ...) {
    u32 r = 0;
    switch (b) {
        case 0:
            r = 0;
            break;
        case 1:
            r = a->mUnk_08;
            break;
    }
    return r;
}

s32 func_020b2f34(Unk020b4178 *a, Unk020b3d7c *b, s32 c, u8 d, ...) {
    u32 s;
    u32 u;
    s32 r;
    s = func_020b30ac(a, b->mUnk_24 + 24);
    u = s;
    if ((b->mUnk_1c & 1) != 0) {
        u += func_020b30ac(a, b->mUnk_24);
    }
    switch (c) {
        case 0:
            r = 0;
            break;
        case 1:
            r = u;
            break;
        default:
            r = u * c;
            break;
    }
    if (d == 0) {
        r += s;
    }
    return r;
}

s32 func_020b2ed4(Unk020b4178 *a) {
    s32 r5;
    switch (a->mUnk_40.mUnk_10) {
        case 0:
            r5 = func_020cf5cc();
            if (r5 == 0) {
                return 0;
            }
            switch (a->mUnk_40.mUnk_11) {
                case 2:
                    return 5;
                case 1:
                    return 4;
                default:
                    return 8;
            }
            break;
        case 4:
            switch (a->mUnk_40.mUnk_11) {
                case 2:
                    return 5;
                case 1:
                    return 4;
                default:
                    return 8;
            }
            break;
        default:
            return 1;
    }
}

void *func_020b2e8c(void *a, void *b, const char *c, u32 d, ...) {
    u32 f = 0;
    u32 i;
    for (i = 0; i < d; i++) {
        if (f == 0) {
            if (c[0] == 0) {
                f = 1;
            }
            ((char *) b)[i] = *c++;
        } else {
            ((char *) b)[i] = 0;
        }
    }
    return b;
}

static inline void func_020b2e54_inline(Unk020f4fd8 *p) {
    if (p->mUnk_08 != 0) {
        p->mUnk_08(p->mUnk_0c);
    }
}

void func_020b2e54() {
    func_020cf56c(data_020f4fd8->mUnk_04);
    data_020f4fd8->mUnk_06 &= ~1;
    func_020b2e54_inline(data_020f4fd8);
}

Unk020f4fd8 *func_020b2e34(Unk020f4fd8 *a) {
    a->mUnk_00 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    data_020f4fd8 = a;
    return a;
}

void func_020b2e10(Unk020f4fd8 *a) {
    u32 l;
    if (func_020cf5e0() == 0) {
        func_020cff10();
    }
    l = OS_GetLockID();
    a->mUnk_04 = l;
}

void func_020b2dec(Unk020f4fd8 *a, u32 b) {
    u32 r;
    a->mUnk_00 = b;
    func_020cf57c(a->mUnk_04);
    r = func_020cfb00(b);
    func_020cf56c(a->mUnk_04);
}

u8 func_020b2d58(Unk020f4fd8 *a, s32 b, void *c, s32 d, ...) {
    s32 e;
    func_020cf57c(a->mUnk_04);
    switch (a->mUnk_00) {
        case 0x901:
        case 0xd01:
            e = func_020cfc70((u32) b, (u32) c, d, 0, 0, 0, 6, 1, 0);
            break;
        case 0x1202:
            e = func_020cfc70((u32) b, (u32) c, d, 0, 0, 0, 6, 1, 0);
            break;
        default:
            e = 0;
            break;
    }
    func_020cf56c(a->mUnk_04);
    if (e != 0) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: the b.n to the next instruction after the last case body (at +0x6a) is missing; 2 bytes
// smaller, pool words move by 4
s32 func_020b2cc4(Unk020f4fd8 *a, s32 b, void *c, s32 d, ...) {
    s32 e;
    func_020cf57c(a->mUnk_04);
    switch (a->mUnk_00) {
        case 0x901:
        case 0xd01:
            e = func_020cfc70((u32) c, b, d, 0, 0, 0, 8, 10, 2);
            break;
        case 0x1202:
            e = func_020cfc70((u32) c, b, d, 0, 0, 0, 7, 10, 2);
            break;
    }
    func_020cf56c(a->mUnk_04);
    if (e != 0) {
        return 1;
    }
    return 0;
}

// non-matching: frame, order: the b.n to the next instruction after the last case body (at +0x84) is missing; 2 bytes
// smaller
void func_020b2c1c(Unk020f4fd8 *a, s32 b, void *c, s32 d, void (*e)(void *, ...), void *f, ...) {
    if ((a->mUnk_06 & 1) != 0) {
        func_020cfaf4();
    }
    func_020cf57c(a->mUnk_04);
    a->mUnk_06 |= 1;
    switch (a->mUnk_00) {
        case 0x901:
        case 0xd01:
            func_020cfc70((u32) c, b, d, func_020b2e54, 0, 1, 8, 10, 2);
            break;
        case 0x1202:
            func_020cfc70((u32) c, b, d, func_020b2e54, 0, 1, 7, 10, 2);
            break;
    }
    a->mUnk_08 = e;
    a->mUnk_0c = f;
}
