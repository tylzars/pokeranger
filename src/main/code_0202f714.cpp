#include "main/code_0202f714.h"
#include "main/code_0202d20c.h"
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
#include "main/code_020441fc.h"
#include "main/code_020446f0.h"
#include "main/code_02044844.h"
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
#include "main/code_02043d44.h"
#include "main/code_02003260.h"
#include "main/code_0204124c.h"
#include "main/code_02041624.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02098a3c.h"
#include "main/code_0203a91c.h"
#include "main/code_02007048.h"
#include "main/code_02042e7c.h"
#include "main/code_020319dc.h"
#include "main/code_02044b28.h"
#include "main/code_02007818.h"
#include "main/code_020a604c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02030308(Vec3 *b) {
    u32 k;
    switch (mStep) {
        case 0:
            func_02041584();
            func_02042744();
            mVelocityY = GetJumpVelocity();
            mFallAccel = mUnk_604;
            mStep = 1;
            break;
        case 1:
            b->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                mUnk_61c = 0;
                mStep = 2;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                mUnk_61c = 120;
                func_020a60ec(&mUnk_4fd[0x1f], vfunc_4(), 0);
            }
            if (func_02007818(&mUnk_608) != 0) {
                SetAnimation(0);
                k = mFacing;
                if ((mUnk_620 & 3) == 0) {
                    k++;
                    if (k >= 4) {
                        k = 0;
                    }
                }
                SetFacing(k);
            } else {
                func_02007830((Unk02003260G *) &mUnk_608, 0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02030120(Vec3 *b) {
    s32 k;
    Vec3 *p;
    Vec3 *q;
    switch (mStep) {
        case 0:
            func_02041584();
            func_020426a4();
            func_02042e7c();
            mUnk_61c = 180;
            ResetMoveState();
            mUnk_2be = 4;
            mStep = 1;
            break;
        case 1:
            p = func_02044934();
            mTargetX = p->x;
            mTargetY = p->y;
            mTargetZ = p->z;
            AdvanceMove(b, GetRunSpeed());
            if (mUnk_61c == 0 || (GetHomeDistance() > GetHomeAreaExtent() && func_02041210() > func_02043d44())) {
                k = mUnk_682;
                if (k < 240) {
                    mUnk_682 = 240;
                }
                SetState(2);
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                switch (GetAnimation()) {
                    case 10:
                        SetAnimation(5);
                        break;
                    case 5:
                        mHeading = GetTargetHeading();
                        FaceHeading();
                        if (func_02007818(&mUnk_608) != 0) {
                            Vec3 w = GetFacingPointPosition(GetFacing());
                            (func_02007818(&mUnk_608) != 0 ? mUnk_608 : 0)->vfunc_74(&w);
                            Vec3 u;
                            q = (Vec3 *) &mTargetX;
                            u.x = q->x;
                            u.y = q->y;
                            u.z = q->z;
                            (func_02007818(&mUnk_608) != 0 ? mUnk_608 : 0)->vfunc_94(&u);
                        }
                        func_02007830((Unk02003260G *) &mUnk_608, 0);
                        ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(63);
                        if (mUnk_4e8 != 0) {
                            SetAnimation(11);
                            break;
                        }
                    default:
                        k = mUnk_682;
                        if (k < 240) {
                            mUnk_682 = 240;
                        }
                        SetState(6);
                        break;
                }
            }
            if (GetAnimation() == 5) {
                TurnTowardTarget();
            }
            break;
    }
}

void UnkStruct_020346f0::func_0203007c(Vec3 *b) {
    Vec3 *p;
    switch (mStep) {
        case 0:
            func_02041584();
            func_020426a4();
            func_02042e7c();
            mUnk_61c = 180;
            ResetMoveState();
            mUnk_2be = 3;
            mStep = 1;
            break;
        case 1:
            p = func_02044934();
            mTargetX = p->x;
            mTargetY = p->y;
            mTargetZ = p->z;
            AdvanceMove(b, GetRunSpeed());
            if (func_02041210() > func_02043d44() || mUnk_61c == 0) {
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202ffc4(Vec3 *b) {
    UnkStruct_020346f0 *p = func_02007818(&mUnk_608) != 0 ? mUnk_608 : 0;
    UnkStruct_020346f0 *q;
    p->vfunc_74(vfunc_76());
    b->y += 0x400;
    if (func_020403d0(this) != 0) {
        mUnk_2be = 0;
        mUnk_418 &= ~0x10;
        SetState(115);
        if (func_02007818(&mUnk_608) != 0) {
            q = func_02007818(&mUnk_608) != 0 ? mUnk_608 : 0;
            q->vfunc_87(vfunc_10());
        }
        func_02007830((Unk02003260G *) &mUnk_608, 0);
    }
}

void UnkStruct_020346f0::func_0202ff2c(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_02041584();
            if (mUnk_667 != 0) {
                func_02042e7c();
            }
            mVelocityY = GetJumpVelocity();
            mFallAccel = mUnk_604;
            mStep = 1;
            break;
        case 1:
            b->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                StartRunToViewEdge();
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202fe98(Vec3 *b) {
    s32 k;
    switch (mStep) {
        case 0:
            SpawnEffectPairBelow();
            func_02041f44(0);
            SetAnimation(3);
            mUnk_65d = 0;
            func_02042e3c(1);
            func_02042e7c();
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SpawnEffectPairBelow();
                mUnk_65d = 1;
                func_02042e3c(0);
                k = mUnk_682;
                if (k < 180) {
                    mUnk_682 = 180;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202fe5c(Vec3 *b) {
    switch (mStep) {
        case 0:
            mUnk_61c = func_02042d28();
            mStep = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                SetState(19);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202fd74(Vec3 *b) {
    if ((mUnk_620 & 15) == 0) {
        SpawnEffectPairBelow();
    }
    switch (mStep) {
        case 0:
            SetAnimation(10);
            mStep = 1;
            break;
        case 1:
            b->y = -0x200;
            if (b->y + vfunc_76()->y < -0x8000) {
                vfunc_75(vfunc_76()->x, 0, vfunc_76()->z);
                mUnk_65d = 1;
                mUnk_8c &= ~2;
                SetState(3);
            } else {
                mUnk_65d = 0;
                mUnk_8a = -vfunc_76()->y >> 9;
                mUnk_8c |= 2;
                func_02041f44(1);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202fc38(Vec3 *b) {
    switch (mStep) {
        case 0:
            func_02041f44(0);
            SpawnEffectPairBelow();
            SetAnimation(11);
            mVelocityY = GetJumpVelocity();
            vfunc_75(vfunc_76()->x, -0x8000, vfunc_76()->z);
            mStep = 1;
            break;
        case 1:
            mVelocityY += mUnk_604;
            b->y = mVelocityY;
            mUnk_65d = 0;
            if (b->y + vfunc_76()->y < 0) {
                mUnk_8a = -vfunc_76()->y >> 9;
                mUnk_8c |= 2;
            } else {
                mUnk_8c &= ~2;
                mStep = 2;
            }
            break;
        case 2:
            mVelocityY += mUnk_604;
            b->y = mVelocityY;
            if (b->y < 0) {
                if (b->y + vfunc_76()->y <= 0) {
                    b->y = -vfunc_76()->y;
                    func_02042e3c(1);
                    SpawnEffectPairBelow();
                    SetState(3);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f8ec(Vec3 *b) {
    s32 n = 0;
    s32 f = 0;
    u32 i;
    s32 k;
    Vec3 v;
    Vec3 w;
    Vec3 *p;
    switch (mStep) {
        case 0:
            if (mUnk_4e8 != 0) {
                SetAnimation(11);
            } else {
                SetAnimation(1);
            }
            func_02041f44(0);
            SpawnEffectPairBelow();
            mVelocityY = GetJumpVelocity();
            vfunc_75(vfunc_76()->x, -0x8000, vfunc_76()->z);
            func_02040518(this);
            mTurnHeading = mHeading;
            FaceHeading();
            mUnk_65d = 0;
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (GetAnimation() == 11) {
                    SetAnimation(1);
                }
            }
            if (mUnk_498 != 0) {
                for (i = 0; i < mUnk_498->mUnk_00->mUnk_00; i++) {
                    p = func_02044b28(mUnk_498, i);
                    if (p->y > 0) {
                        if (mUnk_498->mUnk_00 != 0 && i <= mUnk_498->mUnk_00->mUnk_00) {
                            mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 &= ~1;
                        }
                    } else {
                        if (mUnk_498->mUnk_00 != 0 && i <= mUnk_498->mUnk_00->mUnk_00) {
                            mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 |= 1;
                        }
                        if (n == 0 && (mUnk_620 & 15) == 0) {
                            n = 1;
                            v.x = p->x;
                            v.y = p->y;
                            v.z = p->z;
                            SpawnEffectPairAt(&v);
                        }
                    }
                }
            }
            mVelocityY += mUnk_604;
            b->y = mVelocityY;
            AddHeadingStep(b, GetRunSpeed(), mTurnHeading);
            if (b->y < 0) {
                if (b->y + vfunc_76()->y <= 0) {
                    SpawnEffectPairBelow();
                    if (mUnk_498 != 0) {
                        mUnk_65d = 1;
                        mStep = 3;
                    } else {
                        b->y = -vfunc_76()->y;
                        if (mUnk_4e4 != 0) {
                            SetAnimation(10);
                            mStep = 2;
                        } else {
                            mStep = 10;
                        }
                    }
                }
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mStep = 10;
            }
            break;
        case 3:
            mVelocityY += mUnk_604;
            b->y = mVelocityY;
            for (i = n; i < mUnk_498->mUnk_00->mUnk_00; i++) {
                p = func_02044b28(mUnk_498, i);
                if (p->y > 0) {
                    f = 1;
                    if (mUnk_498->mUnk_00 != 0 && i <= mUnk_498->mUnk_00->mUnk_00) {
                        mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 &= ~1;
                    }
                    if (n == 0 && (mUnk_620 & 15) == 0) {
                        n = 1;
                        w.x = p->x;
                        w.y = p->y;
                        w.z = p->z;
                        SpawnEffectPairAt(&w);
                    }
                } else {
                    if (mUnk_498->mUnk_00 != 0 && i <= mUnk_498->mUnk_00->mUnk_00) {
                        mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 |= 1;
                    }
                }
            }
            if (f == 0) {
                b->y = -vfunc_76()->y;
                mStep = 10;
            }
            break;
        case 10:
            mUnk_65d = 1;
            k = mUnk_682;
            if (k < 240) {
                mUnk_682 = 240;
            }
            SetState(2);
            break;
    }
}

void UnkStruct_020346f0::func_0202f814(Vec3 *b) {
    s32 k;
    switch (mStep) {
        case 0:
            func_02042e3c(0);
            mUnk_61e = 64;
            func_02042794();
            mStep = 1;
            break;
        case 1:
            mUnk_61e = mUnk_61e - 1;
            mUnk_41f = mUnk_61e >> 1;
            if (mUnk_61e <= 0) {
                func_02040518(this);
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, GetWalkSpeed()) != 0) {
                mUnk_61e = 0;
                mStep = 3;
            }
            break;
        case 3:
            mUnk_61e = mUnk_61e + 1;
            mUnk_41f = mUnk_61e >> 1;
            if (mUnk_61e >= 64) {
                mUnk_41f = 30;
                k = mUnk_682;
                if (k < 300) {
                    mUnk_682 = 300;
                }
                func_02042e3c(1);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f714(Vec3 *b) {
    s32 i;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    switch (mStep) {
        case 0:
            func_02041584();
            func_020426a4();
            func_02042e7c();
            func_02040720(&w, this);
            mTargetX = w.x;
            mTargetY = w.y;
            mTargetZ = w.z;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            AdvanceMove(b, GetRunSpeed());
            if (vfunc_76()->y < 0x1000) {
                k = mUnk_682;
                if (k < 240) {
                    mUnk_682 = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
    if (func_02042d58() == 35) {
        if (mKind == 0) {
            Vec3 *p = func_02044934();
            mTargetX = p->x;
            mTargetY = p->y;
            mTargetZ = p->z;
        } else if (func_02040868(this, &v, &i, &j) != 0) {
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
        }
    }
}
