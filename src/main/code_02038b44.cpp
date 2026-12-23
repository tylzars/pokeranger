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
u16 Pokemon::AdvanceSteadyHeightMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = FALSE;
        }
        switch (mState) {
            case POKEMON_STATE_CHASE:
                mTargetHeight = 0;
                break;
            case POKEMON_STATE_MOVE_ATTACK:
                mTargetHeight = GetRandomHeight();
                break;
            case POKEMON_STATE_MOVE_TO_POINT:
                break;
            default:
                switch (GetCharacterId()) {
                    case SPECIES_LIZAADON_A:
                        mTargetHeight = GetRandomHeight();
                        break;
                    case 6:
                        mTargetHeight = 0;
                        break;
                    case SPECIES_BOOMANDA:
                        if (mFlying) {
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
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
        } else {
            if (mTargetHeight > 0 || GetPosition()->y > 0) {
                if (GetAnimation() != POKEMON_ANIM_FLY) {
                    if (mStandFlyDesc) {
                        SetAnimation(POKEMON_ANIM_STAND_FLY);
                    } else {
                        SetAnimation(POKEMON_ANIM_FLY);
                    }
                }
            } else {
                if (GetAnimation() == POKEMON_ANIM_FLY) {
                    if (mFlyStandDesc) {
                        SetAnimation(POKEMON_ANIM_FLY_STAND);
                    } else {
                        SetAnimation(POKEMON_ANIM_WALK);
                    }
                } else {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
        }
        s32 climbRate;
        if (mTargetHeight - GetPosition()->y < 0) {
            climbRate = -(mTargetHeight - GetPosition()->y);
        } else {
            climbRate = mTargetHeight - GetPosition()->y;
        }
        climbRate = climbRate / 60;
        if (climbRate < 68) {
            climbRate = 68;
        }
        mMoveValues[0] = climbRate;
        mTargetHeading = GetTargetHeading();
        mRetargetTimer = 300;
    }
    if (mAnim.IsAnimEnding(mData)) {
        mMoveEffectFrames = 0;
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
        } else {
            switch (GetAnimation()) {
                case POKEMON_ANIM_STAND_FLY:
                    SetAnimation(POKEMON_ANIM_FLY);
                    break;
                case POKEMON_ANIM_FLY_STAND:
                    SetAnimation(POKEMON_ANIM_WALK);
                    break;
            }
        }
    }
    UpdateMoveEffect();
    if (GetPosition()->y < mTargetHeight) {
        move->y = mMoveValues[0];
    }
    if (GetPosition()->y > mTargetHeight) {
        move->y = -mMoveValues[0];
    }
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = mTargetHeight - GetPosition()->y;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < 0) {
            move->y = -GetPosition()->y;
        }
    }
    if (mTargetHeight == 0) {
        if (GetPosition()->y == 0) {
            SetAnimation(POKEMON_ANIM_WALK);
        }
    }
    if (mState != POKEMON_STATE_MOVE_TO_POINT) {
        s32 animation = GetAnimation();
        if (animation == POKEMON_ANIM_ATTACK1 || animation == POKEMON_ANIM_FLY) {
            speed = GetRunSpeed();
        }
    }
    AddHeadingStep(move, speed, mHeading);
    if (distance < speed * 2) {
        move->x = move->z = 0;
        if (mTargetHeight == GetPosition()->y) {
            s32 arriveAnimation = GetAnimation();
            if (arriveAnimation != POKEMON_ANIM_FLY_STAND && arriveAnimation != POKEMON_ANIM_STAND_FLY) {
                nextState = GetRestState();
            }
        }
    } else if (distance < speed * 60) {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->x = move->z = 0;
        }
    }
    if (nextState == 0 && mHitWall) {
        nextState = GetRestState();
    }
    return nextState;
}
