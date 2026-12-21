#include "main/code_0203fe8c.h"
#include "main/code_02040fe0.h"

void func_0203fe8c(UnkStruct_020346f0 *a) {
    a->mUnk_2b6 = 1;
    func_02040fe0(a, 1);
    a->mUnk_652 = 0;
    a->mUnk_629 = 0;
    a->mUnk_6c8 = 0;
    a->mUnk_6cc = a->mUnk_604;
    a->mUnk_666 = 0;
    a->mUnk_668 = 0;
    a->mUnk_66a = 0;
    a->mUnk_675 = 0;
    a->mUnk_66f = 0;
    a->mUnk_670 = 0;
    a->mUnk_671 = 0;
    a->mUnk_679 = a->mUnk_4b8->mUnk_28->mUnk_09;
    if (a->mUnk_4a0 == 0) {
        a->mUnk_2be = 1;
        return;
    }
    if (a->mUnk_4a0 == 2) {
        if (a->mUnk_4a4 == 0x22) {
            a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
            a->mUnk_2be = 2;
        } else {
            a->mUnk_2be = 0;
        }
        a->mUnk_62c = a->mUnk_4b8->mUnk_24->mUnk_09;
        a->mUnk_628 = 1;
        return;
    }
    if (a->mUnk_4a0 == 1) {
        a->mUnk_65c = 0;
        if (a->mUnk_643 != 0) {
            a->mUnk_643 = 0;
            a->mUnk_644 = 1;
        }
    }
}
