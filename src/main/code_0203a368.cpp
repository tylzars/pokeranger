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

// One frame of moving to the target; returns a rest state once there or stopped by a wall, else zero.
u16 Pokemon::AdvanceWalkMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
        }
        mMoveStarting = FALSE;
        switch (mState) {
            case POKEMON_STATE_MOVE_ATTACK:
                SetMoveAttackAnim();
                break;
            case POKEMON_STATE_CHASE:
            case POKEMON_STATE_RUN_PAST:
            case POKEMON_STATE_RETREAT:
            case POKEMON_STATE_RETURN_HOME:
            case POKEMON_STATE_OUT_AND_BACK:
                break;
            default:
                switch (mMoveKind) {
                    case POKEMON_MOVE_KIND_ABILITY_ANIM:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                    case 36:
                        if (mKind == POKEMON_KIND_CAPTURE) {
                            SetAnimation(POKEMON_ANIM_FLY);
                        }
                        break;
                    default:
                        SetAnimation(POKEMON_ANIM_WALK);
                        break;
                }
                break;
        }
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 60;
    }
    if (mAnim.IsAnimEnding(mData)) {
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
            mMoveEffectFrames = 0;
        }
    }
    UpdateMoveEffect();
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        nextState = GetRestState();
    } else if (distance < speed * 60) {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        // Near the target but facing well away from it, it stands still while it turns.
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0 && mHitWall) {
        nextState = GetRestState();
    }
    return nextState;
}
