#include "main/code_020310fc.h"
#include "main/code_0202cb30.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_020413cc.h"
#include "code_020c1b28.h"
#include "main/code_02042d84.h"
#include "main/code_02044aa0.h"
#include "main/code_0203ce74.h"
#include "main/code_02007818.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_02044bd4.h"
#include "main/code_02041f44.h"
#include "main/code_02041714.h"
#include "main/code_02041210.h"
#include "main/code_02003260.h"
#include "main/code_0204124c.h"
#include "main/code_02041624.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02098a3c.h"
#include "main/code_0203a91c.h"
#include "main/code_02007048.h"
#include "main/code_02041210.h"
#include "main/code_0203ffe0.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_0206a318.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_020319dc.h"
#include "main/code_02042e7c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203163c(Vec3 *b) {
    s32 c = GetRunSpeed();
    s32 k;
    s32 r;
    s32 e;
    s32 f;
    Vec3 *g;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            r = GetPlayerHeading();
            e = vfunc_76()->z - mHomePosition.z;
            f = vfunc_76()->x - mHomePosition.x;
            r = ComputeTurnStep(r, WrapRadians(FX_Atan2(f, e)), 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r > 0xc7b) {
                g = &mHomePosition;
                mTargetX = g->x;
                mTargetY = g->y;
                mTargetZ = g->z;
                mTurnHeading = GetTargetHeading();
                SetMoveAnimation();
                mUnk_2b6 = 2;
                ResetMoveState();
                mStep = 1;
            } else {
                SetState(25);
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            r = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r < 0x648) {
                mStep = 2;
            }
            break;
        case 2:
            r = AdvanceMove(b, c);
            if (GetHomeDistance() < 0x4000) {
                func_02042e3c(0);
                mVelocityY = 0x1000;
                mStep = 10;
            } else if (r != 0) {
                mTurnHeading = WrapRadians(mTurnHeading + 0x3244);
                mStep = 3;
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            r = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(2);
            }
            break;
        case 10:
            r = ScaleBySpeedRate(this, 0x400);
            if (GetHomeDistance() > r * 2) {
                AdvanceMove(b, r);
            }
            mVelocityY += ComputeFallAccel(this, 0x1000);
            b->y = mVelocityY;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                SpawnTerrainEffect();
                k = mNoActionTimer;
                if (k < 240) {
                    mNoActionTimer = 240;
                }
                func_020417f0();
                if (mUnk_6f4 != 0) {
                    SetState21WithAngle(mUnk_5f4);
                } else {
                    SetState21();
                }
            }
            break;
    }
    k = mStep;
    if (k < 10 && (mUpdateFrames & 31) == 0) {
        func_020425e0();
    }
}

void UnkStruct_020346f0::func_02031444(Vec3 *b) {
    s32 d = mRecord->mUnk_03 << 9;
    Vec3 *t;
    switch (mStep) {
        case 0:
            ResetMoveState();
            mStateTimer = 0;
            mStep = 1;
        case 1:
            SetMoveAnimation();
            if (IsCharacterHandleValid(&mOtherObject) != 0 &&
                (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : 0)->mUnk_65b != 0) {
                if (mStateTimer == 0) {
                    mStateTimer = 120;
                    Vec3 v = *GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
                    v.x += func_02044aa0(d);
                    v.z += func_02044aa0(d);
                    mTargetX = v.x;
                    mTargetY = v.y;
                    mTargetZ = v.z;
                }
                if (AdvanceMove(b, GetRunSpeed()) != 0) {
                    StopActionEffect(this);
                    mStep = 2;
                }
            } else {
                SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                SetState(3);
            }
            break;
        case 2:
            SetAnimation(0);
            if (IsCharacterHandleValid(&mOtherObject) != 0 &&
                (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : 0)->mUnk_65b != 0) {
                Vec3 w = *GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
                t = vfunc_76();
                if (ComputeLength2D(t->x - w.x, vfunc_76()->z - w.z) > d) {
                    w.x += func_02044aa0(d);
                    w.z += func_02044aa0(d);
                    mTargetX = w.x;
                    mTargetY = w.y;
                    mTargetZ = w.z;
                    mStep = 1;
                    if (GetIdleAction() == 9 && mUnk_680 == 0) {
                        if ((IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : 0)->mUnk_680 != 0) {
                            SetState(35);
                        }
                    }
                }
            } else {
                SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                SetState(4);
            }
            break;
    }
}

