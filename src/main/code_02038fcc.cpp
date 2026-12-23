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
u16 UnkStruct_020346f0::AdvanceSlopeMove(Vec3 *move, int speed) {
    u16 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    u32 g;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = nextState;
            if (GetAnimation() != 13) {
                if (mUnk_4f8 != 0) {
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
                    g = func_02044ab4(100);
                    if (g < GetHeightChangeChance() || mTargetHeight == 0) {
                        mTargetHeight = mTargetHeight > 0 ? 0 : GetRandomHeight();
                    }
                    break;
            }
            mVelocityY = mTargetHeight - vfunc_76()->y;
            e = distance / speed;
            if (mVelocityY > 0) {
                e = e / 2;
            }
            if (e < 1) {
                e = 1;
            }
            mVelocityY = mVelocityY / e;
            if (ABS(mVelocityY) > speed) {
                mVelocityY = mVelocityY > 0 ? speed : -speed;
            }
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mRetargetTimer = 60;
    }
    if (mTargetHeight == 0) {
        e = distance / speed;
        if (e < 1) {
            e = 1;
        }
        mVelocityY = (mTargetHeight - vfunc_76()->y) / e;
        if (ABS(mVelocityY) > speed) {
            mVelocityY = mVelocityY > 0 ? speed : -speed;
        }
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + vfunc_76()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + vfunc_76()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    if (GetAnimation() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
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
        if (move->y == 0 || ABS(mTargetHeight - vfunc_76()->y) < ABS(move->y) * 2) {
            nextState = mTargetHeight > 0 ? 5 : 4;
        }
    }
    if (nextState == 0) {
        if (vfunc_76()->y <= 0) {
            move->y++;
        }
    }
    if (nextState == 0 && mUnk_627 != 0) {
        nextState = GetRestState();
    }
    return nextState;
}

// Climbs to a picked height, then comes down to the ground.
s32 UnkStruct_020346f0::AdvanceRiseAndFallMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = 0;
            if (GetAnimation() != 13) {
                if (mUnk_4f8 != 0) {
                    SetAnimation(15);
                } else {
                    SetAnimation(13);
                }
            }
            mTargetHeading = GetTargetHeading();
            mTargetHeight = GetRandomHeight();
            e = distance / speed;
            if (e < 1) {
                e = 1;
            }
            mVelocityY = ((mTargetHeight - vfunc_76()->y) / e) << 1;
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mRetargetTimer = 60;
    }
    if (GetAnimation() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            SetAnimation(13);
        }
    }
    if (mTargetHeight > 0) {
        if (vfunc_76()->y >= mTargetHeight) {
            mTargetHeight = 0;
        }
    }
    if (mTargetHeight == 0) {
        e = distance / speed;
        if (e < 1) {
            e = 1;
        }
        mVelocityY = -vfunc_76()->y / e;
    }
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    e = move->y;
    if (e > 0 && e + vfunc_76()->y > mTargetHeight) {
        move->y = mTargetHeight - vfunc_76()->y;
    } else if (e < 0 && move->y + vfunc_76()->y < mTargetHeight) {
        move->y = mTargetHeight - vfunc_76()->y;
    }
    if (distance < speed * 2) {
        nextState = 4;
    }
    if (nextState == 0) {
        if (vfunc_76()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

// Follows the target height and ends in the air rest state.
s32 UnkStruct_020346f0::AdvanceHoverMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    if (DecrementRetargetTimer()) {
        mMoveStarting = nextState;
        if (GetAnimation() != 13) {
            if (mUnk_4f8 != 0) {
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
                mUnk_6d4 = 1;
                mTargetHeight = 0;
                break;
            default:
                mTargetHeight = GetRandomHeight();
                break;
        }
    }
    if (GetAnimation() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            SetAnimation(13);
        }
    }
    e = distance / speed;
    if (e < 1) {
        e = 1;
    }
    mVelocityY = (mTargetHeight - vfunc_76()->y) / e;
    if (ABS(mVelocityY) > speed) {
        mVelocityY = mVelocityY > 0 ? speed : -speed;
    }
    move->y = mVelocityY;
    AddHeadingStep(move, speed, mHeading);
    if (move->y > 0) {
        if (move->y + vfunc_76()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + vfunc_76()->y < mTargetHeight) {
            move->y = 0;
        }
    }
    speed <<= 1;
    if (distance < speed) {
        move->z = 0;
        move->x = move->z;
        if (mUnk_6d4 != 0) {
            if (ABS(vfunc_76()->y - mTargetHeight) < speed) {
                nextState = 5;
            }
        } else {
            nextState = 5;
        }
    }
    if (nextState == 0) {
        if (vfunc_76()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}

s32 UnkStruct_020346f0::AdvanceBobMove(Vec3 *move, int speed) {
    s32 nextState = 0;
    s32 distance = GetTargetDistance();
    s32 e;
    s32 f;
    s32 k;
    s32 v;
    if (DecrementRetargetTimer()) {
        if (mMoveStarting != 0) {
            mMoveStarting = 0;
            mBobAngle = 0;
            mUnk_6e4[0] = 0;
        }
        if (mState != 24 && GetAnimation() != 13) {
            if (mUnk_4f8 != 0) {
                SetAnimation(15);
            } else {
                SetAnimation(13);
            }
        }
        mTargetHeading = GetTargetHeading();
        f = distance / speed;
        if (mState == 22) {
            mTargetHeight = 0;
        } else {
            mTargetHeight = GetRandomHeight();
        }
        mVelocityY = (mTargetHeight - vfunc_76()->y) / f;
    }
    if (GetAnimation() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            SetAnimation(13);
        }
    }
    e = NextBobOffset(speed);
    switch (mMoveKind) {
        case 23:
            f = (mUnk_6e4[0] & 32) ? 0xc91 : -0xc91;
            mUnk_6e4[0]++;
            move->y = mVelocityY + e;
            v = mHeading;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            AddHeadingStep(move, speed, v + k);
            break;
        case 18:
            f = data_020df688[(((mUnk_6e4[0] << 10) & 0xffff) >> 4) << 1] * 0xc91 >> 12;
            mUnk_6e4[0]++;
            move->y = mVelocityY + e;
            v = mHeading;
            if (f >= 0) {
                k = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                k = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            AddHeadingStep(move, speed, v + k);
            break;
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 37:
        default:
            move->y = mVelocityY + e;
            AddHeadingStep(move, speed, mHeading);
            break;
    }
    if (move->y > 0) {
        if (move->y + vfunc_76()->y > mTargetHeight) {
            move->y = 0;
        }
    }
    if (move->y < 0) {
        if (move->y + vfunc_76()->y < 0) {
            move->y = 0;
        }
    }
    if (distance < speed * 2 || mUnk_627 != 0) {
        if (mKind == 3) {
            nextState = 99;
        } else if (GetMaxRestTime() > 0) {
            nextState = 5;
        } else {
            nextState = 2;
        }
    } else if (distance < speed * 60) {
        s32 g = ComputeTurnStep(mHeading, mTargetHeading, 0x3243);
        if (g < 0) {
            g = -g;
        }
        if (g >= 0xc91) {
            move->z = 0;
            move->x = move->z;
        }
    }
    if (nextState == 0) {
        if (vfunc_76()->y <= 0) {
            move->y++;
        }
    }
    return nextState;
}
