#include "main/code_0204124c.h"

s32 UnkStruct_020346f0::func_0204127c() {
    s32 s = mKind;
    if (s == 0) {
        Unk02042c50A *p = mUnk_4b8->mUnk_2c;
        return p->mRestTimeBase + p->mRestTimeRange;
    } else if (s == 1) {
        Unk02042c50C *p = mUnk_4b8->mUnk_34;
        return p->mRestTimeBase + p->mRestTimeRange;
    } else if (s == 2) {
        Unk02042c50B *p = mUnk_4b8->mUnk_30;
        return p->mRestTimeBase + p->mRestTimeRange;
    }
}

s32 UnkStruct_020346f0::GetHomeAreaExtent() {
    s32 s = mKind;
    if (s == 0) {
        return mUnk_4b8->mUnk_2c->mHomeAreaExtent << 9;
    }
    if (s == 1) {
        return mUnk_4b8->mUnk_34->mHomeAreaExtent << 9;
    }
    return 0;
}
