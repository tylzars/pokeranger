#include "main/code_02041324.h"
#include "main/code_020413cc.h"

int UnkStruct_020346f0::func_02041378() {
    s32 b;
    s32 c;

    c = mUnk_4a0;
    if (c == 0) {
        b = mUnk_4b8->mUnk_2c->mUnk_0a;
    } else if (c == 1) {
        b = mUnk_4b8->mUnk_34->mUnk_00;
    } else if (c == 2 || c == 3) {
        b = mUnk_4b8->mUnk_30->mUnk_12;
    }
    b = func_020413cc(this, b);
    if (mUnk_658 != 0) {
        b >>= 1;
    }
    return b;
}

int UnkStruct_020346f0::func_02041324() {
    s32 b;
    s32 c;

    c = mUnk_4a0;
    if (c == 0) {
        b = mUnk_4b8->mUnk_2c->mUnk_0c;
    } else if (c == 1) {
        b = mUnk_4b8->mUnk_34->mUnk_02;
    } else if (c == 2 || c == 3) {
        b = mUnk_4b8->mUnk_30->mUnk_14;
    }
    b = func_020413cc(this, b);
    if (mUnk_658 != 0) {
        b >>= 1;
    }
    return b;
}
