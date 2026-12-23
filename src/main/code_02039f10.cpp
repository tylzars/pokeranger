#include "main/code_02039f10.h"
#include "main/code_02041324.h"
#include "main/code_020411d0.h"
#include "main/code_02041714.h"
#include "main/code_02042b4c.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"

u16 UnkStruct_020346f0::AdvanceJumpMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(1);
        mTargetHeading = GetTargetHeading();
        if (vfunc_76()->y <= 0) {
            mVelocityY = GetJumpVelocity();
            if (mMoveKind == 8) {
                if (mKind == 0 || mKind == 2) {
                    if (MapRandomBelow(100) < GetIdleActionChance()) {
                        mVelocityY <<= 1;
                    }
                }
            }
        }
    } else if (GetAnimation() == 1) {
        mVelocityY += mBaseFallAccel;
        move->y = mVelocityY;
        AddHeadingStep(move, speed, mHeading);
        if (distance < 0x1000) {
            mUnk_6d2 = 1;
        }
        if (mKind == 1 && mUnk_6d2 != 0) {
            if (distance > 0x1000) {
                distance = 0x1000;
            }
            move->x = move->x * distance >> 12;
            move->z = move->z * distance >> 12;
        }
        if (move->y + vfunc_76()->y < 0) {
            move->y = -vfunc_76()->y;
            mRetargetTimer = mRecord->mUnk_16;
            if (mRetargetTimer > 1) {
                SetAnimation(0);
            } else {
                mRetargetTimer = 1;
            }
            if (mUnk_6d2 != 0) {
                nextState = GetRestState();
            }
            if (nextState == 0 && mUnk_627 != 0) {
                nextState = GetRestState();
            }
        }
    }
    return nextState;
}

u16 UnkStruct_020346f0::AdvanceSlowingMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    if (DecrementRetargetTimer()) {
        mMoveStarting = 0;
        mUnk_6e4[0] = GetRunSpeed();
        mUnk_6e4[1] = mUnk_6e4[0] / 30;
        mTargetHeading = GetTargetHeading();
        if (mState == 22) {
            SetAnimation(1);
        }
    } else {
        if (distance < speed * 2) {
            mUnk_6d2 = 1;
        }
        e = mUnk_6e4[0];
        if (e < speed) {
            e = speed;
            if (mUnk_6d2 != 0) {
                nextState = GetRestState();
            } else if (MapRandomBelow(10) == 0) {
                mRetargetTimer = 1;
            }
        } else {
            mUnk_6e4[0] = e - mUnk_6e4[1];
        }
        AddHeadingStep(move, e, mHeading);
        if (mKind == 1 && mUnk_6d2 != 0) {
            if (distance > 0x1000) {
                distance = 0x1000;
            }
            move->x = move->x * distance >> 12;
            move->z = move->z * distance >> 12;
        }
    }
    if (nextState == 0 && mUnk_627 != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Throws the heading off to a random side at each retarget.
u16 UnkStruct_020346f0::AdvanceSwerveMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 v;
    mVelocityY = 0x200;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (mState != 36 && GetAnimation() != 13) {
            if (mUnk_4f8 != 0) {
                SetAnimation(15);
            } else {
                SetAnimation(13);
            }
        }
        mRetargetTimer = MapRandomBelow(60) + 30;
        mTargetHeading = GetTargetHeading();
        v = mHeading;
        mHeading = WrapRadians(v + MapRandomSigned(2) * 0x1922);
        if (mState == 22) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
    }
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mUnk_2a8, mUnk_38)) {
            SetAnimation(13);
        }
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < 0x1000) {
        if (distance < speed * 2) {
            move->z = 0;
            move->x = move->z;
        }
        move->y = -mVelocityY;
        if (move->y + vfunc_76()->y <= 0) {
            move->y = -vfunc_76()->y;
            nextState = 4;
        }
    } else if (vfunc_76()->y < mTargetHeight) {
        move->y = mVelocityY;
    } else if (vfunc_76()->y > mTargetHeight) {
        move->y = -mVelocityY;
    } else {
        move->y = 0;
    }
    if (nextState == 0 && mUnk_627 != 0) {
        nextState = GetRestState();
    }
    return nextState;
}
