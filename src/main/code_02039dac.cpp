#include "main/code_02039dac.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"

u16 Pokemon::AdvanceWeaveMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 heading;
    s32 value;
    s32 sine;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(1);
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
        mMoveValues[0] = nextState;
    }
    heading = mHeading;
    if (distance < speed * 20) {
        AddHeadingStep(move, speed, heading);
        if (distance < speed * 2) {
            nextState = GetRestState();
        }
    } else {
        value = 0;
        if (mRetargetTimer >= 15 && mRetargetTimer < 45) {
            value = 1;
        }
        mMoveValues[0] += value ? 107 : -107;
        value = mMoveValues[0];
        if (value >= 0) {
            sine = gSinCosTable[(((value << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-value << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        AddHeadingStep(move, speed, WrapRadians(heading + sine));
        if (distance < speed * 16) {
            nextState = GetRestState();
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}
