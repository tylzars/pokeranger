#include "main/code_02045564.h"
#include "code_020c1b28.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_02045960.h"

#pragma thumb on

s32 func_02045564(s32 a, s32 b) {
    s32 c = func_020c1b28(a, -b);
    if (c > 0x6488) {
        c -= 0x6488;
    }
    if (c < 0) {
        c += 0x6488;
    }
    return (c << 3) / 0x6488;
}

// non-matching: size: at +0x8 the movs #1 comes before the ldrb and the and uses r2; the loads at +0x46 are swapped and
// the subtraction result is in r2, not r1; the loads of mUnk_2ac and mUnk_2aa use a base with #8 added; 4 bytes smaller
void func_02045590(Unk02044b58 *a, s32 b) {
    u8 f = a->mUnk_065;
    s32 g = 1;
    if ((f & 1) == 0) {
        g = 0;
    }
    if (g != 0) {
        s32 h;
        if ((f & 4) == 0) {
            h = 1;
        } else {
            h = 0;
        }
        if (h != 0) {
            Vec3 v = *a->mUnk_004->vfunc_76();
            s32 d = a->mUnk_05c - v.z;
            s32 e;
            s32 i;
            s32 j;
            s32 k;
            s32 l;
            if (d < 0) {
                d = -d;
            }
            e = a->mUnk_054 - v.x;
            if (e < 0) {
                e = -e;
            }
            a->mUnk_050 = a->mUnk_050 + (e + d);
            a->mUnk_054 = v.x;
            a->mUnk_058 = v.y;
            a->mUnk_05c = v.z;
            if (a->mUnk_004->vfunc_2() != 5 && a->mUnk_004->vfunc_7() == 0x52) {
                a->mUnk_052 = a->mUnk_052 + *(signed char *) &a->mUnk_004->mUnk_2b6;
                if (a->mUnk_004->mUnk_2ac == 0 && a->mUnk_004->mUnk_2aa == 10) {
                    a->mUnk_052 = 0;
                }
            }
            i = func_0204596c(b);
            j = i != a->mUnk_066;
            l = 0;
            for (k = 0; k < a->mUnk_000->mUnk_00; k++) {
                if (j != 0) {
                    func_02044b58(a, i, k, (a->mUnk_065 & 2) != 0 ? 1 : l);
                }
                func_02007960((Unk02007960 *) &a->mUnk_214[k]);
                func_0200783c((Unk0200783c *) &a->mUnk_214[k]);
            }
        }
    }
}
