#include "itcm/code_01ff97a8.h"
#include "registers.h"
#include "main/code_02007bc4.h"
#include "main/code_02006dbc.h"
#include "main/code_02006fc8.h"
#include "main/code_02005c60.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_0200db4c.h"
#include "main/code_0201233c.h"
#include "main/code_02008c90.h"
#include "main/code_02058084.h"
#include "main/code_02058510.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_02090bfc.h"
#include "main/code_020346f0.h"
#include "code_020c39b8.h"

#pragma thumb off

// non-matching: size, frame: sub sp #76 vs #108; push {r4-r9, sl, fp, lr} vs push {r4-r9, lr}; 0x5fc vs 0x634; the copy
// at +0x1f8: mov r0, sl vs ldm r0, {r0, r1, r2}; the copy at +0x490: beq vs ldm
extern "C" void func_01ff97a8(UnkStruct_02007bc4 *a) {
    Unk02006dbc *p;
    Vec3 q, w, e, f, t, e2, f2;
    Unk0206a318C s;
    s32 b, c, d, g, h, i, j, k, l, m;
    u16 n, n2, n3;

    if (func_02012ac0(a) != 0) {
        return;
    }
    if ((a->mUnk_418 & 0xe000) != 0) {
        return;
    }
    n2 = a->mUnk_40c;
    a->mUnk_94.mUnk_0e = n2;
    a->mUnk_8c |= 0x100;
    p = a->mUnk_6e0;
    if (p != 0) {
        p->mUnk_9a = n2;
        p->mUnk_84 |= 0x100;
    }
    n3 = a->mUnk_40e;
    func_02006fc8(&a->mUnk_08, n3);
    if (a->mUnk_6e0 != 0) {
        func_02006fc8(a->mUnk_6e0, n3);
    }
    b = a->mUnk_702;
    n = a->mUnk_410;
    c = a->mUnk_412;
    if (b != 0) {
        d = (b << 14) / (b + c);
        g = n & 0x3e0;
        h = n & 0x7c00;
        i = n & 0x1f;
        g >>= 5;
        j = h >> 10;
        k = (31 - i) * d;
        l = (31 - g) * d;
        m = (31 - j) * d;
        h = i + (k >> 14);
        i = g + (l >> 14);
        g = j + (m >> 14);
        if (h > 31) {
            h = 31;
        } else if (h < 0) {
            h = 0;
        }
        if (i > 31) {
            i = 31;
        } else if (i < 0) {
            i = 0;
        }
        if (g > 31) {
            g = 31;
        } else if (g < 0) {
            g = 0;
        }
        n = h | (i << 5) | (g << 10);
        if (c > b) {
            c = c & 0xff;
        } else {
            c = b & 0xff;
        }
    }
    a->mUnk_94.mUnk_10 = n;
    a->mUnk_94.mUnk_0c = c;
    a->mUnk_8c |= 0x100;
    p = a->mUnk_6e0;
    if (p != 0) {
        p->mUnk_9c = n;
        p->mUnk_98 = c;
        p->mUnk_84 |= 0x100;
    }
    q = *a->vfunc_130();
    if ((func_02058524(&a->mUnk_2fc, a->vfunc_130()) & 8) != 0) {
        if ((q.z / 0x1000 & 1) > 0) {
            q.y += 0x400;
        }
    }
    t.x = a->mUnk_670;
    t.y = a->mUnk_674;
    t.z = a->mUnk_678;
    func_020b1434(&q, &t);
    w = q;
    d = func_02009ad8(a);
    g = 1;
    h = 0;
    if (a->mUnk_750 == 3) {
        g = h;
    }
    i = func_02058154(&a->mUnk_2fc, &q);
    j = func_02058084((Unk02058450E *) &a->mUnk_2fc, &q);
    k = q.y >> 9;
    l = i - k;
    if (l > 0) {
        a->mUnk_8c |= 2;
        a->mUnk_8a = l;
        a->mUnk_507 = 1;
        if (func_020580d0((Unk02058450E *) &a->mUnk_2fc, &q) != 0) {
            h = 1;
        }
    } else if (g != 0 && (m = j - k) > 0) {
        a->mUnk_8c |= 2;
        a->mUnk_8a = m;
        q.y = -(m << 9);
        a->mUnk_507 = 1;
    } else {
        a->mUnk_8c &= ~2;
        l = a->mUnk_5f0;
        if (l == 7) {
            a->mUnk_507 = 1;
        } else if (l == 45) {
            a->mUnk_507 = 1;
        } else if (l == 29) {
            if ((a->mUnk_604 & 6) != 0) {
                a->mUnk_507 = 1;
            } else {
                a->mUnk_507 = 0;
            }
        } else {
            a->mUnk_507 = 0;
        }
    }
    if (h != 0) {
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_7e8) == 0) {
            func_0200de44(&s, a, i, a->mUnk_750 != 0);
            a->mUnk_7e8 = (s32) s.mUnk_00;
            a->mUnk_7ec = s.mUnk_04;
        }
    } else {
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_7e8) != 0) {
            func_0206e858((Unk0206b4acB *) &a->mUnk_7e8);
        }
    }
    if (a->mUnk_750 != 0 && a->mUnk_6b8.mUnk_00 != 0) {
        k = w.y >> 9;
        l = i - k;
        if (l > 0) {
            a->mUnk_6e0->mUnk_84 |= 2;
            a->mUnk_6e0->mUnk_82 = l;
            a->mUnk_507 = 1;
        } else if (g != 0 && (j -= k) > 0) {
            a->mUnk_6e0->mUnk_84 |= 2;
            a->mUnk_6e0->mUnk_82 = j;
            w.y = -(j << 9);
            a->mUnk_507 = 1;
        } else {
            a->mUnk_6e0->mUnk_84 &= ~2;
        }
    }
    b = func_02090bfc() * d >> 5;
    if (b > 31) {
        b = 31;
    } else if (b < 0) {
        b = 0;
    }
    a->mUnk_505 = b;
    e.x = q.x & -0x200;
    e.y = q.y & -0x200;
    e.z = q.z & -0x200;
    f = e;
    func_0200702c(&a->mUnk_08, &f);
    if (a->mUnk_614 != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable((const u16 *) func_02005c60());
        func_020071f8(&a->mUnk_08, 0, 2, 3, 21, d, 0);
    } else {
        func_020071f8(&a->mUnk_08, 0, 0, 3, 21, d, 0);
    }
    func_02007484(&a->mUnk_08, q.z, 3);
    if (a->mUnk_6e0 != 0) {
        e2.x = w.x & -0x200;
        e2.y = w.y & -0x200;
        e2.z = w.z & -0x200;
        f2 = e2;
        func_0200702c(a->mUnk_6e0, &f2);
        if (a->mUnk_614 != 0) {
            reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
            G3X_SetToonTable((const u16 *) func_02005c60());
            func_020071f8(a->mUnk_6e0, 0, 2, 3, 21, d, 0);
        } else {
            func_020071f8(a->mUnk_6e0, 0, 0, 3, 21, d, 0);
        }
        func_02007484(a->mUnk_6e0, a->vfunc_130()->z - 10, 3);
    }
}
