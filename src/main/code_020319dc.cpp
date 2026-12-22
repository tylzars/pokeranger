#include "main/code_02041584.h"
#include "main/code_020319dc.h"
#include "main/code_0203041c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02041724.h"
#include "main/code_02043d44.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"

#pragma thumb on

// Runs to a point away from the player or target, then turns around.
void UnkStruct_020346f0::UpdateRetreatState(Vec3 *move) {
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
            func_02042794();
            if (mKind == 0) {

                s16 *sineTable = data_020df688;
                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            angle = GetPlayerHeading();
                            heading = func_0204487c(angle + 0x3244 + func_02044aa0(0xc91));
                            break;
                        case 1:
                            heading = func_0204487c(GetPlayerHeading() + 0x4b66);
                            break;
                        case 2:
                            heading = func_0204487c(GetPlayerHeading() + 0x1922);
                            break;
                        case 3:
                            angle = GetPlayerHeading();
                            heading = func_0204487c(angle + 0x3244 + func_02044aa0(0x1922));
                            break;
                    }
                    goal = *func_02044934();
                    length = (func_02043d84() >> 9) * 2;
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
                    mTargetX = goal.x;
                    mTargetY = goal.y;
                    mTargetZ = goal.z;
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
                if (func_02040868(this, &targetPos, &heading, &distance) != 0) {
                    mTargetX = targetPos.x;
                    mTargetY = targetPos.y;
                    mTargetZ = targetPos.z;
                    angle = GetTargetHeading();
                    heading = func_0204487c(angle + 0x3244 + func_02044aa0(0xc91));
                    target = (Vec3 *) &mTargetX;
                    goal = *target;
                    length = (func_02043d44() >> 9) * 2 / 8;
                    if (heading >= 0) {
                        sine = data_020df688[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -data_020df688[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    goal.x = goal.x - length * sine;
                    angle = heading;
                    if (angle < 0) {
                        angle = -angle;
                    }
                    goal.z = goal.z - length * data_020df688[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    mTargetX = goal.x;
                    mTargetY = goal.y;
                    mTargetZ = goal.z;
                } else {
                    SetState(2);
                    return;
                }
            }
            func_02041584();
            mTurnHeading = GetTargetHeading();
            mUnk_2b6 = 2;
            mRunning = TRUE;
            ResetMoveState();
            if (mMoveKind == 4) {
                mStep = 10;
            } else {
                mUnk_2b6 = 2;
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
            angle = func_02044728(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mUnk_61c = 60;
                mStep = 2;
            }
            break;
        case 2:
            if (mKind == 0 && mIgnoresHomeArea == 0) {
                position = *vfunc_76();
                if (IsInHomeArea(&position) == 0) {
                    i = 1;
                }
            }
            if (AdvanceMove(move, GetRunSpeed()) != 0 || i != 0) {
                mTurnHeading = func_0204487c(mTurnHeading + 0x3244);
                mStep = 3;
            } else if (mUnk_61c == 0) {
                if (mUnk_623 != 0 || vfunc_76()->y == 0) {
                    mTurnHeading = func_0204487c(mTurnHeading + 0x3244);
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
            angle = func_02044728(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(2);
            }
            break;
        case 10:
            heading = func_0204487c(mTurnHeading + 0x3244);
            TurnTowardHeading(heading);
            angle = func_02044728(mHeading, heading, 0x3243);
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
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                heading = func_0204487c(mHeading + 0x3244);
                mHeading = heading;
                SetState(2);
            }
            break;
    }
    if (mUnk_666 != 0 && (mUnk_620 & 0x1f) == 0 && mUnk_65d == 0) {
        func_020425e0();
    }
}
