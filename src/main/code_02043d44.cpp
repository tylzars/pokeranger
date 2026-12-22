#include "main/code_02043d44.h"

int UnkStruct_020346f0::func_02043d44() {
    s32 r = mUnk_4a0;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_19 << 9;
    } else if (r == 1) {
        return mUnk_4b8->mUnk_34->mUnk_0e << 9;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mUnk_1e << 9;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043d84() {
    if (mUnk_4a0 == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_18 << 9;
    }
    return 0;
}
