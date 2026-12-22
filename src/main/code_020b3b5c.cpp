#include "main/code_020b3b5c.h"
#include "main/code_020b2c1c.h"
#include "code_020c7d94.h"
#include "cpu_copy_fill_2.h"
#include "code_020cf220.h"

#pragma thumb on
static u32 data_020f4fe0[2];

#pragma optimization_level 0

Unk020b4408 *func_020b446c(Unk020b4408 *a) {
    a->mUnk_00 = 0;
    a->mUnk_0a = 0;
    return a;
}

Unk020b4408 *func_020b4448(Unk020b4408 *a, const char *b) {
    a->mUnk_00 = 0;
    a->mUnk_0a = 0;
    if (b != 0) {
        func_020b4408(a, b);
    }
    return a;
}

s32 func_020b4434(Unk020b4408 *a) {
    if (a->mUnk_00 != 0) {
        return 1;
    }
    return 0;
}

s32 func_020b4408(Unk020b4408 *a, const char *b, ...) {
    a->mUnk_00 = func_020b310c(data_020f4fdc, b);
    if (a->mUnk_00 != 0) {
        return 1;
    }
    return 0;
}

u32 func_020b43f4(Unk020b4408 *a) {
    if (a->mUnk_00 != 0) {
        return a->mUnk_00->mUnk_24;
    }
    return 0;
}

