#include "main/code_02042ce8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

u32 UnkStruct_020346f0::GetSightAction() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mSightAction;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mSightAction;
    }
    return 0;
}

int UnkStruct_020346f0::GetSightActionTime() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mSightActionTime;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mSightActionTime;
    }
    return 0;
}

int UnkStruct_020346f0::func_02042d08() {
    if (mKind == 2) {
        return mRecord->mUnk_30->mUnk_08;
    }
    return 0;
}

u32 UnkStruct_020346f0::func_02042ce8() {
    if (mKind == 2) {
        return mRecord->mUnk_30->mUnk_0a;
    }
    return 0;
}
