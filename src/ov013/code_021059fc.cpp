#include "ov013/code_021059fc.h"
#include "main/code_02007048.h"
#include "ov013/code_02105b1c.h"

void UnkStruct_0210570c::func_ov013_02105a68(s32 a, s32 b) {
    s32 c = a << 12;
    mUnk_2ec = c;
    mUnk_2f0 = b;
    if (b == 0) {
        mUnk_2e8 = c;
    }
}

void UnkStruct_0210570c::func_ov013_02105a24(s32 a, s32 b, s32 c) {
    mUnk_2dc = a;
    mUnk_2e0 = b;
    mUnk_2e4 = c;
    if (c == 0) {
        mUnk_2d4 = a;
        mUnk_2d8 = b;
        s32 d = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = d;
        mUnk_78 = 0x1000;
    }
}

void UnkStruct_0210570c::func_ov013_021059fc(s32 a, s32 b) {
    mUnk_2f8 = a;
    mUnk_2fc = b;
    if (b == 0) {
        mUnk_2f4 = a;
        mUnk_80 = mUnk_2f4;
    }
}
