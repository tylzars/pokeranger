#include "main/code_0203a368.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_0204307c.h"

#pragma thumb on

u16 UnkStruct_020346f0::AdvanceWalkMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
        }
        mMoveStarting = 0;
        switch (mState) {
            case 11:
                SetState11Animation();
                break;
            case 22:
            case 24:
            case 25:
            case 29:
            case 56:
                break;
            default:
                switch (mMoveKind) {
                    case 26:
                        SetAnimation(5);
                        break;
                    case 36:
                        if (mKind == 2) {
                            SetAnimation(13);
                        }
                        break;
                    default:
                        SetAnimation(1);
                        break;
                }
                break;
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        if (mState == 11) {
            SetState11Animation();
            mMoveEffectFrames = 0;
        }
    }
    UpdateMoveEffect();
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else if (distance < speed * 60) {
        s32 e = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (e < 0) {
            e = -e;
        }
        if (e >= 0xc91) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mUnk_627) {
        nextState = GetRestState();
    }
    return nextState;
}
