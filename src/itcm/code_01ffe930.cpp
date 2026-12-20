#include "itcm/code_01ffe930.h"
#include "itcm/code_01ffece4.h"
#include "main/code_020b1064.h"
#include "main/code_0206634c.h"
#include "main/code_0206672c.h"
#include "main/code_020651f8.h"
#include "main/code_020b1478.h"
#include "code_020c1734.h"
#include "code_020c1504.h"
#include "registers.h"

#pragma thumb off

// non-matching: regs, sched: the mov of 0x800 at +0x20: ip vs r7; the add at +0x58: r7 vs r6; the lsl at +0x88: r6 vs
// r7
extern "C" s32 func_01ffe930(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 *h) {
    s32 p = f - d;
    s32 r = a - d;
    s32 t = b - e;
    s32 q = g - e;
    s32 u = MUL_FIXED12_ROUNDED(p, p) + MUL_FIXED12_ROUNDED(q, q);
    s32 n = MUL_FIXED12_ROUNDED(r, p) + MUL_FIXED12_ROUNDED(t, q);
    s32 v = func_020c1734(n, u) << 6;
    s32 w = r - (MUL_FIXED12_ROUNDED(p, v) >> 6);
    s32 x = t - (MUL_FIXED12_ROUNDED(q, v) >> 6);
    s32 z = MUL_FIXED12_ROUNDED(w, w) + MUL_FIXED12_ROUNDED(x, x);
    s32 y = MUL_FIXED12_ROUNDED(c, c) - z;
    if (y < 0) {
        return 0;
    }
    *h = v - (FX_Sqrt(func_020c1734(y, u)) << 6);
    return 1;
}

extern "C" s32 func_01ffea60(void *p, void *q) {
    Unk020651f8 *a = (Unk020651f8 *) p;
    Unk020651f8 *b = (Unk020651f8 *) q;
    Vec3 v;
    s32 s = a->mUnk_24 + b->mUnk_24;
    if (func_01ffeb44(a, &v, b, s) == 0) {
        return 0;
    }
    s32 t = func_020b1708(&v);
    if (t < MUL_FIXED12_ROUNDED(s, s)) {
        if (a->mUnk_28 > b->mUnk_24) {
            s32 d = a->mUnk_28 - b->mUnk_24;
            if (t < MUL_FIXED12_ROUNDED(d, d)) {
                return 0;
            }
        }
        if (b->mUnk_28 > a->mUnk_24) {
            s32 d = b->mUnk_28 - a->mUnk_24;
            if (t < MUL_FIXED12_ROUNDED(d, d)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" s32 func_01ffeb44(Unk020651f8 *a, Vec3 *b, Unk020651f8 *c, s32 d) {
    b->x = a->mUnk_00 - c->mUnk_00;
    if (b->x > 0) {
        if (b->x > d) {
            return 0;
        }
    } else if (b->x < -d) {
        return 0;
    }
    b->z = a->mUnk_08 - c->mUnk_08;
    if (b->z > 0) {
        if (b->z > d) {
            return 0;
        }
    } else if (b->z < -d) {
        return 0;
    }
    b->y = a->mUnk_04 - c->mUnk_04;
    return 1;
}

extern "C" void func_01ffebe0(u32 a) {
    u32 i;
    s32 v;
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 2;
    v = reg_GX_VCOUNT;
    if (v < 192) {
        for (i = 0; i < 8; i++) {
            switch (func_0206672c(i)) {
                case 0:
                    break;
                case 1:
                    func_0206634c(v, i);
                    break;
                case 2:
                    func_01ffec6c(v, i);
                    break;
            }
        }
    }
}

extern "C" void func_01ffec6c(s32 a, s32 b) {
    s32 *p = &data_020f4590[b].mUnk_0c;
    s32 c;
    if (p[1] < 0) {
        return;
    }
    if (a < 80 || a > 192) {
        c = p[0] + 4;
    } else {
        c = 4 - p[0];
    }
    if (data_020f4590[b].mUnk_08 == 0) {
        func_01ffece4(b, 0, c);
    }
}
