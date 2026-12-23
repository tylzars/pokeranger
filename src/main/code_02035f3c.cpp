#include "main/code_02035f3c.h"
#include "main/code_0202cb30.h"
#include "main/code_0203a618.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02041584.h"
#include "main/code_02041724.h"
#include "main/code_02042e7c.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_020b132c.h"
#include "main/code_02041078.h"
#include "main/code_0204487c.h"
#include "main/code_020414fc.h"
#include "main/code_0203e81c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"

#pragma thumb on

enum Unk02036684A { Unk02036684A_0, Unk02036684A_1 };

// Stay hidden until the player comes near or a map flag calls the character out
void Pokemon::UpdateHiddenWaitState(Vec3 *velocity) {
    Vec3 v;
    s32 c = 0;
    if (mNoActionTimer == 0 && GetPlayerDistance() < GetNearDistance()) {
        c = 1;
    } else if (func_020043d8() != 0) {
        if (mUnk_00->mRevealsHiddenPokemon != 0) {
            c = 1;
        }
    }
    if (c != 0) {
        SetTouchable(1);
        if (IsBlockedPosition(vfunc_08()) == 0) {
            SetCollisionEnabled(1);
        }
        mHidden = 0;
        if (mUsesSpawnHeading == 0) {
            if ((mPokemonFlags & 0x40) != 0) {
                mVelocityY = 0;
                Vec3 *p = GetPlayerPosition();
                mTarget.x = p->x;
                mTarget.y = p->y;
                mTarget.z = p->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                mFgmHandle[0].Play(46);
                SetState(15);
            } else if ((mPokemonFlags & 0x80) != 0) {
                mVelocityY = 0;
                Vec3 *p = GetPlayerPosition();
                mTarget.x = p->x;
                mTarget.y = p->y;
                mTarget.z = p->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                SetVec(&v, 0, 0, 0);
                mAttackDirection.x = v.x;
                mAttackDirection.y = v.y;
                mAttackDirection.z = v.z;
                mAttackStrength = 0;
                mHitKind = 2;
                mFgmHandle[0].Play(46);
                SetState(15);
            } else {
                s32 d = WrapRadians(GetPlayerHeading() + 0x3244);
                Vec3 w = *vfunc_08();
                w.x = w.x - (d >= 0 ? gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                    : -gSinCosTable[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2]);
                if (d < 0) {
                    d = -d;
                }
                w.z = w.z - gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                mTarget.x = w.x;
                mTarget.y = w.y;
                mTarget.z = w.z;
                s32 e = mNoActionTimer;
                if (e < 240) {
                    mNoActionTimer = 240;
                }
                SetState(18);
            }
        } else {
            Vec3 x = *vfunc_08();
            mHeading = mSpawnHeading;
            s32 d = mHeading;
            x.x = x.x - (d >= 0 ? gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                : -gSinCosTable[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2]);
            if (d < 0) {
                d = -d;
            }
            x.z = x.z - gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
            mTarget.x = x.x;
            mTarget.y = x.y;
            mTarget.z = x.z;
            s32 e = mNoActionTimer;
            if (e < 240) {
                mNoActionTimer = 240;
            }
            SetState(18);
        }
        mPokemonFlags = mPokemonFlags & ~0x20;
        if (vfunc_08()->y == 0) {
            SpawnTerrainEffect();
            PlayLandingFgm();
        }
    }
}

void Pokemon::UpdateApproachState(Vec3 *velocity) {
    if (IsCharacterHandleValid(&mApproachTarget) == 0 || mApproachCancelled != 0) {
        SetState(2);
        return;
    }
    switch (mStep) {
        case 0:
            if (GetWazaKind() == 14) {
                mStep = 10;
            } else {
                PickApproachPoint();
                mStep = 1;
            }
            break;
        case 1:
            SetMoveAnimation();
            SetFacing(GetPokemonHeadingQuadrant(GetTargetHeading()));
            mAnim.mStepsPerCall = 2;
            mStep = 2;
            break;
        case 2: {
            s32 c = GetTargetHeading();
            s32 d = GetRunSpeed();
            if (GetTargetDistance() < d * 2) {
                mStep = 10;
            } else {
                AddHeadingStep(velocity, d, c);
            }
            break;
        }
        case 10: {
            mApproachFinished = 1;
            Vec3 *c = GetCharacterHandlePosition(&mApproachTarget);
            mTarget.x = c->x;
            mTarget.y = c->y;
            mTarget.z = c->z;
            mHeading = GetTargetHeading();
            FaceHeading();
            mAnim.mStepsPerCall = 1;
            mStep = 11;
            break;
        }
        case 11:
            if (mApproachActionRequested != 0) {
                SetTouchable(0);
                switch (GetWazaKind()) {
                    case 7:
                        SetState(111);
                        break;
                    case 14:
                        SetState(14);
                        break;
                    default:
                        SetState(8);
                        break;
                }
            }
            break;
    }
}

