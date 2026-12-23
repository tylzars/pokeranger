#include "main/code_020346f0.h"
#include "main/code_020a5c54.h"
#include "main/code_02041584.h"
#include "main/code_02040d7c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_02027124.h"
#include "main/code_020355a4.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_02022808.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"
#include "main/code_0204307c.h"

void UnkStruct_020346f0::func_0203526c(Vec3 *p) {
    switch (mStep) {
        case 0:
            func_02035630();
            PlayWazaSound(gWazaSound, 0x201a);
            switch (vfunc_7()) {
                case 28:
                case 29:
                    mStateTimer = 30;
                    mStep = 2;
                    break;
                default:
                    mUnk_62c = 4;
                    mStep = 1;
                    break;
            }
            break;
        case 1:
            p->y = p->y + 0x800;
            if (func_020403d0(this)) {
                mStep = 10;
            } else {
                mHidden = func_020043d8() == 0 ? 1 : 0;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetAnimation(6);
                mStep = 3;
            }
            break;
        case 3:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                mHidden = 1;
                mUnk_8c = mUnk_8c | 1;
                mUnk_520.mHidden = 1;
                mStep = 10;
            }
            break;
        case 10: {
            UnkStruct_020f18c8 *o = data_020f18c8;
            o->vfunc_78(vfunc_13(), this);
            mHidden = 1;
            mUnk_8c = mUnk_8c | 1;
            mUnk_520.mHidden = 1;
            SetCollisionEnabled(0);
            mUnk_418 &= ~0x10;
            SetState(115);
            break;
        }
    }
}

void UnkStruct_020346f0::func_02035230(Vec3 *p) {
    if ((mUpdateFrames & 3) == 0) {
        u8 c = mAlpha;
        u8 *q = &mAlpha;
        if (c > 1) {
            *q = c - 1;
            SetShadowAlphaRate(&mUnk_520, c - 1);
        } else {
            func_0203e924();
        }
    }
}

