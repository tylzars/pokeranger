#include "main/code_0206136c.h"
#include "main/code_020613cc.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02007558.h"
#include "main/code_0205ff3c.h"

#pragma thumb on

Unk02061324B *func_0206136c(Unk02061324B *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk02061324B *func_0206137c(Unk02061324B *a, UnkStruct_020519cc *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_14 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_18 = 0;
    a->mUnk_1a = 0;
    a->mUnk_10 = 0;
    a->mUnk_11 = 0;
    return a;
}

void func_020613a0(Unk0205f2c4C *a) {
    if (a->mUnk_14 > 0) {
        func_020613cc(a->mUnk_00, &a->mUnk_04, 0x7fff, a->mUnk_14, 25, a->mUnk_24, a->mUnk_28);
    }
}