void UnkStruct_020346f0::func_020312d8() {
    UnkStruct_020346f0 *p;
    UnkStruct_020346f0 *q;
    Vec3 *t;
    s32 x;
    s32 z;
    if (mRecord->mUnk_03 == 0) {
        return;
    }
    if (mUnk_65b != 0) {
        if (func_02044ab4(100) < 1) {
            mUnk_65b = 0;
        }
        return;
    }
    p = 0;
    for (q = mUnk_48c->mFirst; q != 0; q = q->mUnk_490) {
        if (q != this && (q->mUnk_418 & 0x10) != 0 && q->mUnk_65b != 0 && vfunc_4() == q->vfunc_4()) {
            t = q->vfunc_76();
            x = t->x;
            z = t->z;
            if (ComputeLength2D(vfunc_76()->x - x, vfunc_76()->z - z) < 0xc000) {
                p = q;
                break;
            }
        }
    }
    if (p != 0) {
        func_02043b6c((Unk02003260A *) p);
        return;
    }
    mUnk_65b = 1;
    for (q = mUnk_48c->mFirst; q != 0; q = q->mUnk_490) {
        if (q != this && (q->mUnk_418 & 0x10) != 0 && (q->mKind == 0 || q->mKind == 2) && vfunc_4() == q->vfunc_4()) {
            t = q->vfunc_76();
            x = t->x;
            z = t->z;
            if (ComputeLength2D(vfunc_76()->x - x, vfunc_76()->z - z) < 0xc000) {
                q->func_02043b6c((Unk02003260A *) this);
            }
        }
    }
}

void UnkStruct_020346f0::func_020310fc(Vec3 *b) {
    UnkStruct_020346f0 *p;
    s32 s;
    s32 k;
    Vec3 v;
    Vec3 u;
    Unk0206a318C o;
    TurnTowardPlayer();
    k = mStep;
    if (k >= 10 && mUnk_61e > 0) {
        mUnk_61e = mUnk_61e - 1;
        if (mUnk_61e == 0) {
            p = StateFindNearestFollower();
            if (p != 0) {
                p->func_02042ef4();
                func_020448d8(p->vfunc_13(), p);
            }
        }
    }
    switch (mStep) {
        case 0:
            mStateTimer = 0;
            SetAnimation(0);
            func_020426a4();
            mStep = 1;
        case 1:
            s = GetPlayerDistance();
            if (s < GetFarDistance()) {
                if (s < GetNearDistance()) {
                    if (mStateTimer == 0) {
                        if (mStandAttack1Desc != 0) {
                            SetAnimation(8);
                            mStep = 2;
                        } else {
                            SetAnimation(3);
                            mStep = 3;
                        }
                    }
                }
            } else {
                SetState(2);
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(3);
                mStep = 3;
            }
            break;
        case 3:
            func_02042e7c();
            mStateTimer = 240;
            v = GetFacingPointPosition(GetFacing());
            u = GetAngleVector(mHeading);
            SpawnKindFlagEffect(&o, this, 0x140, &v, &u, 0xffff);
            mUnk_61e = 30;
            mStep = 10;
            break;
        case 10:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (mAttack1StandDesc != 0) {
                    SetAnimation(9);
                    mStep = 11;
                } else {
                    SetAnimation(0);
                    mStep = 1;
                }
            }
            break;
        case 11:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mStep = 1;
            }
            break;
    }
}
