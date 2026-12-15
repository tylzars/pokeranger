#include "main/code_02043d44.h"

int func_02043d44(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4a0;
    if (r == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_19 << 9;
    } else if (r == 1) {
        return a->mUnk_4b8->mUnk_34->mUnk_0e << 9;
    } else if (r == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_1e << 9;
    }
    return 0;
}

int func_02043d84(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_18 << 9;
    }
    return 0;
}
