#include "main/code_0204124c.h"

s32 func_0204127c(UnkStruct_020346f0 *a) {
    s32 s = a->mUnk_4a0;
    if (s == 0) {
        Unk02042c50A *p = a->mUnk_4b8->mUnk_2c;
        return p->mUnk_0e + p->mUnk_10;
    } else if (s == 1) {
        Unk02042c50C *p = a->mUnk_4b8->mUnk_34;
        return p->mUnk_04 + p->mUnk_06;
    } else if (s == 2) {
        Unk02042c50B *p = a->mUnk_4b8->mUnk_30;
        return p->mUnk_16 + p->mUnk_18;
    }
}

u32 func_0204124c(UnkStruct_020346f0 *a) {
    s32 s = a->mUnk_4a0;
    if (s == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_16 << 9;
    }
    if (s == 1) {
        return a->mUnk_4b8->mUnk_34->mUnk_0c << 9;
    }
    return 0;
}
