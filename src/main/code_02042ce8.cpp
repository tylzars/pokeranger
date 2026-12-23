#include "main/code_02042ce8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

u32 Pokemon::GetSightAction() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mSightAction;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mSightAction;
    }
    return 0;
}

int Pokemon::GetSightActionTime() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mSightActionTime;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mSightActionTime;
    }
    return 0;
}

int Pokemon::GetCaptureAction() {
    if (mKind == 2) {
        return mRecord->mUnk_30->mUnk_08;
    }
    return 0;
}

u32 Pokemon::GetCaptureActionTime() {
    if (mKind == 2) {
        return mRecord->mUnk_30->mUnk_0a;
    }
    return 0;
}
