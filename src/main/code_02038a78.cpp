#include "main/code_02038a78.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204307c.h"

u16 UnkStruct_020346f0::AdvancePlainMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    int distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = 0;
        if (mState == 25) {
            mUnk_6d3 = 0;
        } else {
            SetAnimation(1);
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else {
        int e = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (e < 0) {
            e = -e;
        }
        if (e >= 0xc91) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mUnk_627 != 0) {
        nextState = GetRestState();
    }
    return nextState;
}
