#include "main/code_020412c0.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 UnkStruct_020346f0::func_020412c0() {
    if (mKind == 0) {
        return mUnk_4b8->mUnk_2c->mRestTimeBase + func_02044ab4(mUnk_4b8->mUnk_2c->mRestTimeRange);
    }
    if (mKind == 1) {
        return mUnk_4b8->mUnk_34->mRestTimeBase + func_02044ab4(mUnk_4b8->mUnk_34->mRestTimeRange);
    }
    if (mKind == 2) {
        return mUnk_4b8->mUnk_30->mRestTimeBase + func_02044ab4(mUnk_4b8->mUnk_30->mRestTimeRange);
    }
}
