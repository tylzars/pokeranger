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
            if (GetAnimation() != 13) {
                if (mAnimData15 != 0) {
                    SetAnimation(15);
                }
            }
            mTargetHeading = GetTargetHeading();
            switch (mState) {
                case 83:
                    mTargetHeight = GetRandomHeight();
                    break;
                case 22:
                    mTargetHeight = 0;
                    break;
                case 102:
                case 103:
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
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mAnim, mData)) {
            SetAnimation(13);
        }
    } else if (move->y > 0) {
        SetAnimation(12);
    } else {
        SetAnimation(13);
    }
    if (distance < speed * 2) {
        move->z = 0;
        move->x = move->z;
        if (move->y == 0 || ABS(mTargetHeight - GetPosition()->y) < ABS(move->y) * 2) {
            nextState = mTargetHeight > 0 ? 5 : 4;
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
            if (GetAnimation() != 13) {
                if (mAnimData15 != 0) {
                    SetAnimation(15);
                } else {
                    SetAnimation(13);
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
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mAnim, mData)) {
            SetAnimation(13);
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
        nextState = 4;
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
        if (GetAnimation() != 13) {
            if (mAnimData15 != 0) {
                SetAnimation(15);
            } else {
                SetAnimation(13);
            }
        }
        mTargetHeading = GetTargetHeading();
        switch (mState) {
            case 22:
            case 51:
            case 77:
            case 78:
                mNeedsHeightToArrive = TRUE;
                mTargetHeight = 0;
                break;
            default:
                mTargetHeight = GetRandomHeight();
                break;
        }
    }
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mAnim, mData)) {
            SetAnimation(13);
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
                nextState = 5;
            }
        } else {
            nextState = 5;
        }
    }
    if (nextState == 0) {
        if (GetPosition()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

s32 Pokemon::AdvanceBobMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 bobOffset;
    s32 value;
    s32 sine;
    s32 heading;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = FALSE;
            mBobAngle = 0;
            mMoveValues[0] = 0;
        }
        if (mState != 24 && GetAnimation() != 13) {
            if (mAnimData15 != 0) {
                SetAnimation(15);
            } else {
                SetAnimation(13);
            }
        }
        mTargetHeading = GetTargetHeading();
        value = distance / speed;
        if (mState == 22) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
        mVelocityY = (mTargetHeight - GetPosition()->y) / value;
    }
    if (GetAnimation() == 15) {
        if (IsAnimEnding(&mAnim, mData)) {
            SetAnimation(13);
        }
    }
    bobOffset = NextBobOffset(speed);
    switch (mMoveKind) {
        case 23:
            value = (mMoveValues[0] & 32) ? 0xc91 : -0xc91;
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            if (value >= 0) {
                sine = gSinCosTable[(((value << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                sine = -gSinCosTable[(((-value << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            AddHeadingStep(move, speed, heading + sine);
            break;
        case 18:
            value = gSinCosTable[(((mMoveValues[0] << 10) & 0xffff) >> 4) << 1] * 0xc91 >> 12;
            mMoveValues[0]++;
            move->y = mVelocityY + bobOffset;
            heading = mHeading;
            if (value >= 0) {
                sine = gSinCosTable[(((value << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                sine = -gSinCosTable[(((-value << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            AddHeadingStep(move, speed, heading + sine);
            break;
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 37:
        default:
            move->y = mVelocityY + bobOffset;
            AddHeadingStep(move, speed, mHeading);
            break;
    }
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
        if (mKind == 3) {
            nextState = 99;
        } else if (GetMaxRestTime() > 0) {
            nextState = 5;
        } else {
            nextState = 2;
        }
    } else if (distance < speed * 60) {
        s32 turnStep = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (turnStep < 0) {
            turnStep = -turnStep;
        }
        if (turnStep >= 0xc91) {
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
