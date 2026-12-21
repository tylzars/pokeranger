#include "main/code_02026444.h"
#include "main/code_020346f0.h"
#include "main/code_02027124.h"

#pragma thumb off

// non-matching: size: the load of mUnk_e200 before the decrement is reused; 4 bytes smaller, one ldr fewer
void func_02026444(Unk02022808 *a) {
    s32 i;
    if (a->mUnk_e1f8 == 0) {
        return;
    }
    if (a->mUnk_e200 != 0) {
        if (a->mUnk_e2ac != 0) {
            a->mUnk_e200--;
        }
    }
    if (a->mUnk_e200 != 0) {
        return;
    }
    a->mUnk_0178[1].func_v2(13);
    if (a->mUnk_e2a8 > 0) {
        func_020273bc(a, a->mUnk_e208[0].mUnk_00, a->mUnk_e208[0].mUnk_04, 0);
        a->mUnk_e2a8--;
        for (i = 0; i < a->mUnk_e2a8; i++) {
            a->mUnk_e208[i].mUnk_00 = a->mUnk_e208[i + 1].mUnk_00;
            a->mUnk_e208[i].mUnk_04 = a->mUnk_e208[i + 1].mUnk_04;
            a->mUnk_e208[i].mUnk_08 = a->mUnk_e208[i + 1].mUnk_08;
            a->mUnk_e208[i].mUnk_0c = a->mUnk_e208[i + 1].mUnk_0c;
        }
    } else {
        data_020f18c8->vfunc_79(0);
        func_020273bc(a, 0, 0, 0);
    }
}
