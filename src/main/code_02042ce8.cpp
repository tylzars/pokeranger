#include "main/code_02042ce8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

u32 func_02042d58(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_00;
    }
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_00;
    }
    return 0;
}

int func_02042d28(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_02;
    }
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_02;
    }
    return 0;
}

int func_02042d08(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_08;
    }
    return 0;
}

u32 func_02042ce8(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_0a;
    }
    return 0;
}
