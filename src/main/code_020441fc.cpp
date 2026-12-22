#include "main/code_020441fc.h"
#include "main/code_02026ff0.h"
#include "main/code_02047210.h"

void UnkStruct_020346f0::func_020441fc() {
    UnkStruct_020f44bc_2 *p;

    if (mUnk_639 != 0) {
        return;
    }
    mUnk_63d = 0;
    if (mUnk_4a0 == 2) {
        p = data_020f44bc->mUnk_6f2c;
        if (p != 0 && p->mUnk_19e8 != 0) {
            func_02026ff0(p->mUnk_19e8, this);
        }
    }
    mUnk_718 = 0;
    mUnk_70c = 0;
    mUnk_70a = 0;
}
