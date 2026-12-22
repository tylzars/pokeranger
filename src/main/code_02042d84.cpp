#include "main/code_02042d84.h"

void UnkStruct_020346f0::func_02042e3c(int b) {
    if (mUnk_4a0 == 1) {
        mUnk_2bf &= ~1;
    } else if (b != 0) {
        mUnk_2bf |= 1;
    } else {
        mUnk_2bf &= ~1;
    }
}

int UnkStruct_020346f0::func_02042e24() {
    s32 r = mUnk_4b8->mUnk_08;
    if (r < 12) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02042e0c() {
    s32 r = mUnk_4b8->mUnk_08;
    if (r >= 18) {
        return 1;
    }
    return 0;
}

u8 UnkStruct_020346f0::func_02042de0() {
    s32 r = mUnk_4a0;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_04;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mUnk_04;
    }
    return 0;
}

u8 UnkStruct_020346f0::func_02042db4() {
    s32 r = mUnk_4a0;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_05;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mUnk_05;
    }
    return 0;
}

s16 UnkStruct_020346f0::func_02042d84() {
    s32 r = mUnk_4a0;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_06;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mUnk_06;
    }
    return 0;
}
