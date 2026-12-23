#include "main/code_020346f0.h"
#include "main/code_020a5c54.h"
#include "main/code_02041584.h"
#include "main/code_02040d7c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_02021cc0.h"
#include "main/code_020355a4.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"
#include "main/code_0204307c.h"
#include "main/code_0201dba4.h"

// Leave the map and report the character as gone
void Pokemon::UpdateFlyAwayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetRecordAnim();
            PlayWazaSound(gWazaSound, 0x201a);
            switch (GetNoInKind()) {
                case 28:
                case 29:
                    mStateTimer = 30;
                    mStep = 2;
                    break;
                default:
                    mAfterimageSpacing = 4;
                    mStep = 1;
                    break;
            }
            break;
        case 1:
            velocity->y = velocity->y + 0x800;
            if (HasRisenOutOfView(this)) {
                mStep = 10;
            } else {
                mHidden = IsInView() == 0 ? 1 : 0;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetAnimation(6);
                mStep = 3;
            }
            break;
        case 3:
            if (IsAnimEnding(&mAnim, mData)) {
                mHidden = 1;
                mDrawFlags = mDrawFlags | 1;
                mShadow.mHidden = 1;
                mStep = 10;
            }
            break;
        case 10: {
            ModeMgr *o = gModeMgr;
            o->func_v78(GetCharacterPartyIndex(), this);
            mHidden = 1;
            mDrawFlags = mDrawFlags | 1;
            mShadow.mHidden = 1;
            SetCollisionEnabled(0);
            mCharacterFlags &= ~0x10;
            SetState(115);
            break;
        }
    }
}

void Pokemon::UpdateFadeOutState(Vec3 *velocity) {
    if ((mUpdateFrames & 3) == 0) {
        u8 c = mAlpha;
        u8 *q = &mAlpha;
        if (c > 1) {
            *q = c - 1;
            SetShadowAlphaRate(&mShadow, c - 1);
        } else {
            RemoveFromPlay();
        }
    }
}

void Pokemon::UpdateWarpState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PickMoveTarget(this);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData)) {
                if (mKind == 0 || mKind == 2) {
                    PlayWazaSound(gWazaSound, 0x2053);
                }
                Vec3 v;
                Vec3 *r = GetPosition();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = mTarget.x;
                v.z = mTarget.z;
                SetPosition(&v);
                SetAnimation(11);
                mStep = 2;
            }
            break;
        case 2:
            if (IsAnimEnding(&mAnim, mData)) {
                SetAnimation(0);
                SetState(4);
            }
            break;
    }
}

// Fly in to the player, pick up the other object there and carry it off
void Pokemon::UpdateCarryAwayState(Vec3 *velocity) {
    Vec3 v;
    switch (mStep) {
        case 0:
            SetAnimation(13);
            if (IsInView()) {
                velocity->y = velocity->y + 0x600;
            } else {
                Vec3 *r = GetPlayerPosition();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.y = v.y + 0x4000;
                v.x = v.x - 0x20000;
                SetPosition(&v);
                r = GetPlayerPosition();
                mTarget.x = r->x;
                mTarget.y = r->y;
                mTarget.z = r->z;
                mTargetHeight = mTarget.y;
                ResetMoveState();
                mHeading = GetTargetHeading();
                SetFacing(GetPokemonHeadingQuadrant(mHeading));
                mStep = 1;
            }
            break;
        case 1:
            if (AdvanceMove(velocity, 0x600)) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->HoldInState13();
                Vec3 *r = GetPlayerPosition();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = v.x + 0x20000;
                mTarget.x = v.x;
                mTarget.y = v.y;
                mTarget.z = v.z;
                mTargetHeight = mTarget.y + 0x4000;
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, 0x600) || !IsInView()) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->EndStateHold(this);
                mCharacterFlags &= ~0x10;
                SetState(115);
            } else {
                v.x = GetPosition()->x;
                v.y = GetPosition()->y - 0x2000;
                v.z = GetPosition()->z + 1;
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->SetPosition(&v);
            }
            break;
    }
}

// Carry the other object to the target point, drop it and leave
void Pokemon::UpdateDeliverState(Vec3 *velocity) {
    Vec3 v;
    switch (mStep) {
        case 0:
            SetAnimation(13);
            mHeading = GetTargetHeading();
            SetFacing(GetPokemonHeadingQuadrant(mHeading));
            mTargetHeight = mTarget.y;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            if (AdvanceMove(velocity, 0x600)) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->StopAndEnterState14();
                Vec3 *r = GetPlayerPosition();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = v.x + 0x20000;
                mTarget.x = v.x;
                mTarget.y = v.y;
                mTarget.z = v.z;
                mTargetHeight = mTarget.y + 0x4000;
                ResetMoveState();
                mStep = 2;
            } else {
                v.x = GetPosition()->x;
                v.y = GetPosition()->y - 0x2000;
                v.z = GetPosition()->z + 1;
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->SetPosition(&v);
            }
            break;
        case 2:
            if (AdvanceMove(velocity, 0x600) || !IsInView()) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->EndStateHoldAndRemove(this);
                mCharacterFlags &= ~0x10;
                SetState(115);
            }
            break;
    }
}

