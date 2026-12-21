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

struct Unk02045590A {
    u8 pad_00[0x2a2];
    s16 mUnk_2a2;
    s16 mUnk_2a4;
};

void func_02045590(Unk02044b58 *a, s32 b) {
    u8 f = a->mUnk_065;
    s32 g;
    if ((f & 1) == 0) {
        g = 0;
    } else {
        g = 1;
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
            s32 e;
            s32 i;
            s32 j;
            u32 k;
            s32 l;
            s32 d = a->mUnk_054.z - v.z;
            if (d < 0) {
                d = -d;
            }
            e = a->mUnk_054.x - v.x;
            if (e < 0) {
                e = -e;
            }
            a->mUnk_050 = a->mUnk_050 + (e + d);
            a->mUnk_054 = v;
            if (a->mUnk_004->vfunc_2() != 5 && a->mUnk_004->vfunc_7() == 0x52) {
                a->mUnk_052 = a->mUnk_052 + *(signed char *) &a->mUnk_004->mUnk_2b6;
                Unk02045590A *w = (Unk02045590A *) ((u8 *) a->mUnk_004 + 8);
                if (w->mUnk_2a4 == 0 && w->mUnk_2a2 == 10) {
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
