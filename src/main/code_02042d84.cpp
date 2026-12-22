#include "main/code_02042d84.h"

void UnkStruct_020346f0::func_02042e3c(int enable) {
    if (mKind == 1) {
        mUnk_2bf &= ~1;
    } else if (enable != 0) {
        mUnk_2bf |= 1;
    } else {
        mUnk_2bf &= ~1;
    }
}

int UnkStruct_020346f0::IsSmallSize() {
    s32 size = mUnk_4b8->mUnk_08;
    if (size < 12) {
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::IsLargeSize() {
    s32 size = mUnk_4b8->mUnk_08;
    if (size >= 18) {
        return TRUE;
    }
    return FALSE;
}

u8 UnkStruct_020346f0::GetIdleAction() {
    s32 kind = mKind;
    if (kind == 0) {
        return mUnk_4b8->mUnk_2c->mIdleAction;
    } else if (kind == 2) {
        return mUnk_4b8->mUnk_30->mIdleAction;
    }
    return 0;
}

u8 UnkStruct_020346f0::GetIdleActionChance() {
    s32 kind = mKind;
    if (kind == 0) {
        return mUnk_4b8->mUnk_2c->mIdleActionChance;
    } else if (kind == 2) {
        return mUnk_4b8->mUnk_30->mIdleActionChance;
    }
    return 0;
}

s16 UnkStruct_020346f0::GetIdleActionValue() {
    s32 kind = mKind;
    if (kind == 0) {
        return mUnk_4b8->mUnk_2c->mIdleActionValue;
    } else if (kind == 2) {
        return mUnk_4b8->mUnk_30->mIdleActionValue;
    }
    return 0;
}
