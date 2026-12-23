#include "main/code_02041584.h"
#include "main/code_020319dc.h"
#include "main/code_0203041c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02041724.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"

#pragma thumb on

// Runs to a point away from the player or target, then turns around.
void Pokemon::UpdateRetreatState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 goal;
    Vec3 probe;
    Vec3 position;
    int i = 0;
    int angle;
    int length;
    int sine;
    Vec3 *target;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            if (mKind == 0) {

                s16 *sineTable = gSinCosTable;
                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            angle = GetPlayerHeading();
                            heading = WrapRadians(angle + 0x3244 + MapRandomSigned(0xc91));
                            break;
                        case 1:
                            heading = WrapRadians(GetPlayerHeading() + 0x4b66);
                            break;
                        case 2:
                            heading = WrapRadians(GetPlayerHeading() + 0x1922);
                            break;
                        case 3:
                            angle = GetPlayerHeading();
                            heading = WrapRadians(angle + 0x3244 + MapRandomSigned(0x1922));
                            break;
                    }
                    goal = *GetPlayerPosition();
                    length = (GetNearDistance() >> 9) * 2;
                    if (heading >= 0) {
                        sine = sineTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -sineTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    goal.x = goal.x - ((length * sine) >> 3);
                    angle = heading;
                    if (angle < 0) {
                        angle = -angle;
                    }
                    goal.z = goal.z - ((length * sineTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 3);
                    mTarget.x = goal.x;
                    mTarget.y = goal.y;
                    mTarget.z = goal.z;
                    if (IsBlockedPosition(&goal) != 0) {
                        continue;
                    }
                    if (mIgnoresHomeArea != 0) {
                        break;
                    }
                    probe = goal;
                    if (IsInHomeArea(&probe) != 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    SetState(26);
                    return;
                }
            } else {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) != 0) {
                    mTarget.x = targetPos.x;
                    mTarget.y = targetPos.y;
                    mTarget.z = targetPos.z;
                    angle = GetTargetHeading();
                    heading = WrapRadians(angle + 0x3244 + MapRandomSigned(0xc91));
                    target = &mTarget;
                    goal = *target;
                    length = (GetFarDistance() >> 9) * 2 / 8;
                    if (heading >= 0) {
                        sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    goal.x = goal.x - length * sine;
                    angle = heading;
                    if (angle < 0) {
                        angle = -angle;
                    }
                    goal.z = goal.z - length * gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    mTarget.x = goal.x;
                    mTarget.y = goal.y;
                    mTarget.z = goal.z;
                } else {
                    SetState(2);
                    return;
                }
            }
            SetMoveAnimation();
            mTurnHeading = GetTargetHeading();
            mAnim.mStepsPerCall = 2;
            mRunning = TRUE;
            ResetMoveState();
            if (mMoveKind == 4) {
                mStep = 10;
            } else {
                mAnim.mStepsPerCall = 2;
                mStep = 1;
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            angle = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mStateTimer = 60;
                mStep = 2;
            }
            break;
        case 2:
            if (mKind == 0 && mIgnoresHomeArea == 0) {
                position = *GetPosition();
                if (IsInHomeArea(&position) == 0) {
                    i = 1;
                }
            }
            if (AdvanceMove(move, GetRunSpeed()) != 0 || i != 0) {
                mTurnHeading = WrapRadians(mTurnHeading + 0x3244);
                mStep = 3;
            } else if (mStateTimer == 0) {
                if (mFlying != 0 || GetPosition()->y == 0) {
                    mTurnHeading = WrapRadians(mTurnHeading + 0x3244);
                    mStep = 3;
                }
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            angle = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(2);
            }
            break;
        case 10:
            heading = WrapRadians(mTurnHeading + 0x3244);
            TurnTowardHeading(heading);
            angle = ComputeTurnStep(mHeading, heading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mHeading = GetTargetHeading();
                SetAnimation(5);
                mStep = 11;
            }
            break;
        case 11:
            AdvanceMove(move, GetRunSpeed());
            if (IsAnimEnding(&mAnim, mData) != 0) {
                heading = WrapRadians(mHeading + 0x3244);
                mHeading = heading;
                SetState(2);
            }
            break;
    }
    if (mSpawnsEffect7a != 0 && (mUpdateFrames & 0x1f) == 0 && mHidden == 0) {
        SpawnEffect7a();
    }
}
