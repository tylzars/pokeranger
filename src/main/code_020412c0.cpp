#include "main/code_020412c0.h"
#include "main/unk_types.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 func_020412c0(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_0e + func_02044ab4(a->mUnk_4b8->mUnk_2c->mUnk_10);
    }
    if (a->mUnk_4a0 == 1) {
        return a->mUnk_4b8->mUnk_34->mUnk_04 + func_02044ab4(a->mUnk_4b8->mUnk_34->mUnk_06);
    }
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_16 + func_02044ab4(a->mUnk_4b8->mUnk_30->mUnk_18);
    }
}
