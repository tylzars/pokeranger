#include "main/code_02038b44.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041324.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02042c94.h"
#include "main/code_0204307c.h"

#pragma thumb on

// Height goes to the target height at a step recomputed at each retarget.
u16 UnkStruct_020346f0::AdvanceSteadyHeightMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = 0;
        }
        switch (mState) {
            case 22:
                mTargetHeight = 0;
                break;
            case 11:
                mTargetHeight = GetRandomHeight();
                break;
            case 101:
                break;
            default:
                switch (vfunc_4()) {
                    case 8:
                        mTargetHeight = GetRandomHeight();
                        break;
                    case 6:
                        mTargetHeight = 0;
                        break;
                    case 219:
                        if (mUnk_623) {
                            mTargetHeight = GetRandomHeight();
                        } else {
                            mTargetHeight = 0;
                        }
                        break;
                    default:
                        if (distance >= 0xa000) {
                            mTargetHeight = GetRandomHeight();
                        } else {
                            mTargetHeight = 0;
                        }
                        break;
                }
                break;
        }
        if (mState == 11) {
            SetState11Animation();
        } else {
            if (mTargetHeight > 0 || vfunc_76()->y > 0) {
                if (GetAnimation() != 13) {
                    if (mUnk_4f8) {
                        SetAnimation(15);
                    } else {
                        SetAnimation(13);
                    }
                }
            } else {
                if (GetAnimation() == 13) {
                    if (mFlyStandDesc) {
                        SetAnimation(14);
                    } else {
                        SetAnimation(1);
                    }
                } else {
                    SetAnimation(1);
                }
            }
        }
        s32 e;
        if (mTargetHeight - vfunc_76()->y < 0) {
            e = -(mTargetHeight - vfunc_76()->y);
        } else {
            e = mTargetHeight - vfunc_76()->y;
        }
        e = e / 60;
        if (e < 68) {
            e = 68;
        }
        mUnk_6e4[0] = e;
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 300;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        mMoveEffectFrames = 0;
        if (mState == 11) {
            SetState11Animation();
        } else {
            switch (GetAnimation()) {
                case 15:
                    SetAnimation(13);
                    break;
                case 14:
                    SetAnimation(1);
                    break;
            }
        }
    }
    UpdateMoveEffect();
    if (vfunc_76()->y < mTargetHeight) {
        move->y = mUnk_6e4[0];
    }
    if (vfunc_76()->y > mTargetHeight) {
        move->y = -mUnk_6e4[0];
    }
    if (move->y > 0) {
        if (move->y + vfunc_76()->y > mTargetHeight) {
            move->y = mTargetHeight - vfunc_76()->y;
        }
    }
    if (move->y < 0) {
        if (move->y + vfunc_76()->y < 0) {
            move->y = -vfunc_76()->y;
        }
    }
    if (mTargetHeight == 0) {
        if (vfunc_76()->y == 0) {
            SetAnimation(1);
        }
    }
    if (mState != 101) {
        s32 g = GetAnimation();
        if (g == 3 || g == 13) {
            speed = GetRunSpeed();
        }
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        move->x = move->z = 0;
        if (mTargetHeight == vfunc_76()->y) {
            s32 h = GetAnimation();
            if (h != 14 && h != 15) {
                nextState = GetRestState();
            }
        }
    } else if (distance < speed * 60) {
        s32 i = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (i < 0) {
            i = -i;
        }
        if (i >= 0xc91) {
            move->x = move->z = 0;
        }
    }
    if (nextState == 0 && mUnk_627) {
        nextState = GetRestState();
    }
    return nextState;
}
