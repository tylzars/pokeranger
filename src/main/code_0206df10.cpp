#include "main/code_0206df10.h"
#include "main/code_020b1000.h"
#include "main/code_02007010.h"
#include "main/code_0206cb2c.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "fixed_vector_math.h"

#pragma thumb off

void func_0206e274(Unk020655e0B *a, void (*b)(Unk02024a4c *, Unk020655e0 *)) {
    Unk0206e45c *p;
    if (a->mUnk_302 == 0) {
        return;
    }
    p = func_0206e45c(a);
    if (p != 0) {
        p->mUnk_40 = b;
    }
}

void func_0206e25c(Unk020655e0B *a) {
    a->mUnk_339_6 = 0;
    a->mUnk_324 = 0;
}

void func_0206e1d4(Unk020655e0B *a, Vec3 *b, s32 c) {
    a->mUnk_339_6 = 1;
    a->mUnk_318.x = b->x;
    a->mUnk_318.y = b->y;
    a->mUnk_318.z = b->z;
    a->mUnk_318.y = 0;
    VEC_Normalize(&a->mUnk_318, &a->mUnk_318);
    a->mUnk_324 = MUL_FIXED12_ROUNDED(c, 0x6488);
}

// non-matching: regs: the add at +0xf4, the smull at +0xf8 and the adds at +0xfc use r3, r3/r1 and r1 where r1, r3/r3
// and r3 are used (r1 and r3 swapped for these three)
void func_0206df10(Unk020655e0B *a) {
    s32 r;
    s32 d;
    s32 t;
    s32 k;
    switch (a->mUnk_339_6) {
        case 0:
            break;
        case 1:
            if (a->mUnk_2c0 == 0 && a->mUnk_2c8 == 0) {
                return;
            }
            if (a->mUnk_324 == 0) {
                return;
            }
            r = ComputeInverseSqrt(MUL_FIXED12_ROUNDED(a->mUnk_2c0, a->mUnk_2c0) +
                                   MUL_FIXED12_ROUNDED(a->mUnk_2c8, a->mUnk_2c8));
            d = MUL_FIXED12_ROUNDED(a->mUnk_318.x, a->mUnk_2c8) - MUL_FIXED12_ROUNDED(a->mUnk_318.z, a->mUnk_2c0);
            t = MUL_FIXED12_ROUNDED(a->mUnk_318.x, a->mUnk_2c0) + MUL_FIXED12_ROUNDED(a->mUnk_318.z, a->mUnk_2c8);
            t = MUL_FIXED12_ROUNDED(t, r);
            k = 0;
            if (t >= 0) {
                if (t < 0x1000) {
                    k = func_020b1218(t >> 2);
                }
            } else {
                if (t <= -0x1000) {
                    k = 0x3244;
                } else {
                    k = 0x3244 - func_020b1218(-t >> 2);
                }
            }
            if (k > a->mUnk_324) {
                k = a->mUnk_324;
            } else {
                a->mUnk_324 = 0;
            }
            if (d < 0) {
                func_020b15c0((Vec3 *) &a->mUnk_2c0, -k);
            } else {
                func_020b15c0((Vec3 *) &a->mUnk_2c0, k);
            }
            break;
        case 2:
            if (a->mUnk_2c0 == 0 && a->mUnk_2c8 == 0) {
                return;
            }
            if (a->mUnk_324 == 0) {
                return;
            }
            {
                Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
                v.x = a->mUnk_318.x - v.x;
                v.z = a->mUnk_318.z - v.z;
                d = FX_Sqrt(MUL_FIXED12_ROUNDED(v.x, v.x) + MUL_FIXED12_ROUNDED(v.z, v.z));
                r = a->mUnk_324;
                if (d < r) {
                    v.x = a->mUnk_318.x;
                    v.z = a->mUnk_318.z;
                    func_0200702c(a, &v);
                    a->mUnk_2c8 = 0;
                    a->mUnk_2c0 = a->mUnk_2c8;
                    a->mUnk_324 = 0;
                } else {
                    k = func_020c1734(v.x, d);
                    a->mUnk_2c0 = MUL_FIXED12_ROUNDED(k, r);
                    r = a->mUnk_324;
                    k = func_020c1734(v.z, d);
                    a->mUnk_2c8 = MUL_FIXED12_ROUNDED(k, r);
                }
            }
            break;
    }
}
