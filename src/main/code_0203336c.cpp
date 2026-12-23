#include "main/code_0203336c.h"
#include "main/code_020621d8.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02041584.h"
#include "main/code_0204186c.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_0206ec18.h"
#include "main/code_02042e7c.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020413cc.h"
#include "main/code_020414fc.h"
#include "main/code_02041324.h"
#include "main/code_02042474.h"
#include "main/code_0203a618.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_02040d7c.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_0203ea1c.h"
#include "main/code_02027080.h"
#include "main/code_02027124.h"
#include "main/code_020a5c54.h"
#include "main/code_0206be10.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "main/code_0205f778.h"
#include "main/code_0206fd84.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"

#pragma thumb on
void UnkStruct_020346f0::func_0203431c(Vec3 *b) {
    s32 c = GetRunSpeed() * 2;
    Unk0206a318C t;
    Vec3 u;
    switch (mStep) {
        case 0:
            if (mKind == 1) {
                mStep = 10;
            } else {
                mUnk_2b6 = 2;
                const Vec3 &v = GetFocusPosition(this);
                mTargetX = v.x;
                mTargetY = v.y;
                mTargetZ = v.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 1;
            }
            break;
        case 1:
            AdvanceMove(b, c);
            if (vfunc_76()->y > 0) {
                ApplyFall(b);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, c) != 0) {
                mStep = 10;
            }
            break;
        case 10: {
            s32 r;
            mUnk_2b6 = 1;
            r = GetFacing();
            if (r == 1) {
                r = 0;
            }
            if (r == 2) {
                r = 3;
            }
            mHeading = GetFacingHeading(r);
            FaceHeading();
            if (mUnk_4e4 != 0) {
                SetAnimation(10);
                mStep = 11;
            } else {
                SetAnimation(5);
                mStep = 12;
            }
            break;
        }
        case 11:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                mStep = 12;
            }
            break;
        case 12: {
            Vec3 *w = vfunc_76();
            u.x = w->x;
            u.y = w->y;
            u.z = w->z;
            SpawnPlainEffect(&t, this, 0x1a2, &u, NULL, NULL, 0xffff);
            mUnk_56c.mUnk_00 = t.mUnk_00;
            mUnk_56c.mUnk_04 = t.mUnk_04;
            mUnk_61e = vfunc_34();
            mStateValue = 0;
            mStateTimer = 10;
            mStep = 13;
            break;
        }
        case 13:
            if (mStateTimer == 0) {
                if (mUnk_61e > 0 && data_020f4724->mUnk_204 < data_020f4724->mUnk_0b4.mUnk_104) {
                    func_02070838(data_020f4724);
                    mUnk_4fc[0].func_v2(0x3a);
                    mUnk_61e--;
                } else {
                    mUnk_61e = 0;
                }
                if (mUnk_61e <= 0) {
                    func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                    mStep = 14;
                } else {
                    if (mStateValue == 0) {
                        mStateValue = 1;
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                    }
                    mStateTimer = 10;
                }
            }
            break;
        case 14:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                StopEffects();
                StopAllEffectsByOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), (s32) this);
                if (mUnk_4e8 != 0) {
                    SetAnimation(11);
                    mStep = 15;
                } else {
                    SetAnimation(0);
                    mStep = 16;
                }
            }
            break;
        case 15:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mStep = 16;
            }
            break;
        case 16:
            if (mKind == 1) {
                SetState(2);
            } else {
                mStep = 20;
            }
            break;
        case 20: {
            mUnk_2b6 = 2;
            const Vec3 &x = func_02040480(this, 1);
            mTargetX = x.x;
            mTargetY = x.y;
            mTargetZ = x.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(b, c);
            if (func_02040444(this) != 0) {
                mStep = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            AddHeadingStep(b, c, mHeading);
            if (func_020403d0(this) != 0) {
                data_020f18c8->vfunc_79(0);
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
                }
                SetState(2);
            }
            break;
    }
}

s32 UnkStruct_020346f0::func_020342c8() {
    s16 t = vfunc_34();
    s32 n = data_020f4724->mUnk_204;
    if (n <= 1) {
        return 0;
    }
    switch (t) {
        case 1:
            n = n / 3;
            break;
        case 2:
            n = n / 4;
            break;
        default:
            n = n / 2;
            break;
    }
    if (n <= 0) {
        n = 1;
    }
    return n;
}

void Map::vfunc_62(UnkStruct_020346f0 *a) {}

