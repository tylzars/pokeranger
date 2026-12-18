#include "main/code_020b23ec.h"

#pragma thumb off
#pragma optimize_for_size off

s32 func_020b25c8(Unk020b2624 *a) {
    s32 n = 0;
    u32 *p = (u32 *) (*a->mUnk_00 & ~3);
    u32 x = *p;
    while (x != 0) {
        p = (u32 *) (x & ~3);
        x = *p;
        n++;
    }
    x = *a->mUnk_04;
    while ((x & 3) != 0) {
        p = (u32 *) (x & ~3);
        x = *p;
        n++;
    }
    return n;
}

s32 func_020b2598(Unk020b2624 *a, s32 b) {
    s32 m = b - 1;
    s32 t = (s32) a->mUnk_00 + 8 + b;
    s32 r = (s32) a->mUnk_04 - ((t - 1) & ~m);
    if (r <= 0) {
        r = 0;
    }
    return r;
}

s32 func_020b2530(Unk020b2624 *a) {
    u32 x = *(u32 *) (*a->mUnk_00 & ~3);
    while (x != 0) {
        if (x & 1) {
            return 1;
        }
        x = *(u32 *) (x & ~3);
    }
    x = *a->mUnk_04;
    while (x != 0) {
        if (x & 1) {
            return 1;
        }
        x = *(u32 *) (x & ~3);
    }
    return 0;
}

// non-matching: regs: the bic at +0x10 and the sub at +0x18 use r3 where lr is used; the mov at +0x2c uses ip, r3 where
// ip, lr is used; the second loop holds its pointers in ip, r3, r2 where r3, r2, ip is used
s32 func_020b249c(Unk020b2624 *a, u32 b) {
    u32 x;
    u32 *p = a->mUnk_00;
    u32 *q = (u32 *) (*p & ~3);
    while (q != 0 && (x = *q) != 0) {
        if (b == (u32) p - (u32) q) {
            return 1;
        }
        p = q;
        q = (u32 *) (x & ~3);
    }
    p = a->mUnk_04;
    q = (u32 *) (*p & ~3);
    while (q != 0 && (x = *q) != 0) {
        if (b == (u32) q - (u32) p) {
            return 1;
        }
        p = q;
        q = (u32 *) (x & ~3);
    }
    return 0;
}

s32 func_020b2470(Unk020b2624 *a, u32 b) {
    s32 r = 1;
    u32 *t = (u32 *) (b - 4);
    if (*a->mUnk_00 != (u32) t) {
        if (a->mUnk_04 != t) {
            r = 0;
        }
    }
    return r;
}

s32 func_020b23ec(Unk020b2624 *a, u32 b) {
    u32 *p = a->mUnk_00;
    u32 *q = (u32 *) (*p & ~3);
    while (q != 0) {
        if ((u32) q <= b && b < (u32) p) {
            if ((*q & 1) == 0) {
                return 1;
            }
        }
        p = q;
        q = (u32 *) (*q & ~3);
    }
    u32 *r = a->mUnk_04;
    u32 *s = (u32 *) (*r & ~3);
    while (s != 0) {
        if ((u32) r <= b && b < (u32) s) {
            if (((u32) r & 1) == 0) {
                return 1;
            }
        }
        r = s;
        s = (u32 *) (*s & ~3);
    }
    return 0;
}