void Pokemon::PickApproachPoint() {
    Vec3 v;
    Vec3 w;
    Vec3 t2;
    Vec3 t3;
    Vec3 t4;
    Vec3 t5;
    Vec3 t6;
    Vec3 t7;
    Vec3 t8;
    Vec3 t9;
    Vec3 t10;
    Vec3 u;
    v = *GetCharacterHandlePosition(&mApproachTarget);
    Unk02003260H *p = IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0;
    switch (p->vfunc_32(GetWazaKind())) {
        case 1:
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        case 2: {
            t2 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(1);
            v.x = v.x + (t2.x - 0x3000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 3: {
            t3 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(2);
            v.x = v.x + (t3.x + 0x4000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 4: {
            t4 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(1);
            v.z = v.z + (t4.z - 0x3000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 5: {
            t5 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(0);
            v.z = v.z + (t5.z + 0x4000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 6: {
            t6 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(1);
            v.x = v.x + (t6.x - 0x3000);
            v.z = v.z + (t6.z - 0x3000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 7: {
            t7 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(2);
            v.x = v.x + (t7.x + 0x4000);
            v.z = v.z + (t7.z - 0x3000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 8: {
            t8 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(0);
            v.x = v.x + (t8.x - 0x3000);
            v.z = v.z + (t8.z + 0x4000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 9: {
            t9 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                     ->vfunc_101(3);
            v.x = v.x + (t9.x + 0x4000);
            v.z = v.z + (t9.z + 0x4000);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
        }
        case 10: {
            w = v;
            t10 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                      ->vfunc_101(1);
            v.x = v.x + (t10.x - 0x3000);
            s32 c = GetPointDistance(&v);
            u = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : 0)
                    ->vfunc_101(2);
            w.x = w.x + (u.x + 0x4000);
            if (c <= GetPointDistance(&w)) {
                mTarget.x = v.x;
                mTarget.y = v.y;
                mTarget.z = v.z;
            } else {
                mTarget.x = w.x;
                mTarget.y = w.y;
                mTarget.z = w.z;
            }
            break;
        }
        default:
            FindSidePointNearPlayer(&v, 2);
            mTarget.x = v.x;
            mTarget.y = v.y;
            mTarget.z = v.z;
            break;
    }
}

// Take the point beside the other character that is nearest the player
int Pokemon::FindSidePointNearPlayer(Vec3 *b, s32 c) {
    Vec3 v1[4];
    v1[0].z = 0;
    v1[0].y = 0;
    v1[0].x = 0;
    v1[1].z = 0;
    v1[1].y = 0;
    v1[1].x = 0;
    v1[2].z = 0;
    v1[2].y = 0;
    v1[2].x = 0;
    v1[3].z = 0;
    v1[3].y = 0;
    v1[3].x = 0;
    s32 e;
    s32 v2 = 0x7fffffff;
    s32 v3 = -1;
    s32 d1;
    s32 d2;
    s32 f = c & 1;
    Unk02036684A k;
    s32 v4;
    Unk02003260H *n1 = 0;
    s32 m;
    Unk02003260H *n2 = 0;
    s32 z0 = 0;
    Unk02003260H *n3 = 0;
    Unk02003260H *n4 = 0;
    Unk02003260H *n5 = 0;
    s32 m2;
    s32 z1 = 0;
    s32 j;
    s32 z2 = -1;
    s32 i;
    int v5[4];
    int v6[4];
    Vec3 s;
    Vec3 u;
    Vec3 t;
    Vec3 w;
    Vec3 t0;
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    c = c & 2;
    for (i = 0; i < 4; i++) {
        if (f == 0) {
            t = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter : n1)
                    ->vfunc_101(i & 3);
            k = (Unk02036684A) (i & 3);
            u = t;
            m = i * 12;
            CopyVec(&v1[i], &u);
            w = GetFacingPointOffset((i + 2) & 3);
            v4 = w.x + v1[i].x;
            switch (i) {
                case 0:
                case 1:
                    if (v4 > (s32) 0xfffff000) {
                        v1[i].x = v1[i].x - (v4 + 0x1000);
                    }
                    break;
                case 2:
                case 3:
                    if (v4 < 0x1000) {
                        v1[i].x = v1[i].x + (0x1000 - v4);
                    }
                    break;
            }
            AddToVec(&v1[i], b);
            switch (k) {
                case 0:
                    v1[i].x = v1[i].x & 0xfffff000;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    v1[i].x = v1[i].x & 0xfffff000;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 2:
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 3:
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
            }
        } else {
            m = i * 12;
            CopyVec(&v1[i], b);
            switch (i & 3) {
                case 0:
                    t0 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter
                                                                        : n2)
                             ->vfunc_101(z0);
                    v1[i].z = v1[i].z + t0.z;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    t1 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter
                                                                        : n3)
                             ->vfunc_101(1);
                    v1[i].x = v1[i].x + t1.x;
                    v1[i].x = v1[i].x & 0xfffff000;
                    break;
                case 2:
                    t2 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter
                                                                        : n4)
                             ->vfunc_101(2);
                    v1[i].z = v1[i].z + t2.z;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 3:
                    t3 = (IsCharacterHandleValid(&mApproachTarget) != 0 ? (Unk02003260H *) mApproachTarget.mCharacter
                                                                        : n5)
                             ->vfunc_101(3);
                    v1[i].x = v1[i].x + t3.x;
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    break;
            }
        }
        m2 = i * 12;
        v5[i] = ComputeLength2D(GetPlayerPosition()->x - v1[i].x, GetPlayerPosition()->z - v1[i].z);
        v6[i] = z1;
        if (c == 0) {
            d1 = v1[i].x - vfunc_08()->x;
            d2 = v1[i].z - vfunc_08()->z;
            e = WrapRadians(FX_Atan2(d1, d2));
            d1 = (-(e >= 0 ? gSinCosTable[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2]
                           : -gSinCosTable[(((-e << 16) / 0x6488 & 0xffff) >> 4) * 2])) /
                 2;
            if (e < 0) {
                e = -e;
            }
            d2 = (-gSinCosTable[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) / 2;
            s.x = v1[i].x;
            s.y = v1[i].y;
            s.z = v1[i].z;
            for (j = 0; j < 4; j++) {
                if (IsBlockedPosition(&s) != 0) {
                    v6[i] = z2;
                    break;
                }
                s.x = s.x + d1;
                s.z = s.z + d2;
            }
        }
        if (v6[i] == 0) {
            if (v5[i] < v2) {
                v2 = v5[i];
                v3 = i;
            }
        }
    }
    if (v3 >= 0) {
        CopyVec(b, &v1[v3]);
        return 1;
    }
    return 0;
}

void Pokemon::UpdateForcedLeaveState(Vec3 *velocity) {
    s32 d = (gGameData->mUnk_7450.mSpeedRate * 1000) >> 12;
    switch (mStep) {
        case 0:
        case 1:
            mViewWarpDisabled = 1;
            if (mFlying == 0) {
                if (vfunc_08()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            if (mStep != 0) {
                SpawnEffect77();
            }
            switch (mMoveKind) {
                case 9:
                    PlaySpeciesStreamSound();
                    SpawnEffect9b();
                    SetAnimation(6);
                    mStep = 20;
                    break;
                case 10:
                    PlaySpeciesStreamSound();
                    SetAnimation(5);
                    mStep = 20;
                    break;
                case 18:
                    PlaySpeciesStreamSound();
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                default:
                    const Vec3 &v = GetViewSidePoint(this, 1);
                    mTarget.x = v.x;
                    mTarget.y = v.y;
                    mTarget.z = v.z;
                    if (vfunc_08()->x > mTarget.x) {
                        mTarget.x = mTarget.x - 0x20000;
                    } else {
                        mTarget.x = mTarget.x + 0x20000;
                    }
                    mTargetSet = 1;
                    ResetMoveState();
                    SetMoveAnimation();
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    mAnim.mStepsPerCall = 2;
                    if (mStep == 0) {
                        mStep = 10;
                    } else {
                        mStateTimer = 60;
                        mStep = 2;
                    }
                    break;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStep = 10;
            }
            break;
        case 10:
            AdvanceMove(velocity, d);
            if (IsNearViewSide(this) != 0) {
                PlaySpeciesStreamSound();
                if (DoesVanish() != 0) {
                    if (mHidden == 0) {
                        SpawnEffectPairBelow();
                    }
                    mStep = 40;
                } else {
                    mAfterimageSpacing = 4;
                    mStep = 11;
                }
            }
            break;
        case 11:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, d, mHeading);
            if (HasRisenOutOfView(this) != 0) {
                mStep = 100;
            }
            break;
        case 20:
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 40:
            mCanHide = 1;
            mHidden = 1;
            mStateCounter = 64;
            mStep = 41;
            break;
        case 41:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                mStep = 100;
            }
            break;
        case 100:
            mForcedLeaveFinished = 1;
            mCharacterFlags = mCharacterFlags & ~0x10;
            SetState(115);
            if (mRemoveAfterLeave != 0) {
                RemoveFromPlay();
            }
            break;
    }
}

void Pokemon::UpdateHopState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mViewWarpDisabled = 1;
            SetMoveAnimation();
            PlaySpeciesStreamSound();
            SpawnEffect77();
            if (ShouldSkipHop() != 0) {
                func_0200232c();
            } else {
                mVelocityY = GetJumpVelocity();
                mFallAccel = mBaseFallAccel;
                mStep = 1;
            }
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY = mVelocityY + mFallAccel;
            if (velocity->y + vfunc_08()->y < 0) {
                velocity->y = -vfunc_08()->y;
                func_0200232c();
            }
            break;
    }
}

void Pokemon::UpdateSpinState(Vec3 *velocity) {
    ApplyFall(velocity);
    switch (mStep) {
        case 0:
            if (mMoveKind != 9) {
                if (mMoveKind == 36) {
                    SetAnimation(12);
                } else {
                    SetMoveAnimation();
                }
            }
            mLineHitReaction = 2;
            StopEffects();
            {
                s32 c = GetCharacterId();
                if (c != 140 && c != 141) {
                    StopRecordEffect();
                }
            }
            mAnim.mFlags = mAnim.mFlags & ~ANIM_FLAG_PAUSED;
            mStateTimer = 30;
            mStep = 1;
            break;
        case 1: {
            u32 c = mFacing;
            if ((mStateTimer & 3) == 0) {
                c = c + 1;
                if (c >= 4) {
                    c = 0;
                }
            }
            SetFacing(c);
            if (mStateTimer == 0) {
                if (mGrown == 0) {
                    mLineHitReaction = 0;
                    SetState(2);
                }
            }
            break;
        }
    }
}

void Pokemon::UpdateLeaveState(Vec3 *velocity) {
    s32 d = (gGameData->mUnk_7450.mSpeedRate * 1000) >> 12;
    s32 f;
    switch (mStep) {
        case 0:
            if (mFlying == 0) {
                if (vfunc_08()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            SetMoveAnimation();
            switch (mMoveKind) {
                case 9:
                    mFgmHandle[0].Play(59);
                    SpawnEffect9b();
                    SetAnimation(6);
                    mStep = 20;
                    break;
                case 18:
                    mFgmHandle[0].Play(59);
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                case 10:
                    mFgmHandle[0].Play(59);
                    SetAnimation(5);
                    mStep = 20;
                    break;
                default:
                    const Vec3 &v = GetViewSidePoint(this, 1);
                    mTarget.x = v.x;
                    mTarget.y = v.y;
                    mTarget.z = v.z;
                    mTargetSet = 1;
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    if (DoesVanish() != 0) {
                        mFgmHandle[0].Play(59);
                        if (mHidden == 0) {
                            SpawnEffectPairBelow();
                        }
                        mCanHide = 1;
                        mHidden = 1;
                        mStateCounter = 64;
                    } else {
                        mAnim.mStepsPerCall = 2;
                    }
                    ResetMoveState();
                    mStep = 10;
                    break;
            }
            break;
        case 10:
            f = AdvanceMove(velocity, d);
            if (DoesVanish() != 0) {
                mStateCounter = mStateCounter - 1;
                mAlpha = mStateCounter >> 1;
                if (mStateCounter <= 0) {
                    mStep = 100;
                }
            } else if (IsNearViewSide(this) != 0) {
                mStep = 11;
            } else if (f != 0) {
                mStep = 0;
            }
            break;
        case 11:
            f = AdvanceMove(velocity, d);
            if (IsNearViewSide(this) != 0) {
                mFgmHandle[0].Play(59);
                mAfterimageSpacing = 4;
                mStep = 12;
            } else if (f != 0) {
                mStep = 0;
            }
            break;
        case 12:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, d, mHeading);
            if (HasRisenOutOfView(this) != 0) {
                mStep = 100;
            }
            break;
        case 20:
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 100:
            mHidden = 1;
            mDrawFlags = mDrawFlags | 1;
            mShadow.mHidden = 1;
            mCharacterFlags = mCharacterFlags & ~0x10;
            mCanHide = 0;
            mPokemonFlags = mPokemonFlags & ~0x400;
            SetState(115);
            break;
    }
}

s32 Map::IsCaptureActive() {
    return 0;
}
