#include "main/code_0204124c.h"

s32 Pokemon::GetMaxRestTime() {
    s32 kind = mKind;
    if (kind == 0) {
        Unk02042c50A *kind0Data = mRecord->mUnk_2c;
        return kind0Data->mRestTimeBase + kind0Data->mRestTimeRange;
    } else if (kind == 1) {
        Unk02042c50C *kind1Data = mRecord->mUnk_34;
        return kind1Data->mRestTimeBase + kind1Data->mRestTimeRange;
    } else if (kind == 2) {
        Unk02042c50B *kind2Data = mRecord->mUnk_30;
        return kind2Data->mRestTimeBase + kind2Data->mRestTimeRange;
    }
}

s32 Pokemon::GetHomeAreaExtent() {
    s32 kind = mKind;
    if (kind == 0) {
        return mRecord->mUnk_2c->mHomeAreaExtent << 9;
    }
    if (kind == 1) {
        return mRecord->mUnk_34->mHomeAreaExtent << 9;
    }
    return 0;
}
