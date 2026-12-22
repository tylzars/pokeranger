#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

int UnkStruct_020346f0::func_02042c94() {
    u32 b = mUnk_4a0;
    u32 c;
    u32 d;
    Unk02042c50B *p;

    if (b == 0) {
        c = mUnk_4b8->mUnk_2c->mUnk_1b;
        d = mUnk_4b8->mUnk_2c->mUnk_1c;
    } else if (b == 1) {
        c = mUnk_4b8->mUnk_34->mUnk_0f;
        d = mUnk_4b8->mUnk_34->mUnk_10;
    } else if (b - 2 <= 1) {
        p = mUnk_4b8->mUnk_30;
        c = p->mUnk_20;
        d = p->mUnk_21;
    }
    if (d != 0) {
        d = func_02044ab4(d);
    }
    return (c + d) << 9;
}