void UnkStruct_020346f0::func_02033ff8(Vec3 *b) {
    s32 c = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mUnk_2b6 = 2;
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_62(this);
            }
            const Vec3 &v = GetFocusPosition(this);
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 1;
            break;
        }
        case 1:
            AdvanceMove(b, c);
            if (vfunc_76()->y > 0) {
                ApplyFall(b);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, c) != 0) {
                mStep = 10;
            }
            break;
        case 10:
            mUnk_2b6 = 1;
            SetAnimation(3);
            mStateValue = func_020342c8();
            mUnk_714 = 0;
            mStateTimer = 0;
            mStep = 11;
            break;
        case 11:
            if (mStateTimer == 0) {
                mStateTimer = 10;
                func_0207085c(data_020f4724);
                PlayWazaSound(gWazaSound, 0x2051);
                mUnk_714 = mUnk_714 + 0x168;
                mStateValue = mStateValue - 1;
                if (mStateValue <= 0) {
                    s32 x = vfunc_35();
                    s32 y = mUnk_714;
                    s32 z = vfunc_33();
                    if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                        func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, z, y, x);
                    }
                    mStep = 12;
                }
            }
            break;
        case 12:
            if (mStateTimer == 0) {
                PlayWazaSound(gWazaSound, 0x204c);
                mStep = 13;
            }
            break;
        case 13:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mStep = 20;
            }
            break;
        case 20: {
            mUnk_2b6 = 2;
            const Vec3 &v = func_02040480(this, 1);
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(b, c);
            if (func_02040444(this) != 0) {
                mStep = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            AddHeadingStep(b, c, mHeading);
            if (func_020403d0(this) != 0) {
                if (data_020f44bc->mUnk_6f2c != 0) {
                    data_020f44bc->mUnk_6f2c->vfunc_63();
                }
                SetState(2);
            }
            break;
    }
}

void Map::vfunc_64() {}

void Map::vfunc_63() {}

void UnkStruct_020346f0::func_02033c78(Vec3 *b) {
    s32 c = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mUnk_2b6 = 2;
            const Vec3 &v = GetFocusPosition(this);
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            if (mMoveKind == 10) {
                vfunc_74(*(Vec3 *) &mTargetX);
                SetAnimation(11);
                mStep = 3;
            } else {
                mTargetSet = 1;
                ResetMoveState();
                mStep = 1;
            }
            break;
        }
        case 1:
            AdvanceMove(b, c);
            if (vfunc_76()->y > 0) {
                ApplyFall(b);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, c) != 0) {
                mStep = 10;
            }
            break;
        case 3:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mStep = 10;
            }
            break;
        case 10:
            mUnk_2b6 = 1;
            SetAnimation(3);
            func_02042e7c();
            mStep = 11;
            break;
        case 11:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mUnk_2f8->vfunc_64();
                mStep = 20;
            }
            break;
        case 20: {
            UnkStruct_020346f0 *p;
            for (p = mUnk_48c->mFirst; p != 0; p = p->mUnk_490) {
                if (p != this && (p->mUnk_418 & 0x10) && p->mKind == 2 && (p->mUnk_2bf & 1) && p->mUnk_639 == 0) {
                    p->ApplyHit(0x400, 0);
                }
            }
            if (mMoveKind == 10) {
                SetAnimation(5);
                mStep = 23;
            } else {
                mUnk_2b6 = 2;
                const Vec3 &v = func_02040480(this, 1);
                mTargetX = v.x;
                mTargetY = v.y;
                mTargetZ = v.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 21;
            }
            break;
        }
        case 21:
            AdvanceMove(b, c);
            if (func_02040444(this) != 0) {
                mStep = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            AddHeadingStep(b, c, mHeading);
            if (func_020403d0(this) != 0) {
                mStep = 30;
            }
            break;
        case 23:
            if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                mStep = 30;
            }
            break;
        case 30: {
            UnkStruct_020346f0 *p;
            for (p = mUnk_48c->mFirst; p != 0; p = p->mUnk_490) {
                if (p != this && (p->mUnk_418 & 0x10) && (p->mUnk_418 & 0x10) && p->mKind == 2) {
                    p->SetState74Step10();
                }
            }
            PlayWazaSound(gWazaSound, 0x2018);
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_63();
            }
            data_020f18c8->vfunc_79(0);
            if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
            }
            SetState(2);
            break;
        }
    }
}

void UnkStruct_020346f0::func_02033c50(Vec3 *b) {
    if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
        SetAnimation(0);
        SetState(2);
    }
}

void UnkStruct_020346f0::func_02033ae8(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetMoveAnimation();
            mUnk_61e = mStateValue;
            if (ShouldSkipHop() != 0) {
                mStep = 2;
            } else {
                mVelocityY = 0x1000;
                b->y = b->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            b->y = mVelocityY;
            if (b->y + vfunc_76()->y <= 0) {
                b->y = -vfunc_76()->y;
                if (mUnk_61e == 0) {
                    mUnk_677 = 60;
                    SetAnimation(0);
                    SetState(2);
                } else {
                    mStateTimer = 30;
                    ResetMoveState();
                    func_02040518(this);
                    mStep = 2;
                }
            } else if ((mUpdateFrames & 7) == 0) {
                func_02042474();
            }
            break;
        case 2:
            if (AdvanceMove(b, ScaleBySpeedRate(this, 0x300)) != 0) {
                mStateTimer = 0;
            }
            if (mStateTimer == 0) {
                mStep = 1;
            }
            mHeading = GetTargetHeading();
            FaceHeading();
            break;
    }
    mUnk_62b = (mUpdateFrames & 3) == 0 ? 1 : 0;
    if (mUnk_61e != 0) {
        mUnk_61e--;
    }
}