void Pokemon::UpdateChaseLineTailState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mSteersToTarget = 0;
            mStep = 1;
        case 1: {
            Vec3 v;
            if (GetLineTailMapPos(&v)) {
                mTarget.x = v.x;
                mTarget.y = v.y;
                mTarget.z = v.z;
                Vec3 *q = GetPosition();
                Vec3 *r = GetPosition();
                int t;
                if (ComputeLength2D(q->x - v.x, r->z - v.z) > 0) {
                    t = GetCirclingHeading();
                } else {
                    int a = GetPosition()->z - v.z;
                    t = WrapRadians(FX_Atan2(GetPosition()->x - v.x, a));
                }
                mHeading = t;
                mTargetHeading = mHeading;
                AdvanceMove(velocity, GetRunSpeed());
                FaceHeading();
            } else {
                mStateTimer = 0x1e0;
                mStep = 2;
            }
            break;
        }
        case 2:
            mHeading = GetCirclingHeading();
            mTargetHeading = mHeading;
            AdvanceMove(velocity, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
}

void Pokemon::UpdateCirclePointState(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mSteersToTarget = 0;
            const Vec3 &v = PickWanderPoint(this);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            mStateTimer = 0x1e0;
            mStep = 1;
        }
        case 1:
            if (GetTargetDistance() > GetCircleRadius() << 10) {
                mStateTimer = 0x1e0;
            }
            mHeading = GetCirclingHeading();
            mTargetHeading = mHeading;
            AdvanceMove(velocity, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
        case 2:
            break;
    }
}

// Aim beside the target so that the character circles it
int Pokemon::GetCirclingHeading() {
    s32 a = WrapRadians(GetTargetHeading() + 0x3ebf);
    s32 b = a < 0 ? -a : a;
    s16 s = gSinCosTable[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    s32 c;
    if (a >= 0) {
        c = gSinCosTable[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        c = -gSinCosTable[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 v;
    SetVec(&v, -c, 0, -s);
    ScaleVec(&v, GetCircleRadius() << 9);
    Vec3 w;
    w.x = mTarget.x;
    w.y = mTarget.y;
    w.z = mTarget.z;
    Vec3 *r = AddToVec(&w, v);
    s32 x = r->x;
    s32 y = r->y;
    s32 z = r->z;
    mTarget.x = x;
    mTarget.y = y;
    mTarget.z = z;
    int t = GetTargetHeading();
    Vec3 u;
    u.x = mTarget.x;
    u.y = mTarget.y;
    u.z = mTarget.z;
    r = SubtractFromVec(&u, v);
    s32 x2 = r->x;
    s32 y2 = r->y;
    s32 z2 = r->z;
    mTarget.x = x2;
    mTarget.y = y2;
    mTarget.z = z2;
    return t;
}

int Pokemon::GetCircleRadius() {
    return GetNoInKind() == 0x70 ? 0x38 : 0;
}

void Pokemon::UpdateState106(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mAnim.mStepsPerCall = 1;
            SetAnimation(5);
            mStateCounter = 3;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData)) {
                mStateCounter = mStateCounter - 1;
                if (mStateCounter <= 0) {
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void Pokemon::UpdateState107(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            PlaySpeciesStreamSound();
            mAnim.mStepsPerCall = 1;
            SetAnimation(12);
            mStateCounter = 2;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData)) {
                mStateCounter = mStateCounter - 1;
                if (mStateCounter <= 0) {
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void Pokemon::UpdateState108(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mAnim.mStepsPerCall = 1;
            SetAnimation(3);
            mStep = 1;
            break;
        case 1:
            break;
    }
}

// Move to the middle of the view, set off the effect for mStateValue and leave
void Pokemon::UpdateCenterEffectState(Vec3 *velocity) {
    Unk0206a318C q;
    Vec3 m;
    Vec3 w;
    int a = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &o1 = GetFocusPosition(this);
            mTarget.x = o1.x;
            mTarget.y = o1.y;
            mTarget.z = o1.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 1;
            break;
        }
        case 1:
            AdvanceMove(velocity, a);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, a)) {
                mHeading = -0x1922;
                FaceHeading();
                mStep = 10;
            }
            break;
        case 10: {
            int k;
            mAnim.mStepsPerCall = 1;
            const Vec3 &o2 = GetFocusPosition(this);
            s32 x = o2.x;
            x = (s64) x;
            SetVec(&m, x, GetPosition()->y, o2.z);
            SetPosition(&m);
            switch (mStateValue) {
                case 0:
                case 1:
                    k = 0x19c;
                    break;
                case 2:
                    k = 0x19d;
                    break;
                case 3:
                    k = 0x19e;
                    break;
                case 4:
                    k = 0x19f;
                    break;
                case 5:
                    k = 0x1a0;
                    break;
                default:
                    k = 0x1a1;
                    break;
            }
            Vec3 *r = GetPosition();
            w.x = r->x;
            w.y = r->y;
            w.z = r->z;
            SpawnKindFlagEffect(&q, this, k, &w, 0, 0xffff);
            SetAnimation(3);
            mStep = 11;
            break;
        }
        case 11:
            if (IsAnimEnding(&mAnim, mData)) {
                SetAnimation(0);
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &o3 = GetViewSidePoint(this, 1);
            mTarget.x = o3.x;
            mTarget.y = o3.y;
            mTarget.z = o3.z;
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, a);
            if (IsNearViewSide(this)) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, a, mHeading);
            if (HasRisenOutOfView(this)) {
                if (mState == 109) {
                    gModeMgr->func_v79(0);
                    Map *b = gMapMgr->mCurrentMap;
                    if (b) {
                        if (b->mCaptureLine) {
                            SetLineType(b->mCaptureLine, 0, 0, 0);
                        }
                    }
                }
                SetState(2);
            }
            break;
    }
}
