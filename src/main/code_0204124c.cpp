#include "main/code_0204124c.h"

s32 UnkStruct_020346f0::GetMaxRestTime() {
    s32 s = mKind;
    if (s == 0) {
        Unk02042c50A *p = mRecord->mUnk_2c;
        return p->mRestTimeBase + p->mRestTimeRange;
    } else if (s == 1) {
        Unk02042c50C *p = mRecord->mUnk_34;
        return p->mRestTimeBase + p->mRestTimeRange;
    } else if (s == 2) {
        Unk02042c50B *p = mRecord->mUnk_30;
        return p->mRestTimeBase + p->mRestTimeRange;
    }
}

s32 UnkStruct_020346f0::GetHomeAreaExtent() {
    s32 s = mKind;
    if (s == 0) {
        return mRecord->mUnk_2c->mHomeAreaExtent << 9;
    }
    if (s == 1) {
        return mRecord->mUnk_34->mHomeAreaExtent << 9;
    }
    return 0;
}
