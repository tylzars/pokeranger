#include "main/code_0203a618.h"
#include "main/code_020411d0.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020415d8.h"
#include "main/code_02041714.h"
#include "main/code_02042acc.h"
#include "main/code_02038a78.h"
#include "main/code_02038b44.h"
#include "main/code_02038fcc.h"
#include "main/code_020399c8.h"
#include "main/code_02039c4c.h"
#include "main/code_02039dac.h"
#include "main/code_02039ed8.h"
#include "main/code_02039f10.h"
#include "main/code_0203a368.h"

#pragma thumb on

s32 Pokemon::AdvanceMove(Vec3 *move, s32 speed) {
    s32 nextState;
    s32 f = 0;
    s32 distance = GetTargetDistance();
    if (mState == 11) {
        speed = GetRunSpeed();
    }
    s32 e = GetTurnSpeed();
    if (func_020043d8() == 0 && mMoveKind == 36) {
        e = e << 2;
        speed = speed << 2;
    }
    s32 g = mMoveKind;
    if (mKind == 1 && g == 12) {
        g = 0;
    }
    switch (g) {
        case 6:
        case 7:
        case 8:
            nextState = AdvanceJumpMove(move, speed);
            break;
        case 5:
            nextState = AdvanceSlowingMove(move, speed);
            break;
        case 14:
            nextState = AdvanceSwerveMove(move, speed);
            break;
        case 10:
            nextState = AdvanceFacingMove(move, speed);
            break;
        case 12:
            nextState = AdvanceWeaveMove(move, speed);
            break;
        case 13:
            nextState = AdvanceZigzagMove(move, speed);
            break;
        case 21:
        case 24:
            f = 1;
            nextState = AdvanceGlideMove(move, speed);
            break;
        case 22:
            f = 1;
            nextState = AdvanceSlopeMove(move, speed);
            break;
        case 16:
            f = 1;
            nextState = AdvanceRiseAndFallMove(move, speed);
            break;
        case 20:
            f = 1;
            nextState = AdvanceHoverMove(move, speed);
            break;
        case 15:
        case 17:
        case 18:
        case 19:
        case 23:
        case 37:
            f = 1;
            nextState = AdvanceBobMove(move, speed);
            break;
        case 2:
            f = 1;
            nextState = AdvanceSteadyHeightMove(move, speed);
            break;
        case 4:
            nextState = AdvancePlainMove(move, speed);
            break;
        default:
            f = 1;
            nextState = AdvanceWalkMove(move, speed);
            break;
    }
    if (mUnk_6d3 != 0 && mUnk_6d2 == 0) {
        mTargetHeading = GetTargetHeading();
        s32 h = ComputeTurnStep(mHeading, mTargetHeading, e);
        h = WrapRadians(h + mHeading);
        mHeading = h;
        if (mUnk_6e0 == 0) {
            FaceHeading();
            mUnk_6e0 = 3;
        }
        s32 i = GetFacing();
        if (i != GetPokemonHeadingQuadrant(h)) {
            if (mUnk_6e0 != 0) {
                mUnk_6e0 = mUnk_6e0 - 1;
            }
        } else {
            mUnk_6e0 = 3;
        }
        if (mTargetHeading == mHeading) {
            mUnk_6d1 = 1;
        } else {
            mUnk_6d1 = 0;
            if (f == 0 || mUnk_6d8 != 0) {
                move->z = 0;
                move->x = move->z;
            }
        }
    }
    if (mUnk_6d8 != 0) {
        mUnk_6d8 = mUnk_6d8 - 1;
    }
    if (nextState != 0 && mState == 83 && distance < 0x1000) {
        u16 t = mTargetHeight > 0 ? 86 : 85;
        nextState = t;
    } else if (nextState != 0 && mKind == 2 && func_020022cc() == 203 && mNoActionTimer == 0 &&
               mSpeciesTimerExpired != 0 && mFlying != 0) {
        mFlying = 0;
        nextState = 88;
    }
    if (mState == 11) {
        if (mMoveKind != 36 && GetAnimation() == 8) {
            move->z = 0;
            move->x = move->z;
        }
        if (nextState != 0) {
            StopRecordEffect();
        }
    }
    return nextState;
}
