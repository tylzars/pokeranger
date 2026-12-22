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

enum Unk01ffe930A { Unk01ffe930A_0 };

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

extern "C" s32 func_01ffeb44(Unk020651f8 *a, Vec3 *b, Unk020651f8 *c, s32 d) {
    b->x = a->mPosX - c->mPosX;
    if (b->x > 0) {
        if (b->x > d) {
            return 0;
        }
    } else if (b->x < -d) {
        return 0;
    }
    b->z = a->mPosZ - c->mPosZ;
    if (b->z > 0) {
        if (b->z > d) {
            return 0;
        }
    } else if (b->z < -d) {
        return 0;
    }
    b->y = a->mPosY - c->mPosY;
    return 1;
}

extern "C" s32 func_01ffea60(void *p, void *q) {
    Unk020651f8 *a = (Unk020651f8 *) p;
    Unk020651f8 *b = (Unk020651f8 *) q;
    Vec3 v;
    s32 s = a->mScaledExtent + b->mScaledExtent;
    if (func_01ffeb44(a, &v, b, s) == 0) {
        return 0;
    }
    s32 t = GetVecLengthSquared(&v);
    if (t < MUL_FIXED12_ROUNDED(s, s)) {
        if (a->mScaledHoleExtent > b->mScaledExtent) {
            s32 d = a->mScaledHoleExtent - b->mScaledExtent;
            if (t < MUL_FIXED12_ROUNDED(d, d)) {
                return 0;
            }
        }
        if (b->mScaledHoleExtent > a->mScaledExtent) {
            s32 d = b->mScaledHoleExtent - a->mScaledExtent;
            if (t < MUL_FIXED12_ROUNDED(d, d)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" s32 func_01ffe930(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 *h) {
    s32 p = f - d;
    s32 r = a - d;
    s32 t = b - e;
    s32 q = g - e;
    Unk01ffe930A u = (Unk01ffe930A) (MUL_FIXED12_ROUNDED(p, p) + MUL_FIXED12_ROUNDED(q, q));
    s32 n = MUL_FIXED12_ROUNDED(r, p) + MUL_FIXED12_ROUNDED(t, q);
    s32 v = func_020c1734(n, u) << 6;
    s32 w = r - (MUL_FIXED12_ROUNDED(p, v) >> 6);
    s32 x = t - (MUL_FIXED12_ROUNDED(q, v) >> 6);
    Unk01ffe930A z = (Unk01ffe930A) (MUL_FIXED12_ROUNDED(w, w) + MUL_FIXED12_ROUNDED(x, x));
    s32 y = MUL_FIXED12_ROUNDED(c, c) - z;
    if (y < 0) {
        return 0;
    }
    *h = v - (FX_Sqrt(func_020c1734(y, u)) << 6);
    return 1;
}