s32 func_020b43c8(Unk020b4408 *a) {
    s32 b;
    if (a->mUnk_00 != 0) {
        b = func_020b4130(data_020f4fdc, a->mUnk_00);
        if (b == 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_020b4384(Unk020b4408 *a, void *e, ...) {
    s32 b;
    Unk020b4058 c;
    if (a->mUnk_00 != 0) {
        b = func_020b3d7c(data_020f4fdc, a->mUnk_00, e, &c);
        if (b == 0) {
            a->mUnk_0a = 1;
            a->mUnk_04 = c.mUnk_08;
            a->mUnk_08 = c.mUnk_0c;
        }
        return b;
    }
    return 9;
}

enum Unk020b4334A { Unk020b4334A_0 };

static inline s32 func_020b4334_inline(enum Unk020b4334A p, Unk020b4408 *q, void *d, u8 e, u8 f, Unk020b4058 *c) {
    return func_020b3674((Unk020b4178 *) p, q->mUnk_00, d, e, f, c);
}

s32 func_020b4334(Unk020b4408 *a, void *d, u8 e, ...) {
    s32 b;
    Unk020b4058 c;
    if (a->mUnk_00 != 0) {
        b = func_020b4334_inline((enum Unk020b4334A) data_020f4fdc, a, d, e, 0, &c);
        if (b == 0) {
            a->mUnk_0a = 1;
            a->mUnk_04 = c.mUnk_08;
            a->mUnk_08 = c.mUnk_0c;
            return 1;
        }
    }
    return 0;
}

enum Unk020b42e8A { Unk020b42e8A_0 };

static inline s32 func_020b42e8_inline(enum Unk020b42e8A p, Unk020b4408 *q, void *d, u8 e, u8 f, Unk020b4058 *c) {
    return func_020b3674((Unk020b4178 *) p, q->mUnk_00, d, e, f, c);
}

s32 func_020b42e8(Unk020b4408 *a, void *d, ...) {
    s32 b;
    Unk020b4058 c;
    if (a->mUnk_00 != 0) {
        b = func_020b42e8_inline((enum Unk020b42e8A) data_020f4fdc, a, d, 1, 1, &c);
        if (b == 0) {
            a->mUnk_0a = 1;
            a->mUnk_04 = c.mUnk_08;
            a->mUnk_08 = c.mUnk_0c;
            return 1;
        }
    }
    return 0;
}

s32 func_020b42b4(Unk020b4408 *a, void *c, ...) {
    s32 b;
    if (a->mUnk_00 != 0) {
        b = func_020b3648(data_020f4fdc, a->mUnk_00, c);
        if (b == 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_020b4284(Unk020b4408 *a) {
    s32 b;
    if (a->mUnk_00 != 0) {
        b = func_020b3150(data_020f4fdc, a->mUnk_00);
        if (b == 0) {
            a->mUnk_0a = 0;
            return 1;
        }
    }
    return 0;
}

enum Unk020b4224A { Unk020b4224A_0 };

static inline s32 func_020b4224_inline(enum Unk020b4224A p, const char *b, u32 d, void *c, s32 e, u16 f, u8 g,
                                       Unk020b4058 *i) {
    return func_020b31a8((Unk020b4178 *) p, b, d, c, e, f, g, i);
}

s32 func_020b4224(Unk020b4408 *a, const char *b, void *c, u32 d, s32 e, u16 f, u8 g, ...) {
    s32 h;
    Unk020b4058 i;
    h = func_020b4224_inline((enum Unk020b4224A) data_020f4fdc, b, d, c, e, f, g, &i);
    if (h == 0) {
        a->mUnk_00 = func_020b310c(data_020f4fdc, b);
        a->mUnk_0a = 1;
        a->mUnk_04 = i.mUnk_08;
        a->mUnk_08 = i.mUnk_0c;
        return 1;
    }
    return 0;
}

u8 func_020b41fc(Unk020b4178 *a, u16 d, u32 e, void *f, ...) {
    u32 b;
    b = GetCRC16(0, f, e);
    if (b == d) {
        return 1;
    }
    return 0;
}

s32 func_020b4178(Unk020b4178 *a, s32 f, ...) {
    u8 b;
    Unk020b3b5c *c;
    s32 d;
    s32 e;
    d = func_020b2f98(a, f);
    if (func_020b2d58(data_020f4fd8, d, a->mUnk_04, a->mUnk_08) != 0) {
        c = a->mUnk_04;
        a->mUnk_3c = 1;
        if (func_020b30e8(a, c) == 0) {
            func_020b35b8(a, c);
            e = func_020b3080(a, c);
            b = c->mUnk_10 == e;
            if (b != 0) {
                return 0;
            }
            return 6;
        }
        return 2;
    }
    return 4;
}

s32 func_020b4130(Unk020b4178 *a, Unk020b3d7c *b) {
    s32 c;
    s32 d;
    c = func_020b2f34(a, b, 0, 1);
    d = func_020b2d58(data_020f4fd8, b->mUnk_20 + c, data_020f4fe0, 4);
    if (d == 0) {
        return 4;
    }
    return 0;
}

s32 func_020b40e8(Unk020b4178 *a, Unk020b3d7c *b, void *e, s32 f, ...) {
    u8 d;
    s32 c;
    c = func_020b2f34(a, b, f, 1);
    d = func_020b2d58(data_020f4fd8, b->mUnk_20 + c, e, 24);
    if (d == 0) {
        return 4;
    }
    return 0;
}

s32 func_020b40bc(Unk020b4178 *a, s32 b, s32 c, void *d, ...) {
    s32 e;
    e = func_020b2d58(data_020f4fd8, b, d, c);
    if (e == 0) {
        return 4;
    }
    return 0;
}

s32 func_020b4058(Unk020b4178 *a, Unk020b3d7c *b, Unk020b4058 *c, u32 *d, s32 e, ...) {
    s32 f;
    f = func_020b40e8(a, b, c, e);
    if (f != 0) {
        return f;
    }
    if (c->mUnk_00 == 0) {
        return 3;
    }
    if ((c->mUnk_00 & 1) == 0) {
        return 6;
    }
    *d = func_020b3560(a, c);
    if (c->mUnk_14 == 0) {
        return 3;
    }
    if (c->mUnk_14 != 1) {
        return 6;
    }
    return f;
}

s32 func_020b3f84(Unk020b4178 *a, Unk020b3d7c *b, Unk020b4058 *c, void *d, s32 e, s32 f, ...) {
    u8 g;
    s32 h;
    s32 i;
    h = b->mUnk_20 + func_020b2f34(a, b, f, 1);
    i = func_020b40bc(a, h + 24, b->mUnk_24, d);
    if (i == 0) {
        func_020b3504(a, e, b->mUnk_24, d);
        g = func_020b41fc(a, c->mUnk_04, b->mUnk_24, d);
    }
    if (i != 0 || g == 0) {
        if ((b->mUnk_1c & 1) != 0) {
            h = b->mUnk_20 + func_020b2f34(a, b, f, 0);
            i = func_020b40bc(a, h, b->mUnk_24, d);
            if (i != 0) {
                return i;
            }
            func_020b3504(a, e, b->mUnk_24, d);
            g = func_020b41fc(a, c->mUnk_04, b->mUnk_24, d);
            if (g == 0) {
                return 6;
            }
        } else {
            if (i != 0) {
                return i;
            }
            return 6;
        }
    }
    return 0;
}

void func_020b3f44(Unk020b4178 *a, Unk020b3d7c *b, s32 c, ...) {
    u8 e[24];
    s32 d;
    d = b->mUnk_20 + func_020b2f34(a, b, c, 1);
    MI_CpuFill8(e, 0, 24);
    func_020b2cc4(data_020f4fd8, d, e, 24);
}

struct Unk020b3d7cA {
    u32 mUnk_00[4];
    u32 mUnk_10[2];
};

s32 func_020b3d7c(Unk020b4178 *a, Unk020b3d7c *b, void *c, Unk020b4058 *d, ...) {
    s32 e;
    u32 f;
    u32 g;
    s32 h;
    u32 i;
    s32 j;
    u32 k;
    s32 l;
    Unk020b4058 m;
    Unk020b4058 n;
    if (b->mUnk_1e > 1) {
        h = func_020b4058(a, b, &m, &g, 0);
        j = func_020b4058(a, b, &n, &i, 1);
        if (h != 0) {
            if (j != 0) {
                return j;
            }
            e = func_020b3f84(a, b, &n, c, i, 1);
            f = (u32) &n;
            if (e != 0) {
                func_020b3f44(a, b, 1);
            }
        } else if (j != 0) {
            e = func_020b3f84(a, b, &m, c, g, 0);
            f = (u32) &m;
            if (e != 0) {
                func_020b3f44(a, b, 0);
            }
        } else if (m.mUnk_10 > n.mUnk_10) {
            e = func_020b3f84(a, b, &m, c, g, 0);
            if (e != 0) {
                func_020b3f44(a, b, 0);
                e = func_020b3f84(a, b, &n, c, i, 1);
                f = (u32) &n;
                if (e != 0) {
                    func_020b3f44(a, b, 1);
                }
            } else {
                f = (u32) &m;
            }
        } else {
            e = func_020b3f84(a, b, &n, c, i, 1);
            if (e != 0) {
                func_020b3f44(a, b, 1);
                e = func_020b3f84(a, b, &m, c, g, 0);
                f = (u32) &m;
                if (e != 0) {
                    func_020b3f44(a, b, 0);
                }
            } else {
                f = (u32) &n;
            }
        }
    } else {
        l = func_020b4058(a, b, &m, &k, 0);
        if (l != 0) {
            return l;
        }
        f = (u32) &m;
        e = func_020b3f84(a, b, (Unk020b4058 *) f, c, k, 0);
    }
    if (e == 0) {
        if (d != 0) {
            *(Unk020b3d7cA *) d = *(Unk020b3d7cA *) f;
        }
        return 0;
    }
    return e;
}

void func_020b3d58(void *a, ...) {
    Unk020b392c *b = (Unk020b392c *) a;
    if (func_020b3998(b) != 0) {
        b->mUnk_10 = 0;
    } else {
        b->mUnk_10 = 4;
    }
}

s32 func_020b3d04(Unk020b4178 *a, Unk020b3d7c *b, u8 *c, s32 d, ...) {
    s32 e;
    s32 f;
    e = b->mUnk_20 + func_020b2f34(a, b, d, 1);
    e += 24;
    e += b->mUnk_24 - 64;
    f = 64;
    c = c + b->mUnk_24 - 64;
    if (func_020b2cc4(data_020f4fd8, e, c, f) == 0) {
        return 5;
    }
    return 0;
}

enum Unk020b3c88A { Unk020b3c88A_0 };

static inline void func_020b3c88_inline(enum Unk020b3c88A p, s32 g, void *c, s32 h, Unk020b4178 *a) {
    func_020b2c1c((Unk020f4fd8 *) p, g, c, h - 64, func_020b3d58, &a->mUnk_40);
}

void func_020b3c88(Unk020b4178 *a, Unk020b3d7c *b, void *c, s32 d, s32 e, u8 f, ...) {
    s32 g;
    s32 h;
    a->mUnk_40.mUnk_11 = 2;
    g = b->mUnk_20 + func_020b2f34(a, b, d, 1) + 24;
    h = b->mUnk_24;
    if (f != 0) {
        a->mUnk_40.mUnk_0c = 1;
    } else {
        a->mUnk_40.mUnk_0c = 0;
    }
    func_020b3504(a, e, h, c);
    a->mUnk_40.mUnk_10 = 2;
    func_020b3c88_inline((enum Unk020b3c88A) data_020f4fd8, g, c, h, a);
}

u32 func_020b3c74(void *a) {
    return ((u32) OS_GetTick() & ~1) + 1;
}

u8 func_020b3bcc(void *a, Unk020b3bccA *b, Unk020b3bccB *c) {
    s32 d;
    s32 e[4];
    s32 f[4];
    d = func_020cf220(e, f);
    if (d == 0) {
        b->mUnk_00_0 = e[0];
        b->mUnk_00_7 = e[1];
        b->mUnk_00_11 = e[2];
        c->mUnk_00_16 = f[0];
        c->mUnk_00_0 = f[1];
        c->mUnk_00_6 = f[2];
        return 1;
    }
    return 0;
}

s32 func_020b3b5c(Unk020b4178 *a) {
    Unk020b3b5c *b;
    u8 c;
    b = func_020b3058(a);
    if (b == 0) {
        return 8;
    }
    b->mUnk_0c = func_020b3c74(a);
    c = func_020b3bcc(a, &b->mUnk_18, &b->mUnk_14);
    if (c == 0) {
        return 7;
    }
    if (b->mUnk_1a < 0xffff) {
        b->mUnk_1a++;
    }
    b->mUnk_10 = func_020b3080(a, b);
    func_020b35b8(a, b);
    return 0;
}
