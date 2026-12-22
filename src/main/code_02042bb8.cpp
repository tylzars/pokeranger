#include "main/code_02042bb8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042be8(s32 *b, s32 *c) {
    if (mKind == 0) {
        *b = mUnk_4b8->mUnk_2c->mMoveDistanceMin << 9;
        *c = mUnk_4b8->mUnk_2c->mMoveDistanceMax << 9;
    } else if (mKind == 1) {
        *b = mUnk_4b8->mUnk_34->mMoveDistanceMin << 9;
        *c = mUnk_4b8->mUnk_34->mMoveDistanceMax << 9;
    } else if (mKind == 2) {
        *b = mUnk_4b8->mUnk_30->mMoveDistanceMin << 9;
        *c = mUnk_4b8->mUnk_30->mMoveDistanceMax << 9;
    }
}

u8 UnkStruct_020346f0::func_02042bb8() {
    if (mKind == 0) {
        return mUnk_4b8->mUnk_2c->mRandomTargetChance;
    }
    if (mKind == 2) {
        return mUnk_4b8->mUnk_30->mRandomTargetChance[0];
    }
    return 0;
}
