#include "main/code_020623e4.h"
#include "main/code_0206239c.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_02062280.h"

#pragma thumb on

void func_020625b0(Unk02062244 *a, u32 b, u32 c, s32 d) {
    u32 f = c;
    s32 n;
    u32 i;
    u32 g;
    s32 z = 0;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;

    n = a->mUnk_104;
    if (n > 15) {
        n = 15;
    }
    if (c >= 15) {
        f = (u16) ((s32) c % 15);
        if (f == 0) {
            f = 15;
        }
        if ((s32) b / 15 == (s32) c / 15) {
            if (b < c && f == 1) {
                for (i = 0; i < n; i++) {
                    func_020639a0(a->mUnk_74[i], z, z);
                }
            }
            if (b > c && f == 15) {
                func_020639a0(a->mUnk_74[0], 0, 0);
                for (i = 1; i < n; i++) {
                    func_02063924(a->mUnk_74[i], 3, 0);
                }
            }
        }
    }
    i = 0;
    g = f - 1;
    for (; i < n; i++) {
        func_02029f5c(a->mUnk_b0[i], z0);
        func_02029f5c(a->mUnk_74[i], z1);
        if (i >= f) {
            func_020639a0(a->mUnk_74[i], a->mUnk_14f, d);
        } else if (i == g) {
            func_02063924(a->mUnk_74[i], z2, d);
        } else {
            func_02063924(a->mUnk_74[i], 3, d);
        }
    }
    for (; i < 15; i++) {
        func_02029f5c(a->mUnk_b0[i], 1);
        func_02029f5c(a->mUnk_74[i], 1);
    }
    func_0202a148(a->mUnk_60, (s32) c / 10 + 1);
    func_0202a148(a->mUnk_64, (s32) c % 10 + 1);
}

// non-matching: regs, sched: from +0x114 the shift lsls r0, r6, #2 comes after the ldrb of the counter byte and the
// byte is in r1; the shifted index is in r0; the compares and the ldrsb at +0x11e, +0x136, +0x14e and +0x166 use r0 and
// r1 swapped
void func_020623e4(Unk02062244 *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    s32 h;

    if (a->mUnk_74[0] == 0) {
        return;
    }
    if (b != 0) {
        g = func_0206239c(a, (u16) (b - 1));
    } else {
        g = func_0206239c(a, 0);
    }
    if (g == 2) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 2;
        e = f + 18;
    } else if (g == 3) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 194;
        e = f + 2;
    } else if (g >= 4) {
        k = (g - 4) * 64;
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 0x102 + k;
        e = f + 194 + k;
    } else if (g == 1) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 50;
        e = f + 18;
    } else {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 34;
        e = f + 18;
    }
    if (c != 0) {
        func_020b6674(data_020f5008, 55, d, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 50, 14);
        func_020b6674(data_020f5008, 55, e, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 18, 14);
        func_020b6674(data_020f5008, 55, a->mUnk_40->mUnk_0c->mUnk_00 + 162,
                      *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 34, 14);
        func_020b6674(data_020f5008, 55, a->mUnk_40->mUnk_0c->mUnk_00 + 242,
                      *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 66, 14);
    }
    if (a->mUnk_14f != 0) {
        a->mUnk_14b = 0;
    }
    j = g * 4;
    h = a->mUnk_14b;
    if (h >= (data_020e7da8 + 3)[j]) {
        a->mUnk_14b = 0;
    } else {
        if (h == 0) {
            c = 1;
        } else if (a->mUnk_14b == data_020e7da8[j]) {
            if (g >= 3) {
                d += 16;
            } else {
                d += 64;
            }
            c = 1;
        } else if (h == (data_020e7da8 + 1)[j]) {
            if (g >= 3) {
                d += 32;
            } else {
                d += 128;
            }
            c = 1;
        } else if (h == (data_020e7da8 + 2)[j]) {
            if (g >= 3) {
                d += 16;
            } else {
                d += 64;
            }
            c = 1;
        }
        a->mUnk_14b++;
    }
    if (c != 0) {
        func_020b6674(data_020f5008, 55, d, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 2, 14);
    }
}
