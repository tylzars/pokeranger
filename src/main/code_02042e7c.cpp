#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_02099404.h"
#include "main/code_02040fe0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02042d84.h"
#include "main/code_020a604c.h"

#pragma thumb on

int func_02043040(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 1) {
        return 1;
    }
    return 0;
}

int func_02042ff4(UnkStruct_020346f0 *a, Unk02003260A *b, u8 c) {
    func_02007830(&a->mUnk_648, b);
    a->mUnk_645 = c;
    a->mUnk_641 = 0;
    a->mUnk_642 = 0;
    a->mUnk_643 = 0;
    a->mUnk_644 = 0;
    func_0203fd6c(a, 0x50);
    return 1;
}

u8 func_02042fe8(UnkStruct_020346f0 *a) {
    return a->mUnk_642;
}

int func_02042fd8(UnkStruct_020346f0 *a) {
    a->mUnk_643 = 1;
    return 1;
}

int func_02042fc8(UnkStruct_020346f0 *a) {
    a->mUnk_641 = 1;
    return 1;
}

u8 func_02042fbc(UnkStruct_020346f0 *a) {
    return a->mUnk_644;
}

int func_02042fb8() {
    return 0;
}

int func_02042f7c(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x51) {
        func_02040fe0(a, 0);
        func_02042e3c(a, 0);
        a->mUnk_650 = 0;
        func_0203fd6c(a, 0x51);
    }
    func_0203e94c(a);
    return 1;
}

int func_02042f38(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x51) {
        func_02040fe0(a, 0);
        func_02042e3c(a, 0);
        a->mUnk_650 = 0;
        func_0203fd6c(a, 0x51);
        a->mUnk_61a = 1;
    }
    func_0203e94c(a);
    return 1;
}

int func_02042ef4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x52) {
        func_02040fe0(a, 0);
        func_02042e3c(a, 0);
        a->mUnk_650 = 0;
        a->mUnk_651 = 1;
        func_0203fd6c(a, 0x52);
    }
    func_0203e94c(a);
    return 1;
}

u8 func_02042ee8(UnkStruct_020346f0 *a) {
    return a->mUnk_650;
}

int func_02042eb8(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 != 3) {
        return 0;
    }
    if (a->mUnk_618 == 100) {
        return 0;
    }
    func_0203fd6c(a, 100);
    return 1;
}

int func_02042ea4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 0x73) {
        return 1;
    }
    return 0;
}

void func_02042e7c(UnkStruct_020346f0 *a) {
    if (func_020043d8(a)) {
        func_020a60ec(&a->mUnk_51c, a->vfunc_4(), 0);
    }
}
