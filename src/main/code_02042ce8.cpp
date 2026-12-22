#include "main/code_02042ce8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

u32 UnkStruct_020346f0::func_02042d58() {
    if (mUnk_4a0 == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_00;
    }
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_00;
    }
    return 0;
}

int UnkStruct_020346f0::func_02042d28() {
    if (mUnk_4a0 == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_02;
    }
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_02;
    }
    return 0;
}

int UnkStruct_020346f0::func_02042d08() {
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_08;
    }
    return 0;
}

u32 UnkStruct_020346f0::func_02042ce8() {
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_0a;
    }
    return 0;
}
