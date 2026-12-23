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
    if (mKind == 1) {
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::func_02042ff4(Unk02003260A *target, u8 c) {
    SetCharacterHandle(&mUnk_648, target);
    mUnk_645 = c;
    mUnk_641 = 0;
    mUnk_642 = 0;
    mUnk_643 = 0;
    mUnk_644 = 0;
    SetState(0x50);
    return TRUE;
}

u8 UnkStruct_020346f0::func_02042fe8() {
    return mUnk_642;
}

int UnkStruct_020346f0::func_02042fd8() {
    mUnk_643 = 1;
    return TRUE;
}

int UnkStruct_020346f0::func_02042fc8() {
    mUnk_641 = 1;
    return TRUE;
}

u8 UnkStruct_020346f0::func_02042fbc() {
    return mUnk_644;
}

int func_02042fb8() {
    return 0;
}

int UnkStruct_020346f0::func_02042f7c() {
    if (mState != 0x51) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        SetState(0x51);
    }
    StopEffects();
    return TRUE;
}

int UnkStruct_020346f0::func_02042f38() {
    if (mState != 0x51) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        SetState(0x51);
        mStep = 1;
    }
    StopEffects();
    return TRUE;
}

int UnkStruct_020346f0::func_02042ef4() {
    if (mState != 0x52) {
        func_02040fe0(0);
        func_02042e3c(0);
        mUnk_650 = 0;
        mUnk_651 = 1;
        SetState(0x52);
    }
    StopEffects();
    return TRUE;
}

u8 UnkStruct_020346f0::func_02042ee8() {
    return mUnk_650;
}

int UnkStruct_020346f0::func_02042eb8() {
    if (mKind != 3) {
        return FALSE;
    }
    if (mState == 100) {
        return FALSE;
    }
    SetState(100);
    return TRUE;
}

int UnkStruct_020346f0::func_02042ea4() {
    if (mState == 0x73) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::func_02042e7c() {
    if (func_020043d8()) {
        PlaySharedStream(&mUnk_51c, vfunc_4(), 0);
    }
}
