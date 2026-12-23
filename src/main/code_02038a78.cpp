#include "main/code_02038a78.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204307c.h"

u16 Pokemon::AdvancePlainMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    int distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        mMoveStarting = FALSE;
        if (mState == POKEMON_STATE_RETREAT) {
            mSteersToTarget = FALSE;
        } else {
            SetAnimation(POKEMON_ANIM_WALK);
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else {
        int turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}
