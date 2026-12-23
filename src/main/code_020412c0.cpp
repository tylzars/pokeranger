#include "main/code_020412c0.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 UnkStruct_020346f0::GetRandomRestTime() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mRestTimeBase + MapRandomBelow(mRecord->mUnk_2c->mRestTimeRange);
    }
    if (mKind == 1) {
        return mRecord->mUnk_34->mRestTimeBase + MapRandomBelow(mRecord->mUnk_34->mRestTimeRange);
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mRestTimeBase + MapRandomBelow(mRecord->mUnk_30->mRestTimeRange);
    }
}