void UnkStruct_020346f0::func_0203515c(Vec3 *p) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02040518(this);
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                if (mKind == 0 || mKind == 2) {
                    PlayWazaSound(gWazaSound, 0x2053);
                }
                Vec3 v;
                Vec3 *r = vfunc_76();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = mTarget.x;
                v.z = mTarget.z;
                vfunc_74(v);
                SetAnimation(11);
                mStep = 2;
            }
            break;
        case 2:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                SetAnimation(0);
                SetState(4);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034f78(Vec3 *p) {
    Vec3 v;
    switch (mStep) {
        case 0:
            SetAnimation(13);
            if (func_020043d8()) {
                p->y = p->y + 0x600;
            } else {
                Vec3 *r = GetPlayerPosition();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.y = v.y + 0x4000;
                v.x = v.x - 0x20000;
                vfunc_74(v);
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
            if (AdvanceMove(p, 0x600)) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_88();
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
            if (AdvanceMove(p, 0x600) || !func_020043d8()) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_91(this);
                mUnk_418 &= ~0x10;
                SetState(115);
            } else {
                v.x = vfunc_76()->x;
                v.y = vfunc_76()->y - 0x2000;
                v.z = vfunc_76()->z + 1;
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_74(v);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034de8(Vec3 *p) {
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
            if (AdvanceMove(p, 0x600)) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_89();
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
                v.x = vfunc_76()->x;
                v.y = vfunc_76()->y - 0x2000;
                v.z = vfunc_76()->z + 1;
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_74(v);
            }
            break;
        case 2:
            if (AdvanceMove(p, 0x600) || !func_020043d8()) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : 0)->vfunc_90(this);
                mUnk_418 &= ~0x10;
                SetState(115);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034ca0(Vec3 *p) {
    switch (mStep) {
        case 0:
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mUnk_6d3 = 0;
            mStep = 1;
        case 1: {
            Vec3 v;
            if (GetLineTailMapPos(&v)) {
                mTarget.x = v.x;
                mTarget.y = v.y;
                mTarget.z = v.z;
                Vec3 *q = vfunc_76();
                Vec3 *r = vfunc_76();
                int t;
                if (ComputeLength2D(q->x - v.x, r->z - v.z) > 0) {
                    t = func_02034ac8();
                } else {
                    int a = vfunc_76()->z - v.z;
                    t = WrapRadians(FX_Atan2(vfunc_76()->x - v.x, a));
                }
                mHeading = t;
                mTargetHeading = mHeading;
                AdvanceMove(p, GetRunSpeed());
                FaceHeading();
            } else {
                mStateTimer = 0x1e0;
                mStep = 2;
            }
            break;
        }
        case 2:
            mHeading = func_02034ac8();
            mTargetHeading = mHeading;
            AdvanceMove(p, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034bcc(Vec3 *p) {
    switch (mStep) {
        case 0: {
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mUnk_6d3 = 0;
            const Vec3 &v = func_02040720(this);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            mStateTimer = 0x1e0;
            mStep = 1;
        }
        case 1:
            if (GetTargetDistance() > func_02034ab0() << 10) {
                mStateTimer = 0x1e0;
            }
            mHeading = func_02034ac8();
            mTargetHeading = mHeading;
            AdvanceMove(p, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
        case 2:
            break;
    }
}

int UnkStruct_020346f0::func_02034ac8() {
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
    ScaleVec(&v, func_02034ab0() << 9);
    Vec3 w;
    w.x = mTarget.x;
    w.y = mTarget.y;
    w.z = mTarget.z;
    Vec3 *r = AddToVec(&w, &v);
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
    r = SubtractFromVec(&u, &v);
    s32 x2 = r->x;
    s32 y2 = r->y;
    s32 z2 = r->z;
    mTarget.x = x2;
    mTarget.y = y2;
    mTarget.z = z2;
    return t;
}

int UnkStruct_020346f0::func_02034ab0() {
    return vfunc_7() == 0x70 ? 0x38 : 0;
}

void UnkStruct_020346f0::func_02034a44(Vec3 *p) {
    switch (mStep) {
        case 0:
            mUnk_2b6 = 1;
            SetAnimation(5);
            mUnk_61e = 3;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                mUnk_61e = mUnk_61e - 1;
                if (mUnk_61e <= 0) {
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020349d4(Vec3 *p) {
    switch (mStep) {
        case 0:
            PlaySpeciesStreamSound();
            mUnk_2b6 = 1;
            SetAnimation(12);
            mUnk_61e = 2;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                mUnk_61e = mUnk_61e - 1;
                if (mUnk_61e <= 0) {
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020349a8(Vec3 *p) {
    switch (mStep) {
        case 0:
            mUnk_2b6 = 1;
            SetAnimation(3);
            mStep = 1;
            break;
        case 1:
            break;
    }
}

void UnkStruct_020346f0::func_020346f0(Vec3 *p) {
    Unk0206a318C q;
    Vec3 m;
    Vec3 w;
    int a = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mUnk_2b6 = 2;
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
            AdvanceMove(p, a);
            if (vfunc_76()->y > 0) {
                ApplyFall(p);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(p, a)) {
                mHeading = -0x1922;
                FaceHeading();
                mStep = 10;
            }
            break;
        case 10: {
            int k;
            mUnk_2b6 = 1;
            const Vec3 &o2 = GetFocusPosition(this);
            s32 x = o2.x;
            x = (s64) x;
            SetVec(&m, x, vfunc_76()->y, o2.z);
            vfunc_74(m);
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
            Vec3 *r = vfunc_76();
            w.x = r->x;
            w.y = r->y;
            w.z = r->z;
            SpawnKindFlagEffect(&q, this, k, &w, 0, 0xffff);
            SetAnimation(3);
            mStep = 11;
            break;
        }
        case 11:
            if (IsAnimEnding(&mAnim, mUnk_38)) {
                SetAnimation(0);
                mStep = 20;
            }
            break;
        case 20: {
            mUnk_2b6 = 2;
            const Vec3 &o3 = func_02040480(this, 1);
            mTarget.x = o3.x;
            mTarget.y = o3.y;
            mTarget.z = o3.z;
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(p, a);
            if (func_02040444(this)) {
                mStep = 22;
            }
            break;
        case 22:
            p->y = p->y + 0x800;
            AddHeadingStep(p, a, mHeading);
            if (func_020403d0(this)) {
                if (mState == 109) {
                    data_020f18c8->vfunc_79(0);
                    UnkStruct_020f44bc_2 *b = data_020f44bc->mUnk_6f2c;
                    if (b) {
                        if (b->mUnk_19e8) {
                            func_020273bc(b->mUnk_19e8, 0, 0, 0);
                        }
                    }
                }
                SetState(2);
            }
            break;
    }
}
