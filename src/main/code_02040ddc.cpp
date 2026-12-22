#include "main/code_02040ddc.h"
#include "main/code_0203f27c.h"
#include "main/code_02058510.h"

#pragma thumb on

void UnkStruct_020346f0::func_02040eb0() {
    Vec3 v;
    mUnk_62a = 0;
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    mUnk_78.x = v.x;
    mUnk_78.y = v.y;
    mUnk_78.z = v.z;
    mUnk_3e8 = mUnk_4b8->mUnk_04 << 9;
}

int UnkStruct_020346f0::func_02040e78(Vec3 *b) {
    s32 r = func_02058524(&mUnk_2fc, b);
    s32 m = 6;
    if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
        m |= 0x20000000;
    }
    if ((r & m) != 0) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02040e50(Vec3 *b) {
    if ((func_02058524(&mUnk_2fc, b) & 0x10000000) != 0) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02040dfc() {
    switch (mMoveKind) {
        case 26:
        case 28:
        case 29:
        case 30:
        case 38:
            return 1;
    }
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02040ddc() {
    int r = vfunc_7();
    if (r == 28 || r == 29 || r == 82) {
        return 1;
    }
    return 0;
}
