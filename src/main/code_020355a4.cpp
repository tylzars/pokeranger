#include "main/code_020355a4.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_02041724.h"
#include "main/code_0204307c.h"
#include "main/code_0203fe8c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02035760.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"

#pragma thumb on

void Map::vfunc_51() {}

void UnkStruct_020346f0::func_02035678() {
    int b = GetCapturePercent();
    SetAnimation(0);
    mUnk_636 = 0;
    mUnk_639 = 0;
    ResetCaptureCount();
    SetCollisionEnabled(1);
    mUnk_638 = 0;
    ResetActionFields();
    s32 x = mNoActionTimer;
    if (x < 30) {
        mNoActionTimer = 30;
    }
    if (DoesVanish()) {
        SpawnEffectPairBelow();
        if (mUnk_626 != 0) {
            mHidden = 1;
        }
    }
    if (func_0203fdf4() != 0 && b >= 100) {
        int c = vfunc_4();
        if (c == 231 || c == 233 || c == 235) {
            mUnk_2f8->vfunc_51();
            SetState(115);
        } else {
            mStateValue = 1;
            SetState(94);
        }
    } else if (TryStartActionState() == 0) {
        SetState(2);
    }
}

void UnkStruct_020346f0::func_02035630() {
    int b = 0;
    switch (mRecord->mUnk_30->mUnk_25) {
        case 1:
            b = 1;
            break;
        case 2:
            b = 3;
            break;
        case 3:
            b = 5;
            break;
        case 4:
            b = 12;
            break;
        case 5:
            b = 13;
            break;
    }
    SetAnimation(b);
}

void UnkStruct_020346f0::func_020355a4() {
    s32 g;
    if (mUnk_714 == 0) {
        mStateValue = mStateValue + 1;
        s32 b = mRecord->mUnk_24->mUnk_0a;
        s32 c = (s16) mUnk_88;
        s32 d = ((mStateValue >> 2 & 1) != 0) ? (1) : (-1);
        g = b * d;
        mUnk_88 = g + c;
        s32 e = mUnk_3b0;
        s32 f = mUnk_3a8;
        mUnk_84 = f;
        mUnk_86 = e;
        if ((mStateValue - 2) % 16 == 0) {
            mUnk_714 = (u8) MapRandomBelow(20);
        }
    } else {
        mUnk_714 = mUnk_714 - 1;
    }
}
