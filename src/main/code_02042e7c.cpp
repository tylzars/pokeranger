#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_02098a3c.h"
#include "main/code_02040fe0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02042d84.h"
#include "main/code_020a604c.h"

#pragma thumb on

int UnkStruct_020346f0::func_02043040() {
    if (mUnk_4a0 == 1) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02042ff4(Unk02003260A *b, u8 c) {
    func_02007830(&mUnk_648, b);
    mUnk_645 = c;
    mUnk_641 = 0;
    mUnk_642 = 0;
    mUnk_643 = 0;
    mUnk_644 = 0;
    func_0203fd6c(0x50);
    return 1;
}

u8 UnkStruct_020346f0::func_02042fe8() {
    return mUnk_642;
}

int UnkStruct_020346f0::func_02042fd8() {
    mUnk_643 = 1;
    return 1;
}

int UnkStruct_020346f0::func_02042fc8() {
    mUnk_641 = 1;
    return 1;
}

u8 UnkStruct_020346f0::func_02042fbc() {
    return mUnk_644;
}

int func_02042fb8() {
    return 0;
}

int UnkStruct_020346f0::func_02042f7c() {
    if (mUnk_618 != 0x51) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        func_0203fd6c(0x51);
    }
    func_0203e94c();
    return 1;
}

int UnkStruct_020346f0::func_02042f38() {
    if (mUnk_618 != 0x51) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        func_0203fd6c(0x51);
        mUnk_61a = 1;
    }
    func_0203e94c();
    return 1;
}

int UnkStruct_020346f0::func_02042ef4() {
    if (mUnk_618 != 0x52) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        mUnk_651 = 1;
        func_0203fd6c(0x52);
    }
    func_0203e94c();
    return 1;
}

u8 UnkStruct_020346f0::func_02042ee8() {
    return mUnk_650;
}

int UnkStruct_020346f0::func_02042eb8() {
    if (mUnk_4a0 != 3) {
        return 0;
    }
    if (mUnk_618 == 100) {
        return 0;
    }
    func_0203fd6c(100);
    return 1;
}

int UnkStruct_020346f0::func_02042ea4() {
    if (mUnk_618 == 0x73) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02042e7c() {
    if (func_020043d8()) {
        func_020a60ec(&mUnk_51c, vfunc_4(), 0);
    }
}
