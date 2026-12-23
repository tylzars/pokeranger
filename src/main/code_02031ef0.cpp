#include "main/code_02031ef0.h"
#include "main/code_020346f0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041210.h"
#include "main/code_0204204c.h"
#include "main/code_02042e7c.h"
#include "main/code_020319dc.h"
#include "main/code_0203fe78.h"
#include "main/code_0206eb08.h"
#include "main/code_0206efd8.h"
#include "main/code_020378d0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020413cc.h"
#include "main/code_02044aa0.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_02027124.h"
#include "main/code_02041bf4.h"
#include "main/code_02003260.h"
#include "main/code_02041ce8.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_0204307c.h"
#include "main/code_0204198c.h"
#include "main/code_0203a91c.h"
#include "main/code_02040d7c.h"
#include "main/code_020567c4.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_02044934.h"
#include "main/code_020b132c.h"
#include "code_020c1b28.h"
#include "main/code_02022808.h"
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::func_02033290(Vec3 *b) {
    s32 c;
    ApplyFall(b);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mUnk_2b6 = 2;
            mUnk_61e = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 d = GetFacing();
                mStateTimer = 30;
                if (d == 0) {
                    c = 3;
                } else {
                    c = 0;
                }
                SetFacing(c);
                mHeading = GetFacingHeading(c);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    SetEffect152(0);
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_02033288(Vec3 *b) {
    ClearCaptureBlockedFlag();
}

void UnkStruct_020346f0::func_02033244(Vec3 *b) {
    if (mStep == 0) {
        ClearCaptureBlockedFlag();
        SetAnimation(0);
        ApplyFall(b);
        if ((mPokemonFlags & 2) == 0) {
            SetState(2);
        }
    }
}

void UnkStruct_020346f0::func_0203306c(Vec3 *b) {
    Vec3 f;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 20;
            mUnk_718 = 0;
            EffectHandleResult t = SpawnSizedEffectPart(0);
            mStateEffect = t;
            SetEffectUniformScale(&mStateEffect, mUnk_714);
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                EffectHandleResult t = SpawnSizedEffectPart(1);
                mStateEffect = t;
                SetEffectUniformScale(&mStateEffect, mUnk_714);
                mStateTimer = mStateValue;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer != 0) {
                if (ShouldSkipHop() == 0) {
                    b->y += gSinCosTable[((mUnk_718 & 0xffff) >> 4) * 2] / 32;
                    mUnk_718 += 0x222;
                    if (b->y < 0) {
                        if (b->y + vfunc_76()->y < 0) {
                            b->y = 0;
                        }
                    }
                    if (b->y > 0) {
                        if (b->y + vfunc_76()->y > 0x1000) {
                            b->y = 0;
                        }
                    }
                }
                SetVec(&f, 0, mUnk_3ac, 1);
                if (IsEffectAlive(&mStateEffect) != 0) {
                    PlaceFollowEffect(&mStateEffect, &f);
                }
            } else {
                StopEffects();
                EffectHandleResult t = SpawnSizedEffectPart(2);
                mStateEffect = t;
                SetEffectUniformScale(&mStateEffect, mUnk_714);
                mStateTimer = 20;
                mStep = 3;
            }
            break;
        case 3:
            if (mStateTimer == 0) {
                ResetActionFields();
                mStep = 4;
            }
            break;
        case 4:
            ApplyFall(b);
            if (vfunc_76()->y <= 0) {
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032e50(Vec3 *b) {
    u32 c = mFacing;
    Vec3 d;
    Vec3 e;
    Vec3 g;
    d.x = mHitVelocity.x;
    d.y = mHitVelocity.y;
    d.z = mHitVelocity.z;
    g = d;
    e = *ScaleVec(&g, 0xf31);
    CopyVec(&d, &e);
    CopyVec(&mHitVelocity, &d);
    AddToVec(b, &d);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = mStateValue / 2;
            if (ShouldSkipHop() != 0) {
                mStep = 10;
                break;
            }
            mVelocityY = 0x200;
            mFallAccel = ComputeFallAccel(this, 0x800);
            PlayWazaSound(gWazaSound, 0x204f);
            mStep = 1;
            break;
        case 1:
            b->y = b->y + mVelocityY;
            if (mStateTimer == 0) {
                mFallAccel = ComputeFallAccel(this, 0x800);
                mStep = 2;
            }
            if ((mUpdateFrames & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 2:
            if (mVelocityY < 0) {
                mFallAccel = ComputeFallAccel(this, 75);
                mStep = 3;
            }
        case 3:
            if (vfunc_76()->y > 0) {
                ApplyFall(b);
            } else {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 0xf) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 100:
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
    SetFacing(c);
    mHeading = GetFacingHeading(c);
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_02032d78(Vec3 *b) {
    Vec3 *c;
    UnkStruct_020f44bc_2 *d;
    ApplyFall(b);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetSizedEffect14e(1);
            mUnk_2b7 |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                if (HasFreeWazaPlayer(gWazaSound) != 0) {
                    PlayWazaSound(gWazaSound, 0x2049);
                }
                c = vfunc_80();
                d = data_020f44bc->mUnk_6f2c;
                if (d != 0 && d->mUnk_19e8 != 0) {
                    func_02027124(d->mUnk_19e8, c);
                }
                mUnk_2b7 &= ~ANIM_FLAG_PAUSED;
                SetSizedEffect14e(0);
                mUnk_676 = 60;
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032c20(Vec3 *b) {
    u32 c;
    s32 d;
    ApplyFall(b);
    c = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 3;
            mStep = 1;
        case 1:
            AddToVec(b, &mHitVelocity);
            if (mStateTimer == 0) {
                mTurnHeading = MapRandomSigned(0x3244);
                mStateTimer = 120;
                mStep = 2;
            }
            if ((mStateTimer & 1) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            SetFacing(c);
            return;
        case 2:
            if ((mStateTimer & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            SetFacing(c);
            if (mStateTimer == 0) {
                SetState(2);
                return;
            }
            mTurnHeading += 0x1ac;
            mTurnHeading = WrapRadians(mTurnHeading);
            if (mTurnHeading >= 0) {
                d = gSinCosTable[(((mTurnHeading << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                d = -gSinCosTable[(((-mTurnHeading << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            b->x += d >> 5;
            d = mTurnHeading;
            if (d < 0) {
                d = -d;
            }
            b->z += gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] >> 5;
            return;
    }
}

void UnkStruct_020346f0::func_02032b6c(Vec3 *b) {
    ApplyFall(b);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = mStateValue;
            mStep = 1;
            mVelocityY = 0;
            mFallAccel = mBaseFallAccel;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
    if (vfunc_7() != 82 && (s32) mStateTimer >= 8 && (mUpdateFrames & 7) == 0) {
        b->y += 0x800;
    }
    if ((mUpdateFrames & 0x1f) == 0) {
        SpawnCondition2Effect();
    }
}

void UnkStruct_020346f0::func_02032ac4(Vec3 *b) {
    u32 c;
    ApplyFall(b);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 15;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mStateTimer = 60;
                mStep = 2;
            } else {
                b->x = mHitVelocity.x;
                b->z = mHitVelocity.z;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
    c = mFacing;
    if ((mUpdateFrames & 1) == 0) {
        c++;
        if (c >= 4) {
            c = 0;
        }
    }
    SetFacing(c);
}

void UnkStruct_020346f0::func_02032a30(Vec3 *b) {
    s32 c;
    ApplyFall(b);
    c = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SpawnEffect79();
            if (c == 1) {
                c = 0;
            }
            if (c == 2) {
                c = 3;
            }
            SetFacing(c);
            SetAnimation(0);
            mStateTimer = 60;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
    if ((mUpdateFrames & 0xf) == 0) {
        SetFacing(c == 0 ? 3 : 0);
    }
}

void UnkStruct_020346f0::func_02032854(Vec3 *b) {
    Vec3 f;
    Vec3 e;
    s32 g;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mUnk_2b6 = 2;
            mUnk_61e = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
        case 10:
            if (mStateTimer == 0) {
                s32 h = GetFacing();
                mStateTimer = 30;
                if (h == 0) {
                    g = 3;
                } else {
                    g = 0;
                }
                SetFacing(g);
                mHeading = GetFacingHeading(g);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                func_020425e0();
            }
            if ((s32) mStep >= 10) {
                if (mUnk_61e != 0) {
                    mUnk_61e--;
                    if (mUnk_61e == 0) {
                        mVelocityY = 0;
                        SetEffect152(0);
                        if (vfunc_76()->y > 0) {
                            mStep = 20;
                        } else {
                            SetState(2);
                        }
                    }
                }
            }
            g = vfunc_7();
            if (g != 28 && g != 29) {
                if (vfunc_76()->y < 0x2800) {
                    b->y = b->y + 0x800;
                }
            }
            Unk02040018F c = GetMapScreenPosition(&mUnk_2f8, vfunc_76());
            if (c.mUnk_00 < 32 || c.mUnk_00 > 224 || c.mUnk_04 < 52 || c.mUnk_04 > 160) {
                e = GetFocusPosition(this);
                f = e;
                AddHeadingStep(b, 1000, GetPointHeading(&f));
            }
            break;
        case 20:
            mVelocityY += mBaseFallAccel;
            b->y = mVelocityY;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032480(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    Vec3 g;
    Vec3 i;
    s32 f = 0;
    Vec3 *h;
    Vec3 *q;
    s32 j;
    s32 k;
    if ((s32) mStep > 0 && (s32) mStep < 10) {
        if (mKind == 0) {
            TurnTowardPlayer();
        } else {
            if (mUnk_669 == 0 && func_02040868(this, &e, &c, &d) != 0) {
                mTarget.x = e.x;
                mTarget.y = e.y;
                mTarget.z = e.z;
            }
            TurnTowardTarget();
        }
    }
    switch (mStep) {
        case 0:
            mUnk_61e = 0;
            func_020426a4();
            PlaySpeciesStreamSound();
            ResetMoveState();
            switch (mMoveKind) {
                case 15:
                    if (mUnk_669 != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else {
                        SetAnimation(5);
                        mStateTimer = 60;
                        mStep = 1;
                    }
                    break;
                case 3:
                case 5:
                case 38:
                    if (mUnk_669 != 0) {
                        SetAnimation(5);
                        mStep = 10;
                    } else if (mAnimData10 != 0) {
                        SetAnimation(10);
                        mStep = 2;
                    } else {
                        SetAnimation(5);
                        mStep = 10;
                    }
                    break;
                default:
                    if (mUnk_669 != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else if (mUnk_4d0 != 0) {
                        SetAnimation(5);
                        mStep = 3;
                    } else {
                        SetMoveAnimation();
                        mStep = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 2:
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                SetAnimation(5);
                mStep = 10;
            }
            break;
        case 3:
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 10:
            j = mStateValue;
            if (j != 0) {
                mStateTimer = j;
            } else {
                mStateTimer = 180;
            }
            mStep = 11;
        case 11:
            if (mKind == 0) {
                h = GetPlayerPosition();
                mTarget.x = h->x;
                mTarget.y = h->y;
                mTarget.z = h->z;
                d = GetPlayerDistance();
                if (mIgnoresHomeArea == 0) {
                    g = *vfunc_76();
                    if (IsInHomeArea(&g) == 0) {
                        f = 1;
                    }
                    q = &mTarget;
                    i = *q;
                    if (IsInHomeArea(&i) == 0) {
                        f = 1;
                    }
                }
            } else if (mUnk_669 == 0 && func_02040868(this, &e, &c, &d) != 0) {
                mTarget.x = e.x;
                mTarget.y = e.y;
                mTarget.z = e.z;
            } else {
                d = GetTargetDistance();
            }
            k = AdvanceMove(b, GetRunSpeed());
            mUnk_61e++;
            if (mUnk_669 != 0) {
                j = (mUnk_61e >> 5) << 9;
                j = j + (vfunc_79() + 0x2000);
                if (d < j) {
                    SetState(8);
                    break;
                }
            }
            if (mStateTimer == 0 || k != 0 || f != 0) {
                if (k != 0) {
                    if ((s32) mNoActionTimer < 120) {
                        mNoActionTimer = 120;
                    }
                }
                if (mUnk_669 != 0) {
                    SetState(8);
                } else if (mAnimData11 != 0) {
                    SetAnimation(11);
                    mStep = 100;
                } else {
                    SetState((u16) GetUnreactingRestState());
                }
            }
            break;
        case 100:
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                SetState((u16) GetUnreactingRestState());
            }
            break;
    }
    if ((s32) mStep < 100) {
        if (mMoveKind == 3 || mMoveKind == 38) {
            if ((mUpdateFrames & 0x1f) == 0) {
                func_02042654();
            }
        }
    }
}

void UnkStruct_020346f0::func_02032380(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    s32 g;
    s32 f = 0;
    Vec3 *h;
    s32 i;
    switch (mStep) {
        case 0:
            ResetMoveState();
            SetMoveAnimation();
            mStateTimer = 180;
            mStep = 10;
            break;
        case 10:
            g = (mRecord->mBodyRadius << 10) + 0x2000;
            if (mKind == 0) {
                h = GetPlayerPosition();
                mTarget.x = h->x;
                mTarget.y = h->y;
                mTarget.z = h->z;
                d = GetPlayerDistance();
                if (d < g) {
                    f = 1;
                }
            } else if (func_02040868(this, &e, &c, &d) != 0) {
                mTarget.x = e.x;
                mTarget.y = e.y;
                mTarget.z = e.z;
                if (d < g) {
                    f = 1;
                }
            } else {
                SetState(2);
            }
            i = AdvanceMove(b, GetRunSpeed());
            if (mStateTimer == 0 || i != 0 || f != 0) {
                if ((s32) mNoActionTimer < 600) {
                    mNoActionTimer = 600;
                }
                SetState(6);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02031ef0(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    Vec3 f;
    Vec3 g;
    Vec3 h;
    Vec3 i;
    s32 j;
    s32 k;
    s32 m;
    Vec3 *q;
    e.z = 0;
    e.y = 0;
    e.x = 0;
    f.z = 0;
    f.y = 0;
    f.x = 0;
    switch (mStep) {
        case 0:
            func_020426a4();
            if (mKind == 0) {
                j = vfunc_76()->x - GetPlayerPosition()->x;
                k = vfunc_76()->z - GetPlayerPosition()->z;
                c = WrapRadians(FX_Atan2(j, k));
                h = *GetPlayerPosition();
                CopyVec(&f, &h);
                if (c >= 0) {
                    m = gSinCosTable[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    m = -gSinCosTable[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                f.x = f.x - m * 4;
                m = c;
                if (m < 0) {
                    m = -m;
                }
                f.z = f.z - gSinCosTable[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 4;
                mTarget.x = f.x;
                mTarget.y = f.y;
                mTarget.z = f.z;
                SetVec(&g, -j, 0, -k);
                NormalizeVec(&g);
                j = (u32) GetIdleActionValue() / 10 << 12;
                if (j < 0x1000) {
                    j = 0x1000;
                }
                mUnk_6a4.x = g.x;
                mUnk_6a4.y = g.y;
                mUnk_6a4.z = g.z;
                mUnk_6a0 = j;
                mHeading = GetTargetHeading();
                FaceHeading();
            }
            mFootstepsEnabled = 1;
            if (mWalkStandDesc != 0 && GetAnimation() == 1) {
                SetAnimation(7);
                mStep = 1;
                break;
            }
            if (mAnimData10 != 0) {
                SetAnimation(10);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                SetAnimation(5);
                PlaySpeciesStreamSound();
                mStep = 10;
            }
            break;
        case 1:
            if (mKind != 0) {
                if (func_02040868(this, &e, &c, &d) != 0) {
                    TurnTowardHeading(c);
                } else {
                    TurnTowardTarget();
                }
            }
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                switch (GetAnimation()) {
                    case 7:
                        if (mAnimData10 != 0) {
                            SetAnimation(10);
                            PlaySpeciesStreamSound();
                        } else {
                            SetAnimation(5);
                        }
                        break;
                    case 10:
                        SetAnimation(5);
                        break;
                }
                if (GetAnimation() == 5) {
                    mStep = 10;
                }
            }
            break;
        case 10:
            PlayWazaSound(gWazaSound, 0x205a);
            if (mKind != 0) {
                if (func_02040868(this, &e, &c, &d) == 0) {
                    q = &mTarget;
                    i = *q;
                    CopyVec(&e, &i);
                    j = vfunc_76()->x - e.x;
                    k = vfunc_76()->z - e.z;
                    c = WrapRadians(FX_Atan2(j, k));
                }
                CopyVec(&f, &e);
                if (c >= 0) {
                    m = gSinCosTable[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    m = -gSinCosTable[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                f.x = f.x - m * 4;
                m = c;
                if (m < 0) {
                    m = -m;
                }
                f.z = f.z - gSinCosTable[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 4;
                mTarget.x = f.x;
                mTarget.y = f.y;
                mTarget.z = f.z;
            }
            ResetMoveState();
            mUnk_2be = 2;
            mStep = 11;
            break;
        case 11:
            j = GetRunSpeed();
            d = GetTargetDistance();
            if (d < 0x4000) {
                j = GetRunSpeed();
                j -= GetWalkSpeed();
                j *= d;
                j = j / 0x4000;
                j += GetWalkSpeed();
                if (GetAnimation() == 5 && mAnimData11 != 0) {
                    if (mKind == 0) {
                        mUnk_2be = 1;
                    } else {
                        mUnk_2be = 0;
                    }
                    SetAnimation(11);
                }
            }
            if (AdvanceMove(b, j) != 0) {
                if (mMoveKind == 3) {
                    mStep = 12;
                } else {
                    mStep = 20;
                }
            }
            break;
        case 12:
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                mStep = 20;
            }
            break;
        case 20:
            if ((s32) mNoActionTimer < 0x78) {
                mNoActionTimer = 0x78;
            }
            SetState(2);
            break;
    }
}
