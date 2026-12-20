#include "main/code_020b2148.h"
#include "main/code_020b23ec.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: size: the loops hold the head and the walk pointer in r2, r3, ip, lr with r4 saved, where this
// uses ip, lr, r2, r3 and no r4; 8 bytes larger
u32 func_020b2380(Unk020b2624 *a) {
    u32 *t = a->mUnk_00;
    u32 *p = 0;
    u32 *l;
    u32 *q;
    u32 x;
    if (t != 0) {
        do {
            l = p;
            q = t;
            if (t != p) {
                do {
                    l = q;
                    q = (u32 *) (*q & ~3);
                } while (q != p);
            }
            p = l;
        } while (p != t);
    }
    x = *a->mUnk_04;
    if (x == 0) {
        return x;
    }
    do {
        x = *(u32 *) (x & ~3);
    } while (x != 0);
    return x;
}

u32 *func_020b21f8(Unk020b2624 *a, u32 b, s32 c, u32 d, u8 e, u8 f) {
    b = (b + 3) & ~3;
    u32 *n;
    u32 *m;
    u32 *o;
    u32 t;
    u32 g;
    if (b > func_020b2598(a, d)) {
        return 0;
    }
    if (c != 0) {
        if (e != 0) {
            n = a->mUnk_00;
            m = (u32 *) ((u32) n & ~3);
            if (m != 0) {
                do {
                    t = *m;
                    if ((t & 1) != 0) {
                        if (b == (u32) n - (u32) m - 4) {
                            *m = t & ~1;
                            return m + 1;
                        }
                    }
                    n = m;
                    m = (u32 *) (t & ~3);
                } while (m != 0);
            }
        }
        n = a->mUnk_00;
        g = (u32) (n + 1) + d;
        o = (u32 *) ((g - 1) & ~(d - 1));
        g = f != 0 ? 2 : 0;
        o[-1] = (*n & ~3) | g;
        a->mUnk_00 = (u32 *) ((u32) o + b);
        *a->mUnk_00 = (u32) (o - 1);
        return o;
    }
    if (e != 0) {
        m = a->mUnk_04;
        t = *m;
        if (t != 0) {
            do {
                if ((t & 1) != 0) {
                    if (b == (t & ~3) - (u32) m - 4) {
                        *m = *m & ~1;
                        return m + 1;
                    }
                }
                m = (u32 *) (t & ~3);
                t = *m;
            } while (t != 0);
        }
    }
    n = a->mUnk_04;
    g = (u32) n - b;
    o = (u32 *) (g & ~(d - 1));
    a->mUnk_04 = o - 1;
    g = f != 0 ? 2 : 0;
    *a->mUnk_04 = ((u32) n & ~3) | g;
    return o;
}

// non-matching: size: the first loop re-reads the word at m inside its body (one extra ldr, 4 bytes); the pointer in
// the other branch of the first test is held in ip not r3
void func_020b2148(Unk020b2624 *a, u32 *b) {
    u32 *n = b - 1;
    u32 *m;
    u32 t;
    if (n == (u32 *) *a->mUnk_00) {
        m = (u32 *) (*n & ~3);
        while ((*m & 1) != 0) {
            n = m;
            m = (u32 *) (*n & ~3);
        }
        a->mUnk_00 = n;
        *a->mUnk_00 &= ~3;
    } else if (n == a->mUnk_04) {
        m = (u32 *) (*n & ~3);
        t = *m;
        while ((t & 1) != 0) {
            m = (u32 *) (t & ~3);
            t = *m;
        }
        a->mUnk_04 = m;
        *a->mUnk_04 &= ~3;
    } else {
        *n |= 1;
    }
}
