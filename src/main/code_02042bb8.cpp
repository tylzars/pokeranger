#include "main/code_02042bb8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void func_02042be8(UnkStruct_020346f0 *a, s32 *b, s32 *c) {
    if (a->mUnk_4a0 == 0) {
        *b = a->mUnk_4b8->mUnk_2c->mUnk_12 << 9;
        *c = a->mUnk_4b8->mUnk_2c->mUnk_14 << 9;
    } else if (a->mUnk_4a0 == 1) {
        *b = a->mUnk_4b8->mUnk_34->mUnk_08 << 9;
        *c = a->mUnk_4b8->mUnk_34->mUnk_0a << 9;
    } else if (a->mUnk_4a0 == 2) {
        *b = a->mUnk_4b8->mUnk_30->mUnk_1a << 9;
        *c = a->mUnk_4b8->mUnk_30->mUnk_1c << 9;
    }
}

u8 func_02042bb8(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_1e;
    }
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_23[0];
    }
    return 0;
}
