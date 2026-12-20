#include "main/code_0207e0a4.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_0208fcd0.h"
#include "main/code_02070808.h"
#include "main/code_02079d88.h"

#pragma thumb on

s32 UnkStruct_0207e554::func_0207e0a4() {
    if (func_02001af8(&data_020f1878->mUnk_1c) & 0x40) {
        if (mUnk_81a4 != 0) {
            return 5;
        }
        if (mUnk_81a0 != 0) {
            return 3;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x80) {
        if (mUnk_81a4 < 6) {
            return 5;
        }
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 4;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x20) {
        if (mUnk_81a0 != 0) {
            return 7;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x10) {
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 6;
        }
    }
    return -1;
}

s32 UnkStruct_0207e554::func_0207e15c() {
    u16 a = data_020f1878->mUnk_1c.mUnk_02;
    u16 b = data_020f1878->mUnk_1c.mUnk_04;
    s32 i;
    if ((mUnk_81b0 == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000)) ||
        (mUnk_81b0 != 0 && (func_02001af8(&data_020f1878->mUnk_1c) & 0x4000))) {
        for (i = 0; i < 2; i++) {
            if (func_0208fd3c(mUnk_707c[i], a, b)) {
                mUnk_81b0 = 1;
                return i;
            }
        }
        mUnk_81b0 = 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) && func_0208fd3c(mUnk_707c[2], a, b)) {
        return 2;
    }
    return -1;
}

void UnkStruct_0207e554::func_0207e20c() {
    u16 a = func_02001af8(&data_020f1878->mUnk_1c) & 0x40f0;
    if (mUnk_7fc4 != a) {
        mUnk_7fc6 = a;
        mUnk_7fc8 = 60;
    } else {
        mUnk_7fc8--;
        if (mUnk_7fc8 == 0) {
            mUnk_7fc6 = a;
            mUnk_7fc8 = 3;
        } else {
            mUnk_7fc6 = 0;
        }
    }
    mUnk_7fc4 = a;
}
