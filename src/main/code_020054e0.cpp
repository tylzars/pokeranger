#include "main/code_020054e0.h"
#include "main/code_02002398.h"
#include "main/code_02064420.h"
#include "main/code_02064440.h"
#include "main/code_0206445c.h"
#include "main/code_02005214.h"
#include "fixed_vector_math.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 Control::func_v5() {
    return 1;
}

s32 Character::func_02005668() {
    if (mUnk_464 != 0) {
        return mUnk_464->func_v5();
    }
    return 1;
}

void func_02005598(Unk02003260A *a, s32 b) {
    s32 c = a->mUnk_3dc;
    s32 d = a->mUnk_3cc;
    s32 e = b - d;
    if (e > 0x3244) {
        e -= FX_DivS32(e + 0x3244, 0x6488) * 0x6488;
    } else if (e < -0x3244) {
        e += FX_DivS32((e < 0 ? -e : e) + 0x3244, 0x6488) * 0x6488;
    }
    if ((e < 0 ? -e : e) < c) {
        d = b;
    } else if ((e < 0 ? -e : e) == 0x3244) {
        d += c;
    } else if (e > 0) {
        d += c;
    } else if (e < 0) {
        d -= c;
    }
    if (d > 0x3244) {
        d -= FX_DivS32(d + 0x3244, 0x6488) * 0x6488;
    } else if (d < -0x3244) {
        d += FX_DivS32((d < 0 ? -d : d) + 0x3244, 0x6488) * 0x6488;
    }
    a->mUnk_3cc = d;
}

void func_02005530(Unk02003260A *a, s32 b) {
    if (b) {
        if ((a->mUnk_418 & 0x1000) == 0) {
            a->mUnk_418 |= 0x1000;
            func_02003d04(a, func_02005214(a->mUnk_3f4, a->mUnk_3cc, a->mUnk_404), 0);
        }
    } else {
        if ((a->mUnk_418 & 0x1000) != 0) {
            a->mUnk_418 &= ~0x1000;
        }
    }
}

s32 func_020054e0(CachedDataFileRef *a, const void *b, const Unk020054e0B *c, s32 d, Unk02007048B **e) {
    s32 i;
    if (a != 0) {
        ReleaseDataFileRef(a);
        if (a != 0) {
            a = LoadDataFileRef(a, b);
        }
        if (a != 0) {
            for (i = 0; i < d; i++) {
                e[i] = (Unk02007048B *) FindDataFileRefEntry((Unk02064420 *) a, c[i].mUnk_04);
            }
            return 1;
        }
    }
    return 0;
}
