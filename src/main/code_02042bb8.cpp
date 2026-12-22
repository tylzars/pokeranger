#include "main/code_02042bb8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042be8(s32 *b, s32 *c) {
    if (mUnk_4a0 == 0) {
        *b = mUnk_4b8->mUnk_2c->mUnk_12 << 9;
        *c = mUnk_4b8->mUnk_2c->mUnk_14 << 9;
    } else if (mUnk_4a0 == 1) {
        *b = mUnk_4b8->mUnk_34->mUnk_08 << 9;
        *c = mUnk_4b8->mUnk_34->mUnk_0a << 9;
    } else if (mUnk_4a0 == 2) {
        *b = mUnk_4b8->mUnk_30->mUnk_1a << 9;
        *c = mUnk_4b8->mUnk_30->mUnk_1c << 9;
    }
}

u8 UnkStruct_020346f0::func_02042bb8() {
    if (mUnk_4a0 == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_1e;
    }
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_23[0];
    }
    return 0;
}
