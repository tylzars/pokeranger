#include "main/code_020399c8.h"
#include "fixed_vector_math.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02042c50.h"
#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

// Height and ground distance run out together.
u16 UnkStruct_020346f0::AdvanceGlideMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    s32 f;
    mTargetHeading = GetTargetHeading();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = 0;
            if (mState == 22) {
                mTargetHeight = 0;
            } else {
                u32 g = func_02044ab4(100);
                if (g < GetHeightChangeChance() || mTargetHeight == 0) {
                    if (mMoveKind == 24) {
                        mTargetHeight = GetRandomHeight();
                    } else {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                }
            }
            if (mState == 11) {
                SetState11Animation();
            } else if (GetAnimation() != 13) {
                if (mUnk_4f8) {
                    SetAnimation(15);
                } else {
                    SetAnimation(13);
                }
            }
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mRetargetTimer = 60;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        if (mState == 11) {
            SetState11Animation();
            mMoveEffectFrames = 0;
        } else if (GetAnimation() == 15) {
            SetAnimation(13);
        }
    }
    UpdateMoveEffect();
    e = FX_DivS32(distance, speed);
    if (e < 1) {
        e = 1;
    }
    mVelocityY = FX_DivS32(mTargetHeight - vfunc_76()->y, e);
    s32 h = mVelocityY;
    if ((h < 0 ? -h : h) > speed) {
        mVelocityY = h > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + vfunc_76()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + vfunc_76()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 ||
            (mTargetHeight - vfunc_76()->y < 0 ? -(mTargetHeight - vfunc_76()->y) : mTargetHeight - vfunc_76()->y) <
                (move->y < 0 ? -move->y : move->y) * 2) {
            nextState = mTargetHeight > 0 ? 5 : 4;
        }
    }
    if (nextState == 0) {
        if (vfunc_76()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}
