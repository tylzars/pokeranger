#include "main/code_02039dac.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"

u16 UnkStruct_020346f0::AdvanceWeaveMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 v;
    s32 e;
    s32 k;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        SetAnimation(1);
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
        mUnk_6e4[0] = nextState;
    }
    v = mHeading;
    if (distance < speed * 20) {
        AddHeadingStep(move, speed, v);
        if (distance < speed * 2) {
            nextState = GetRestState();
        }
    } else {
        e = 0;
        if (mRetargetTimer >= 15 && mRetargetTimer < 45) {
            e = 1;
        }
        mUnk_6e4[0] += e ? 107 : -107;
        e = mUnk_6e4[0];
        if (e >= 0) {
            k = data_020df688[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            k = -data_020df688[(((-e << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        AddHeadingStep(move, speed, func_0204487c(v + k));
        if (distance < speed * 16) {
            nextState = GetRestState();
        }
    }
    if (nextState == 0 && mUnk_627 != 0) {
        nextState = GetRestState();
    }
    return nextState;
}