void UnkStruct_020346f0::func_02033938(Vec3 *b) {
    s32 c = ScaleBySpeedRate(this, 0x100);
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetMoveAnimation();
            mHeading = WrapRadians(mHeading + 0x3244);
            FaceHeading();
            if (ShouldSkipHop() != 0) {
                mStep = 10;
            } else {
                mVelocityY = 0xbb8;
                b->y = b->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x190;
            AddHeadingStep(b, c, mHeading);
            b->y = mVelocityY;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                func_02042474();
            }
            break;
        case 10:
            AddHeadingStep(b, c, mHeading);
            if (mStateTimer == 0) {
                b->y = -vfunc_76()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                func_02042474();
            }
            break;
        case 100:
            if (*(const u32 *) &mUnk_4a8 & 0x800) {
                mUnk_4a8 &= ~0x800;
                mUnk_67e = 0;
            }
            mUnk_677 = 40;
            SetAnimation(0);
            SetState(2);
            break;
    }
    mUnk_62b = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_020337d0(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetAnimation(0);
            SetMoveAnimation();
            mVelocityY = 0x555;
            b->y = b->y + mVelocityY;
            mStep = 1;
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            b->y = mVelocityY;
            b->x = mUnk_6b0.x;
            b->z = mUnk_6b0.z;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                SetMoveAnimation();
                mUnk_2b6 = 2;
                mUnk_61e = mStateValue;
                mStateTimer = 0;
                func_0204186c(1);
                mStep = 10;
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                s32 r = GetFacing();
                mStateTimer = 30;
                s32 c = r == 0 ? 3 : 0;
                SetFacing(c);
                mHeading = GetFacingHeading(c);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_0204186c(0);
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
    mUnk_62b = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_02033690(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetMoveAnimation();
            b->y = -vfunc_76()->y;
            mUnk_2b6 = 2;
            mUnk_61e = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 r = GetFacing();
                mStateTimer = 30;
                s32 c = r == 0 ? 3 : 0;
                SetFacing(c);
                mHeading = GetFacingHeading(c);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_02041ab0(0);
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
    if ((mUnk_61e & 0x3f) == 0) {
        Vec3 v;
        Vec3 *w = vfunc_80();
        v.x = w->x;
        v.y = w->y;
        v.z = w->z;
        Unk0206a318C t;
        SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xa5, 0, &v, 0, 0, 0xffff, 0, 0, 6));
    }
}

void UnkStruct_020346f0::func_020335b4(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetMoveAnimation();
            b->y = -vfunc_76()->y;
            mUnk_2b6 = 2;
            mUnk_61e = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 r = GetFacing();
                mStateTimer = 30;
                s32 c = r == 0 ? 3 : 0;
                SetFacing(c);
                mHeading = GetFacingHeading(c);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_02041a28(0);
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020334f8(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_0203fe78();
            SetMoveAnimation();
            mUnk_2b6 = 2;
            mUnk_61e = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 c;
                s32 r = GetFacing();
                mStateTimer = 30;
                c = r == 0 ? 3 : 0;
                SetFacing(c);
                mHeading = GetFacingHeading(c);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_020418e0(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0203336c(Vec3 *b) {
    Vec3 v;
    Vec3 *w = vfunc_80();
    v.x = w->x;
    v.y = w->y;
    v.z = w->z;
    switch (mStep) {
        case 0: {
            SetAnimation(0);
            func_0203fe78();
            mUnk_2b7 |= 1;
            mStateTimer = mStateValue;
            StopEffects();
            Unk0206a318C t;
            SpawnPlainEffect(&t, this, 0x172, &v, NULL, NULL, 0xffff);
            mUnk_56c.mUnk_00 = t.mUnk_00;
            mUnk_56c.mUnk_04 = t.mUnk_04;
            mUnk_714 = GetFacingHeading(mFacing);
            mStep = 1;
            break;
        }
        case 1: {
            if (mStateTimer == 0) {
                StopEffects();
                mUnk_2b7 &= ~1;
                SetState(2);
            } else {
                s32 o = mUnk_714;
                s32 p;
                if (o >= 0) {
                    p = gSinCosTable[(((o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    p = -gSinCosTable[(((-o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                v.x += -(p * 0x3000) >> 12;
                s32 q = o < 0 ? -o : o;
                v.z += -(gSinCosTable[(((q << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
                SetEffectPos(&mUnk_56c, &v);
                mUnk_714 = WrapRadians(o + 0x359);
                mHeading = mUnk_714;
                FaceHeading();
            }
            break;
        }
    }
}
#pragma thumb off
