#include "main/code_020441fc.h"
#include "main/code_02026ff0.h"

void func_020441fc(UnkStruct_020346f0 *a) {
    UnkStruct_020f44bc_2 *p;

    if (a->mUnk_639 != 0) {
        return;
    }
    a->mUnk_63d = 0;
    if (a->mUnk_4a0 == 2) {
        p = data_020f44bc->mUnk_6f2c;
        if (p != 0 && p->mUnk_19e8 != 0) {
            func_02026ff0(p->mUnk_19e8, a);
        }
    }
    a->mUnk_718 = 0;
    a->mUnk_70c = 0;
    a->mUnk_70a = 0;
}
