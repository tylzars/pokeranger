#include "main/code_020438f4.h"
#include "main/code_0202d20c.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_02040fe0.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02041d88.h"
#include "main/code_02042acc.h"
#include "main/code_02042d84.h"
#include "main/code_02042e7c.h"
#include "main/code_020448bc.h"
#include "main/code_02044844.h"
#include "main/code_020415d8.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0205611c.h"
#include "main/code_02007bc4.h"

#pragma thumb on

int UnkStruct_020346f0::func_02043d10() {
    if (mUnk_4a0 == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_1a * 0x47;
    }
    if (mUnk_4a0 == 2) {
        return mUnk_4b8->mUnk_30->mUnk_1f * 0x47;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043cf8() {
    if (mState == 0 || mState == 0x15) {
        return 0;
    }
    return 1;
}

int UnkStruct_020346f0::func_02043cc0() {
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        return 1;
    }
    if (mUnk_665 != 0 && (mUnk_8c & 1) != 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043cb4() {
    mUnk_622 = 1;
}

void UnkStruct_020346f0::func_02043c7c() {
    mUnk_622 = 0;
    s32 b = mUnk_682;
    if (b < 240) {
        mUnk_682 = 240;
    }
    if (mMoveKind == 9) {
        SetAnimation(0);
    }
}

int UnkStruct_020346f0::func_02043c60() {
    if (vfunc_36()) {
        return func_02043c40();
    }
    return 0;
}

int UnkStruct_020346f0::func_02043c40() {
    return mUnk_70a + (mUnk_4b8->mUnk_1a + mUnk_70c);
}

int UnkStruct_020346f0::func_02043c00(Unk02003260A *b) {
    if (mUnk_4a0 == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        func_02040fe0(0);
        mUnk_65c = 1;
        SetState(0x4f);
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043bcc(s32 b) {
    if (mUnk_4a0 == 1) {
        func_020448d8(vfunc_13(), this);
        func_02042e3c(0);
        SetState(0x1f);
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043ba8() {
    if (mUnk_4a0 == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, 0);
    }
}

void UnkStruct_020346f0::func_02043b6c(Unk02003260A *b) {
    if (mUnk_4a0 != 1) {
        mUnk_65b = 0;
        func_02007830((Unk02003260G *) &mUnk_608, b);
        if (mState != 0x1e) {
            SetState(0x1e);
        }
    }
}

void UnkStruct_020346f0::func_02043b2c() {
    if (mUnk_4e8 != 0) {
        SetFacing(0);
        mHeading = func_02044844(GetFacing());
        SetAnimation(0xb);
        func_02042e7c();
        SetState(0x2a);
    }
}

void UnkStruct_020346f0::func_02043af4() {
    if (mState != 10) {
        if (mUnk_4dc != 0) {
            SetAnimation(8);
        }
        mUnk_640 = 0;
        SetState(10);
    }
}

void UnkStruct_020346f0::func_02043a78(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    switch (mState) {
        case 3:
        case 4:
            mUnk_669 = 1;
            mUnk_710 = 0;
            SetState(0x16);
            if (func_02040868(this, &e, &c, &d) != 0) {
                mTargetX = e.x;
                mTargetY = e.y;
                mTargetZ = e.z;
            } else {
                mTargetX = b->x;
                mTargetY = b->y;
                mTargetZ = b->z;
            }
            break;
    }
}

void UnkStruct_020346f0::func_02043a2c() {
    if (mUnk_632 != 0) {
        mUnk_632 = 0;
        func_02041d88();
        mUnk_41f = 2;
    }
    func_02042acc();
    func_0203e94c();
    mUnk_2be = 0;
    func_02042e3c(0);
    SetState(0x1f);
}

void UnkStruct_020346f0::func_020439cc() {
    UnkStruct_020346f0 *b;
    for (b = mUnk_48c->mUnk_00; b != 0; b = b->mUnk_490) {
        if (b != this && (b->mUnk_418 & 0x10) != 0 && b->mUnk_4a0 == 2) {
            if (vfunc_4() == 0x52) {
                func_0202cd68(this, 0x51);
            }
            b->mUnk_66d = 1;
        }
    }
}

int UnkStruct_020346f0::func_0204399c(Unk02003260A *b) {
    func_02007830((Unk02003260G *) &mUnk_608, b);
    mUnk_2be = 0;
    SetAnimation(5);
    SetState(0x4e);
    return 1;
}

int UnkStruct_020346f0::func_020438f4(Unk02003260A *b) {
    if (mState == 0x4c && mStep == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        *(Vec3 *) &mTargetX = func_0205675c(&mUnk_2f8, vfunc_10());
        mUnk_2be = 0;
        if (mUnk_4e4 != 0) {
            SetAnimation(10);
        } else {
            SetAnimation(5);
        }
        ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(0x41);
        mStep = 2;
        return 1;
    }
    return 0;
}
