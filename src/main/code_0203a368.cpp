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
#include "main/code_020446f0.h"

#pragma thumb on

u16 UnkStruct_020346f0::func_0203a368(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mUnk_6da = 0;
        }
        mMoveStarting = 0;
        switch (mState) {
            case 11:
                func_0203a54c();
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
                        if (mUnk_4a0 == 2) {
                            SetAnimation(13);
                        }
                        break;
                    default:
                        SetAnimation(1);
                        break;
                }
                break;
        }
        mTargetHeading = func_020414fc();
        mRetargetTimer = 60;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        if (mState == 11) {
            func_0203a54c();
            mUnk_6da = 0;
        }
    }
    func_0203a4dc();
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else if (distance < speed * 60) {
        s32 e = func_02044728(mHeading, mTargetHeading, 0x3243);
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
