#include "main/code_02037290.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020413cc.h"
#include "main/code_02042b4c.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_02040d7c.h"
#include "main/code_02041714.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02042d84.h"
#include "main/code_02044934.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_020020d4.h"
#include "main/code_02042e7c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203750c(Vec3 *b) {
    Vec3 d;
    Vec3 c;
    s32 e;
    s32 f;

    switch (mStep) {
        case 0:
            c = GetFocusPosition(this);
            d.x = c.x;
            d.y = c.y;
            d.z = c.z;
            mTurnHeading = WrapRadians(GetPointHeading(&d));
            if (GetAnimation() == 8) {
                mStep = 2;
            } else {
                mStep = 1;
            }
            break;
        case 1:
            e = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x648) {
                SetState(8);
                break;
            }
            f = mHeading;
            mHeading = WrapRadians(f + ComputeTurnStep(f, mTurnHeading, GetTurnSpeed()));
            FaceHeading();
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                mHeading = mTurnHeading;
                FaceHeading();
                SetState(8);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02037400(Vec3 *b) {
    u32 c;

    switch (mStep) {
        case 0:
            mVelocityY += mUnk_604;
            b->y = mVelocityY;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_02042e3c(1);
                mUnk_624 = 0;
                c = mUnk_4a8;
                if (c & 0x80) {
                    mUnk_4fc[0].func_v2(0x54);
                } else if (c & 0x40) {
                    mUnk_4fc[0].func_v2(0x40);
                }
                mStateTimer = 10;
                mStep = 1;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                if (mKind == 0) {
                    ResetActionFields();
                    Vec3 *p = GetPlayerPosition();
                    mTargetX = p->x;
                    mTargetY = p->y;
                    mTargetZ = p->z;
                    mTargetSet = 1;
                    SetState(3);
                } else {
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_02037290(Vec3 *b) {
    s32 c;

    switch (mStep) {
        case 0:
            SetMoveAnimation();
            func_02042e7c();
            mHeading = GetTargetHeading();
            FaceHeading();
            if (mState == 16 || mState == 18) {
                if (mState == 16) {
                    mVelocityY = 0;
                } else {
                    mVelocityY = 0x1000;
                }
                mFallAccel = ComputeFallAccel(this, 0x1000);
                mStateValue = ScaleBySpeedRate(this, 0x400);
            } else {
                mVelocityY = GetJumpVelocity();
                mFallAccel = mUnk_604;
                mStateValue = GetRunSpeed();
            }
            mStep = 1;
            break;
        case 1:
            b->y = mVelocityY;
            AddHeadingStep(b, mStateValue, mHeading);
            mVelocityY += mFallAccel;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_02042e3c(1);
                mUnk_624 = 0;
                if (mState == 18) {
                    mTurnHeading = GetPlayerHeading();
                    mStep = 2;
                } else {
                    SetState(2);
                }
            }
            break;
        case 2:
            mHeading = mTurnHeading;
            FaceHeading();
            c = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (c < 0) {
                c = -c;
            }
            if (c < 0x648) {
                SetState(2);
            }
            break;
    }
}
