#include "main/code_02042c50.h"

u8 func_02042c50(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4a0;
    if (r == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_1d;
    } else if (r == 1) {
        return a->mUnk_4b8->mUnk_34->mUnk_11;
    } else if (r == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_22;
    }
    return a->mUnk_4b8->mUnk_34->mUnk_11;
}
