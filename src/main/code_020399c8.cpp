#include "main/code_020399c8.h"
#include "fixed_vector_math.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02042c50.h"
#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

// Height and ground distance run out together.
u16 Pokemon::AdvanceGlideMove(Vec3 *move, s32 speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    s32 unused;
    mTargetHeading = GetTargetHeading();
    if (DecrementRetargetTimer()) {
        if (mMoveStarting) {
            mMoveEffectFrames = 0;
            mMoveStarting = FALSE;
            if (mState == POKEMON_STATE_CHASE) {
                mTargetHeight = 0;
            } else {
                u32 roll = MapRandomBelow(100);
                if (roll < GetHeightChangeChance() || mTargetHeight == 0) {
                    if (mMoveKind == POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT) {
                        mTargetHeight = GetRandomHeight();
                    } else {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                }
            }
            if (mState == POKEMON_STATE_MOVE_ATTACK) {
                SetMoveAttackAnim();
            } else if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            }
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (mAnim.IsAnimEnding(mData)) {
        if (mState == POKEMON_STATE_MOVE_ATTACK) {
            SetMoveAttackAnim();
            mMoveEffectFrames = 0;
        } else if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    UpdateMoveEffect();
    frames = FX_DivS32(distance, speed);
    if (frames < 1) {
        frames = 1;
    }
    mVelocityY = FX_DivS32(mTargetHeight - GetPosition()->y, frames);
    s32 velocity = mVelocityY;
    if ((velocity < 0 ? -velocity : velocity) > speed) {
        mVelocityY = velocity > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 || (mTargetHeight - GetPosition()->y < 0
                                 ? -(mTargetHeight - GetPosition()->y)
                                 : mTargetHeight - GetPosition()->y) < (move->y < 0 ? -move->y : move->y) * 2) {
            nextState = mTargetHeight > 0 ? POKEMON_STATE_AIR_REST : POKEMON_STATE_GROUND_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}
