#include "main/code_020942b4.h"
#include "main/code_02003260.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"

#pragma thumb off

s32 Unk02092d04::vfunc_3() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return 3;
    }
    return vfunc_2();
}

s32 Unk02092d04::vfunc_6() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return mUnk_494->mUnk_04;
    }
    return vfunc_4();
}

s32 Unk02092d04::vfunc_8() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return data_020f398c->mUnk_00[mUnk_494->mUnk_04].mUnk_00->mUnk_22;
    }
    return vfunc_7();
}

s32 Unk02092d04::vfunc_54() {
    if (func_02003e48((Unk02003260A *) this) != 0 && mUnk_494 != 0) {
        switch (mUnk_494->mUnk_1a) {
            case 1:
                if (mUnk_494->mUnk_04 != 0) {
                    return 3;
                }
                return 5;
            case 2:
                return 2;
            case 3:
                return 3;
            case 4:
                return 4;
            case 5:
                return 5;
            case 6:
                return 6;
        }
    }
    return ((UnkStruct_0200568c *) this)->UnkStruct_0200568c::func_02003d78();
}

s32 Unk02092d04::vfunc_55() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_1a != 0) {
        return 1;
    }
    return 0;
}
