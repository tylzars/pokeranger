#include "main/code_020384c8.h"
#include "main/code_020a5c54.h"
#include "main/code_0203041c.h"
#include "main/code_0203ce74.h"
#include "main/code_02042e7c.h"
#include "main/code_020415d8.h"
#include "main/code_02047210.h"
#include "main/code_02042acc.h"
#include "main/code_020426a4.h"
#include "main/code_02041714.h"
#include "main/code_02041584.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203a618.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"

#pragma thumb on

// State handler for moving: turns to the target, moves, then picks the next state.
void UnkStruct_020346f0::AdvanceMoveState(Vec3 *move) {
    int blocked;
    int nextState;
    int d;
    s32 sine;
    s32 probeX;
    s32 cosine;
    int speed;
    Vec3 position;
    Vec3 probe;
    UpdateOvershootTargetAndClearCount();
    switch (mStep) {
        case 0:
            mHeading = GetFacingHeading(GetFacing());
            mTurnOnly = FALSE;
            if (mState != 101) {
                if (mKind == 1) {
                    if (data_020f18c8->vfunc_66()) {
                        Unk0204fe90 *view = (Unk0204fe90 *) mUnk_2f8;
                        if (func_0204fe90(view, vfunc_76(), -32, -32)) {
                            SetState(4);
                            return;
                        }
                    }
                }
                if (mTargetSet == 0 && mKind != 1) {
                    func_02040518(this);
                }
            }
            if (mState == 11) {
                func_020426a4();
                PlaySpeciesStreamSound();
                StopRecordEffect();
            }
            mTargetSet = FALSE;
            mStep = ShouldTurnFirst() ? 2 : 10;
            if (mTurnOnly != 0) {
                mStep = 20;
            }
            if (mMoveKind == 9) {
                if (mUnk_625 != 0) {
                    if (mUnk_4d4 != 0) {
                        if (GetAnimation() == 0) {
                            SetAnimation(6);
                            mStep = 1;
                        }
                    }
                    SetCollisionEnabled(0);
                    func_020421ec();
                    PlayWazaSound(gWazaSound, 0x205c);
                }
            } else if (mUnk_623 != 0) {
                if (mUnk_4f8 != 0 && GetAnimation() != 13) {
                    SetAnimation(15);
                    mStep = 1;
                } else {
                    SetAnimation(13);
                }
            } else {
                if (mUnk_4d4 != 0 && GetAnimation() != 1) {
                    SetAnimation(6);
                    mStep = 1;
                } else {
                    SetAnimation(1);
                }
            }
            ResetMoveState();
            break;
        case 1:
            if (mUnk_625 == 0) {
                TurnTowardTarget();
            }
            if (IsAnimEnding(mAnim, mUnk_38)) {
                if (GetAnimation() == 15) {
                    SetAnimation(13);
                } else if (GetAnimation() == 10) {
                    SetAnimation(5);
                } else if (GetAnimation() != 5) {
                    SetAnimation(1);
                }
                if (mUnk_625 != 0) {
                    mHidden = 1;
                    if (ShouldTurnFirst()) {
                        mHeading = GetTargetHeading();
                        FaceHeading();
                    }
                    mStep = 10;
                } else {
                    mStep = ShouldTurnFirst() ? 2 : 10;
                }
                if (mTurnOnly != 0) {
                    mStep = 20;
                }
            }
            break;
        case 2:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            d = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d < 0x648) {
                mStep = 10;
            }
            break;
        case 10:
            if (mKind == 0 && mUnk_623 == 0) {

                int heading;
                int angle;
                int k;
                s32 spread;
                heading = mHeading;
                position = *vfunc_76();
                spread = -6434;
                blocked = 0;
                k = 0;
                for (; k < 5; k++) {
                    angle = WrapRadians(heading + spread);
                    spread += 0xc91;
                    if (angle >= 0) {
                        sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    probeX = position.x + (-sine << 1);
                    if (angle < 0) {
                        angle = -angle;
                    }
                    cosine = gSinCosTable[((((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
                    SetVec(&probe, probeX, position.y, position.z + (-cosine << 1));
                    if (IsBlockedPosition(&probe)) {
                        blocked = 1;
                        break;
                    }
                }
                if (blocked != 0) {
                    mTurnHeading = GetTargetHeading();
                    d = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
                    if (d < 0) {
                        d = -d;
                    }
                    if (d > 0) {
                        TurnTowardHeading(mTurnHeading);
                        break;
                    }
                }
            }
            mStep = 11;
        case 11:
            if (mKind == 1) {
                s32 x = mFollowPoint.x;
                s32 y = mFollowPoint.y;
                s32 z = mFollowPoint.z;
                mTarget.x = x;
                mTarget.y = y;
                mTarget.z = z;
            }
            if (mState == 101) {
                speed = mMoveToSpeed;
            } else if (mRunning != 0) {
                speed = GetRunSpeed();
            } else {
                speed = GetWalkSpeed();
            }
            if (speed > 0) {
                nextState = AdvanceMove(move, speed);
                if (nextState == 0) {
                    break;
                }
                if (mKind == 0 || mKind == 2) {
                    StopActionEffect(this);
                }
                switch (mState) {
                    case 50:
                        switch (nextState) {
                            case 4:
                            case 5:
                                nextState = 2;
                                break;
                        }
                        break;
                    case 11:
                        d = GetNoActionTime();
                        if (mNoActionTimer < d) {
                            mNoActionTimer = d;
                        }
                        break;
                    case 101:
                        nextState = 2;
                        break;
                }
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                SetState(nextState);
            } else {
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                SetState(2);
            }
            break;
        case 20:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            d = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d == 0) {
                SetState((u16) GetRestState());
            }
            break;
    }
    if (mUnk_666 != 0) {
        if ((mUpdateFrames & 0x1f) == 0) {
            func_020425e0();
        }
    }
    if (mUnk_623 == 0) {
        if (mMoveKind != 6 && mMoveKind != 7 && mMoveKind != 8) {
            ApplyFall(move);
        }
    }
}
#pragma thumb off
