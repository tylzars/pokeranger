#include "main/code_02067e08.h"
#include "main/code_0206c000.h"
#include "main/code_0206bfb4.h"
#include "main/code_020687d0.h"
#include "main/code_02067f04.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"

#pragma thumb off

void func_02067e08(PolygonEffect *a) {
    if (a->mUnk_35 == 3) {
        func_020687d0(a);
    }
}

void func_02067e28(PolygonEffect *a) {
    s32 b;
    if (a->mUnk_35 == 2 || a->mUnk_35 == 5) {
        if (a->mUnk_36 != 1) {
            b = func_0206ca98(a->mUnk_36);
        } else {
            b = a->vfunc_08()->z;
        }
    } else {
        b = 0;
    }
    func_020071f8((Unk020071f8 *) a, 0, 0, 3, 0, 30, 0);
    func_02007484(a, b, 3);
}

void func_02067eb8(PolygonEffect *a) {
    switch (a->mUnk_35) {
        case 0:
            break;
        case 1:
            func_02068e78();
            break;
        case 2:
            func_02068b94(a);
            break;
        case 3:
        case 4:
            break;
        case 5:
            func_02067f04((Unk02068fa4 *) a);
            break;
    }
}
