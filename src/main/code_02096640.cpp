#include "main/code_02096248.h"
#include "main/code_020b20b0.h"

#pragma thumb on

Unk02096248::Unk02096248() {
    mUnk_00 = 0;
    mUnk_04 = NULL;
    mUnk_0a = FALSE;
    mUnk_0b = 0;
    mUnk_0c = 0;
    mUnk_0d = 0;
    mUnk_0e = 0;
    mUnk_0f = 1;
    mUnk_10 = 1;
    mUnk_11 = 1;
    mUnk_12 = 0;
    mUnk_13 = 0;
    mUnk_1c = 0;
}

#pragma thumb off

#pragma thumb on

Unk02096248::~Unk02096248() {
    if (mUnk_0a != FALSE) {
        func_020b20b0(mUnk_04);
    }
}
#pragma thumb off
