#include "main/code_02038fcc.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_02038ecc.h"
#include "main/code_02041714.h"
#include "main/code_02042c94.h"
#include "main/code_0204124c.h"
#include "main/code_0204307c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02042c50.h"
#include "main/code_02044ab4.h"

// Height step set at each retarget, climbs in half the time; a target of 0 recomputes each call.
u16 Pokemon::AdvanceSlopeMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    u32 roll;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = nextState;
            if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc != 0) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                }
            }
            mTargetHeading = GetTargetHeading();
            switch (mState) {
                case POKEMON_STATE_RUN_TO_VIEW_EDGE:
                    mTargetHeight = GetRandomHeight();
                    break;
                case POKEMON_STATE_CHASE:
                    mTargetHeight = 0;
                    break;
                case POKEMON_STATE_CARRY_AWAY:
                case POKEMON_STATE_DELIVER:
                    break;
                default:
                    roll = MapRandomBelow(100);
                    if (roll < GetHeightChangeChance() || mTargetHeight == 0) {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                    break;
            }
            mVelocityY = mTargetHeight - GetPosition()->y;
            frames = distance / speed;
            if (mVelocityY > 0) {
                frames = frames / 2;
            }
            if (frames < 1) {
                frames = 1;
            }
            mVelocityY = mVelocityY / frames;
            if (ABS(mVelocityY) > speed) {
                mVelocityY = mVelocityY > 0 ? speed : -speed;
            }
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (mTargetHeight == 0) {
        frames = distance / speed;
        if (frames < 1) {
            frames = 1;
        }
        mVelocityY = (mTargetHeight - GetPosition()->y) / frames;
        if (ABS(mVelocityY) > speed) {
            mVelocityY = mVelocityY > 0 ? speed : -speed;
        }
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
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    } else if (move->y > 0) {
        SetAnimation(POKEMON_ANIM_HOVER);
    } else {
        SetAnimation(POKEMON_ANIM_FLY);
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 || ABS(mTargetHeight - GetPosition()->y) < ABS(move->y) * 2) {
            nextState = mTargetHeight > 0 ? POKEMON_STATE_AIR_REST : POKEMON_STATE_GROUND_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    if (nextState == 0 && mHitWall != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Climbs to a picked height, then comes down to the ground.
s32 Pokemon::AdvanceRiseAndFallMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 value;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = FALSE;
            if (GetAnimation() != POKEMON_ANIM_FLY) {
                if (mStandFlyDesc != 0) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            }
            mTargetHeading = GetTargetHeading();
            mTargetHeight = GetRandomHeight();
            value = distance / speed;
            if (value < 1) {
                value = 1;
            }
            mVelocityY = ((mTargetHeight - GetPosition()->y) / value) << 1;
        } else if (mReachedTargetHeading == 0) {
            mTurnInPlaceTimer = 60;
        }
        mRetargetTimer = 60;
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    if (mTargetHeight > 0) {
        if (GetPosition()->y >= mTargetHeight) {
            mTargetHeight = 0;
        }
    }
    if (mTargetHeight == 0) {
        value = distance / speed;
        if (value < 1) {
            value = 1;
        }
        mVelocityY = -GetPosition()->y / value;
    }
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    value = move->y;
    if (value > 0 && value + GetPosition()->y > mTargetHeight) {
        move->y = mTargetHeight - GetPosition()->y;
    } else if (value < 0 && move->y + GetPosition()->y < mTargetHeight) {
        move->y = mTargetHeight - GetPosition()->y;
    }
    if (distance < speed * 2) {
        nextState = POKEMON_STATE_GROUND_REST;
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Follows the target height and ends in the air rest state.
s32 Pokemon::AdvanceHoverMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 frames;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (GetAnimation() != POKEMON_ANIM_FLY) {
            if (mStandFlyDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_FLY);
            }
        }
        mTargetHeading = GetTargetHeading();
        switch (mState) {
            case POKEMON_STATE_CHASE:
            case POKEMON_STATE_LANDING:
            case POKEMON_STATE_RUN_TO_PLAYER:
            case POKEMON_STATE_RISE_AWAY:
                mNeedsHeightToArrive = TRUE;
                mTargetHeight = 0;
                break;
            default:
                mTargetHeight = GetRandomHeight();
                break;
        }
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    frames = distance / speed;
    if (frames < 1) {
        frames = 1;
    }
    mVelocityY = (mTargetHeight - GetPosition()->y) / frames;
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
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
    speed <<= 1;
    if (distance < speed) {
        move->z = 0;
        move->x = move->z;
        if (mNeedsHeightToArrive != 0) {
            if (ABS(GetPosition()->y - mTargetHeight) < speed) {
                nextState = POKEMON_STATE_AIR_REST;
            }
        } else {
            nextState = POKEMON_STATE_AIR_REST;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Flies a Pokemon toward its target, bobbing; returns a next state on arrival or at a wall.
s32 Pokemon::AdvanceBobMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 bobOffset;
    s32 value;
    s32 sine;
    s32 heading;
    // When a new target is due, pick a height and the climb rate to reach it on the way.
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = FALSE;
            mBobAngle = 0;
            mMoveValues[0] = 0;
        }
        if (mState != POKEMON_STATE_RUN_PAST && GetAnimation() != POKEMON_ANIM_FLY) {
            if (mStandFlyDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_FLY);
            } else {
                SetAnimation(POKEMON_ANIM_FLY);
            }
        }
        mTargetHeading = GetTargetHeading();
        value = distance / speed;
        if (mState == POKEMON_STATE_CHASE) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
        mVelocityY = (mTargetHeight - GetPosition()->y) / value;
    }
    if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
        if (mAnim.IsAnimEnding(mData)) {
            SetAnimation(POKEMON_ANIM_FLY);
        }
    }
    bobOffset = NextBobOffset(speed);
    // Two move kinds swerve from side to side.
    switch (mMoveKind) {
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
            value = (mMoveValues[0] & 32) ? RADIANS_EIGHTH_TURN : -RADIANS_EIGHTH_TURN;
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            sine = LookupSin(value);
            AddHeadingStep(move, speed, heading + sine);
            break;
        case POKEMON_MOVE_KIND_WEAVE_FLY:
            value = FROM_FIXED12(SIN_OF_ANGLE((mMoveValues[0] << 10) & 0xffff) * RADIANS_EIGHTH_TURN);
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            sine = LookupSin(value);
            AddHeadingStep(move, speed, heading + sine);
            break;
        case 15:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case 17:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
        default:
            move->y = mVelocityY + bobOffset;
            AddHeadingStep(move, speed, mHeading);
            break;
    }
    // Do not rise above the chosen height or sink below the ground.
    if (move->y > 0) {
        if (move->y + GetPosition()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + GetPosition()->y < 0) {
            move->y = 0;
        }
    }
    if (distance < speed * 2 || mHitWall != 0) {
        if (mKind == POKEMON_KIND_ASSIST) {
            nextState = 99;
        } else if (GetMaxRestTime() > 0) {
            nextState = POKEMON_STATE_AIR_REST;
        } else {
            nextState = POKEMON_STATE_DECIDE;
        }
    } else if (distance < speed * 60) {
        // Close but badly aimed: turn on the spot.
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= RADIANS_EIGHTH_TURN) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}
