#include "main/code_020452c4.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_02007048.h"
#include "main/code_02044e20.h"
#include "main/code_020450c4.h"
#include "main/code_02007010.h"
#include "main/code_020021e8.h"

#pragma thumb on

void func_020452c4(Unk02044bd4 *a) {
    s32 b;
    s32 c;
    s32 d;
    Vec3 *h;
    u32 i;

    if ((a->mUnk_65 & 0x80) == 0) {
        h = a->mUnk_04->vfunc_76();
        Vec3 g = *h;
        a->mUnk_60 = func_020451d0(a, &g);
    }
    b = 0;
    for (i = 0; i < a->mUnk_00->mUnk_00; i++) {
        Vec3 e;
        b += a->mUnk_00->mUnk_08[i].mUnk_04;
        func_02044e20(a, &b, &e, &c);
        func_0200702c(a->mUnk_214[i].mUnk_00, &e);
        func_020021e8(&a->mUnk_214[i].mUnk_00->mUnk_2a0, (u32) a->mUnk_214[i].mUnk_00->mUnk_30, c);
    }
    if ((a->mUnk_65 & 0x80) != 0) {
        Vec3 f;
        b = a->mUnk_60;
        func_02044e20(a, &b, &f, &d);
        a->mUnk_04->vfunc_74(&f);
    }
}
