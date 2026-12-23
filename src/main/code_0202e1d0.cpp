#include "main/code_0202e1d0.h"
#include "main/code_0202c42c.h"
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
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_020a5c54.h"
#include "main/code_020020d4.h"
#include "main/code_02004058.h"
#include "main/code_020378d0.h"
#include "main/code_02042e7c.h"
#include "main/code_02096248.h"
#include "main/code_02042b8c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0202f58c(Vec3 *b) {
    s32 k;
    UnkStruct_020346f0 *p;
    s32 i;
    s32 t;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            PlayWazaSound(gWazaSound, 0x2055);
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_65d = 1;
                func_02042e3c(0);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                vfunc_74(func_02040720(this));
                for (i = 0; i < 2; i++) {
                    t = vfunc_4();
                    if (t == 142) {
                        t = 143;
                    }
                    Vec3 w = func_02040720(this);
                    p = func_02040140(this, t, &w, mHeading);
                    p->func_0203f858(this);
                }
                mStep = 10;
            }
            break;
        case 10:
            mStateTimer = func_02044ab4(45);
            mStep = 11;
            break;
        case 11:
            if (mStateTimer == 0) {
                SetAnimation(11);
                mUnk_65d = 0;
                PlayWazaSound(gWazaSound, 0x2054);
                mStep = 12;
            }
            break;
        case 12:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                func_02042e3c(1);
                k = mNoActionTimer;
                if (k < 480) {
                    mNoActionTimer = 480;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f314(Vec3 *b) {
    s32 k;
    Vec3 w;
    Vec3 t;
    s32 m;
    s32 e;
    s32 c;
    s32 *p;
    u16 *q;
    Vec3 *d;
    switch (mStep) {
        case 0:
            SetAnimation(8);
            func_020426a4();
            func_02042e7c();
            const Vec3 &v = func_02040720(this);
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
            p = &mTurnHeading;
            *p = GetTargetHeading();
            mStateValue = *p;
            mStep = 1;
            break;

        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(3);
                mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
                mUnk_2be = 2;
                t = GetFacingPointOffset(GetFacing());
                d = &t;
                e = d->y;
                func_020b1468(&w, 0, e, 0);
                SpawnRecordEffect(&mRecordEffect, GetFacing(), &w, 0);
                mStateTimer = 180;
                mStep = 2;
            }
            break;

        case 2:
            m = GetRunSpeed();
            p = &mStateValue;
            *p = WrapRadians(*p - 428);
            b->x = b->x + (-(m * ((*p >= 0) ? (data_020df688[(((*p << 16) / 0x6488 & 0xffff) >> 4) * 2])
                                            : (-data_020df688[(((-(*p) << 16) / 0x6488 & 0xffff) >> 4) * 2]))) >>
                           12);
            c = mStateValue;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            c = mTurnHeading;
            if (c >= 0) {
                e = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                e = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            m = m / 2;
            b->x = b->x + (-(m * e) >> 12);
            c = mTurnHeading;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            if (mStateTimer == 0) {
                SetAnimation(9);
                mUnk_2be = 0;
                mStep = 3;
            }
            break;

        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                StopRecordEffect();
                k = mNoActionTimer;
                if (k < 240) {
                    mNoActionTimer = 240;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f1f4(Vec3 *b) {
    s32 k;
    u16 *p;
    switch (mStep) {
        case 0:
            PlayWazaSound(gWazaSound, 0x2057);
            SetAnimation(5);
            func_02042e3c(0);
            func_02040fe0(0);
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                const Vec3 &v = func_02040720(this);
                mTargetX = v.x;
                mTargetY = v.y;
                mTargetZ = v.z;
                ResetMoveState();
                mUnk_65d = 1;
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, GetRunSpeed()) != 0) {
                PlayWazaSound(gWazaSound, 0x2058);
                SetAnimation(11);
                mUnk_65d = 0;
                mStep = 3;
            }
            break;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02042e3c(1);
                k = mNoActionTimer;
                if (k < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f15c(Vec3 *b) {
    s32 k;
    u16 *p;
    switch (mStep) {
        case 0:
            SetAnimation(3);
            mStep = 1;
            return;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (IsCharacterHandleValid(&mOtherObject) != 0) {
                    func_0202cd68(this, (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : 0)->vfunc_4());
                    SetAnimation(0);
                    mUnk_633 = 1;
                    k = mNoActionTimer;
                    if (k < 240) {
                        mNoActionTimer = 240;
                    }
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202effc(Vec3 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 t;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            mUnk_2b6 = 2;
            mStateValue = vfunc_76()->x;
            mUnk_714 = vfunc_76()->z;
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1:
            t = GetAngleVector(func_02044aa0(12868));
            func_020b1468(&v, mStateValue + t.x * 6, 0, mUnk_714 + t.z * 6);
            mTargetX = v.x;
            mTargetY = v.y;
            mTargetZ = v.z;
            mHeading = GetTargetHeading();
            mTargetSet = 1;
            ResetMoveState();
            mStep = 2;
            break;
        case 2:
            if (AdvanceMove(b, 4000) != 0) {
                func_020b1468(&w, mStateValue, 0, mUnk_714);
                mTargetX = w.x;
                mTargetY = w.y;
                mTargetZ = w.z;
                mHeading = GetTargetHeading();
                mTargetSet = 1;
                ResetMoveState();
                mStep = 3;
            }
            break;
        case 3:
            if (AdvanceMove(b, 4000) != 0) {
                if (mStateTimer != 0) {
                    mStep = 1;
                } else {
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202eeec(Vec3 *b) {
    s32 k;
    u16 *p;
    switch (mStep) {
        case 0:
            func_020426a4();
            mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            if (mUnk_4e4 != 0) {
                SetAnimation(10);
                mStep = 1;
                return;
            }
            SetAnimation(5);
            mStep = 2;
            return;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(5);
                mStep = 2;
                return;
            }
            break;
        case 2:
            mUnk_65f = 1;
            func_020448fc(1);
            PlayWazaSound(gWazaSound, 0x202b);
            mStateTimer = 0;
            mStep = 3;
            return;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                k = mNoActionTimer;
                if (k < 30) {
                    mNoActionTimer = 30;
                }
                SetState(2);
                return;
            }
            mUnk_65e = 1;
            k = mStateTimer;
            if (k == 0) {
                mStateTimer = 30;
                func_02041e98();
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202ecc8(Vec3 *b) {
    s32 k;
    s32 *p;
    u16 *q;
    switch (mStep) {
        case 0:
            mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            if (vfunc_76()->y > 0) {
                SetAnimation(13);
                mUnk_2b6 = 2;
                mVelocityY = GetJumpVelocity();
                mStep = 1;
            } else {
                SetAnimation(10);
                mStep = 10;
            }
            break;
        case 1:
            p = &mVelocityY;
            *p = *p + mUnk_604;
            b->y = *p;
            if (b->y < 0) {
                func_02042e7c();
                SetAnimation(14);
                mStateTimer = 0;
                mUnk_2b6 = 1;
                mUnk_65f = 1;
                mStep = 2;
            }
            break;
        case 2:
            p = &mVelocityY;
            *p = *p + mUnk_604;
            b->y = *p;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_020448fc(1);
                PlayWazaSound(gWazaSound, 0x202b);
                SetAnimation(5);
                mStep = 100;
            }
            break;
        case 10:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02042e7c();
                SetAnimation(5);
                func_020448fc(1);
                PlayWazaSound(gWazaSound, 0x202b);
                mStep = 100;
            }
            break;
        case 100:
            mUnk_65e = 1;
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                SetAnimation(0);
                k = mNoActionTimer;
                if (k < 30) {
                    mNoActionTimer = 30;
                }
                mUnk_6f3 = 0;
                if (mUnk_623 != 0) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    mUnk_6f0 = func_02044ab4(300) + 1800;
                }
                SetState(2);
            } else {
                if ((mUpdateFrames & 31) == 0) {
                    func_020448fc(1);
                }
                k = mStateTimer;
                if (k == 0) {
                    mStateTimer = 30;
                    func_02041e98();
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202ec10(Vec3 *b) {
    s32 k;
    Unk0206a318C r;
    Vec3 w;
    MapWeatherSetView *q;
    u16 *p;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                q = &mUnk_2f8->mUnk_374;
                if (q->mPulseKiriOn == 0) {
                    SetMapWeatherPulseKiri(q, 1, 60);
                }
                w = *vfunc_76();
                SpawnPlainEffect(&r, this, 52, &w, 0, 0, 0xffff);
                k = mNoActionTimer;
                if (k < 720) {
                    mNoActionTimer = 720;
                }
                SetState(3);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202eac8(Vec3 *b) {
    Vec3 v;
    Unk0206a318C c;
    u32 t;
    u16 *p;
    s32 k;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            v = GetMapOrigin(&mUnk_2f8);
            mTargetX = v.x + 0x10000;
            mTargetY = v.y;
            mTargetZ = v.z + 0xe000;
            mTargetSet = 1;
            mStep = 1;
            break;
        case 1:
            if (AdvanceMove(b, GetWalkSpeed()) != 0) {
                SetMapWeatherPulseKiri(&mUnk_2f8->mUnk_374, 0, 60);
                SetAnimation(3);
                mStateTimer = 0;
                mUnk_61e = 2;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                func_02042e7c();
                t = GetFacing();
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                SpawnRecordEffect(&c, t, 0, 0);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                SetFacing(t);
                mHeading = func_02044844(t);
                mStateTimer = 20;
            }
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    k = mNoActionTimer;
                    if (k < 120) {
                        mNoActionTimer = 120;
                    }
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e9c4(Vec3 *b) {
    Unk0206a318C r;
    Vec3 v;
    u32 t;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            mStateTimer = 0;
            mUnk_61e = 1;
            mStep = 1;
            return;
        case 1:
            if (mStateTimer == 0) {
                func_02042e7c();
                t = GetFacing();
                v = GetAngleVector(mHeading);
                Vec3 w = GetFacingPointPosition(t);
                SpawnKindFlagEffect(&r, this, 371, &w, &v, 0xffff);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                SetFacing(t);
                mHeading = func_02044844(t);
                mStateTimer = 20;
            }
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    s32 k = GetNoActionTime();
                    if (mNoActionTimer < k) {
                        mNoActionTimer = k;
                    }
                    SetAnimation(0);
                    SetState(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e838(Vec3 *b) {
    Vec3 w;
    Vec3 v;
    Unk0206a318C r;
    s32 t;
    switch (mStep) {
        case 0:
            func_020441fc();
            mStep = 1;
            break;
        case 1:
            w = *vfunc_80();
            func_020b1468(&v, 0, 0, 1);
            SpawnPlainEffect(&r, this, 301, &w, 0, &v, 0xffff);
            mStateTimer = 60;
            mStep = 2;
            break;
        case 2:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                t = vfunc_4();
                if (mStateValue == 0) {
                    switch (t) {
                        case 229:
                            switch (func_02044ab4(3)) {
                                case 1:
                                    t = 230;
                                    break;
                                case 2:
                                    t = 232;
                                    break;
                                default:
                                    t = 234;
                                    break;
                            }
                            break;
                        case 230:
                            if (func_02044ab4(2) == 1) {
                                t = 232;
                            } else {
                                t = 234;
                            }
                            break;
                        case 232:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 234;
                            }
                            break;
                        case 234:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 232;
                            }
                            break;
                    }
                } else {
                    t = 229;
                }
                func_0202cd68(this, t);
                FaceHeading();
                mStateTimer = 120;
                mStep = 3;
            }
            break;
        case 3:
            if (mStateTimer == 0) {
                mUnk_6f3 = 0;
                if (vfunc_4() == 229) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    mUnk_6f0 = func_02044ab4(120) + 1320;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e630(Vec3 *b) {
    Unk0206a318C c;
    Unk0206a318C r;
    Vec3 w;
    u32 t;
    switch (mStep) {
        case 0:
            func_020441fc();
            FaceHeading();
            if (vfunc_76()->y > 0) {
                mStep = 1;
            } else {
                mStep = 2;
            }
            break;
        case 1:
            if (vfunc_76()->y > 0) {
                ApplyFall(b);
            } else {
                PlayWazaSound(gWazaSound, 0x203f);
                func_020448fc(1);
                mStep = 2;
            }
            break;
        case 2:
            func_02042e7c();
            func_020426a4();
            SetAnimation(3);
            mStateTimer = mRecord->mUnk_28->mEffectDelayFrameCount;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                SpawnRecordEffect(&c, GetFacing(), 0, 0);
                mStep = 10;
            }
            break;
        case 10:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_6f3 = 0;
                t = func_02044ab4(3);
                if (t == mUnk_6f2) {
                    t++;
                    if ((s32) t >= 3) {
                        t = 0;
                    }
                }
                mUnk_6f2 = t;
                if (vfunc_4() == 7) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                    switch (t) {
                        case 0:
                            t = 422;
                            break;
                        case 1:
                            t = 423;
                            break;
                        default:
                            t = 424;
                            break;
                    }
                } else {
                    if (vfunc_4() == 8) {
                        mUnk_6f0 = func_02044ab4(60) + 3600;
                    } else {
                        mUnk_6f0 = func_02044ab4(120) + 840;
                    }
                    switch (t) {
                        case 0:
                            t = 419;
                            break;
                        case 1:
                            t = 420;
                            break;
                        default:
                            t = 421;
                            break;
                    }
                }
                w = *vfunc_76();
                SpawnKindFlagEffect(&r, this, t, &w, 0, 0xffff);
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e5cc(Vec3 *b) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_704 = 75;
                mUnk_706 = 1;
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e480(Vec3 *b) {
    Vec3 v;
    Vec3 w;
    UnkStruct_020346f0 *p;
    const Vec3 &u = GetFocusPosition(this);
    s32 x = u.x;
    x = (s64) x;
    s32 z = u.z;
    s32 c = mRecord->mSize;
    c = (c + c / 2 + 128) << 9;
    switch (mStep) {
        case 0:
            func_02042e7c();
            SetAnimation(5);
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_020b1468(&v, x - c, 0, z);
                p = func_02040140(this, 82, &v, WrapRadians(GetPointHeading(&v) + 12868));
                if (p != 0) {
                    p->func_02042e7c();
                    if ((mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                SetAnimation(0);
                mStateTimer = 30;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                func_020b1468(&w, x + c, 0, z);
                p = func_02040140(this, 82, &w, WrapRadians(GetPointHeading(&w) + 12868));
                if (p != 0) {
                    p->func_02042e7c();
                    if ((mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e338(Vec3 *b) {
    Vec3 v;
    Unk0206a318C r;
    u32 t;
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            func_020426a4();
            v = GetAngleVector(mHeading);
            Vec3 w = GetFacingPointPosition(GetFacing());
            if (vfunc_4() == 141) {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 403;
                        break;
                    case 1:
                        t = 404;
                        break;
                    default:
                        t = 405;
                        break;
                }
                StopAllEffectsByOwner(&mUnk_2f8->mUnk_19b0, (s32) this);
            } else {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 406;
                        break;
                    case 1:
                        t = 407;
                        break;
                    default:
                        t = 408;
                        break;
                }
            }
            SpawnKindFlagEffect(&r, this, t, &w, &v, 0xffff);
            mRecordEffect.mUnk_00 = r.mUnk_00;
            mRecordEffect.mUnk_04 = r.mUnk_04;
            mStep = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (vfunc_4() == 141) {
                    mUnk_6f0 = 420;
                } else {
                    mUnk_6f0 = 480;
                }
                SetState(2);
            }
            break;
    }
}

s32 Pokemon::func_v70(s32 a, s32 b) {
    if (mUnk_4a0 == 2) {
        return 0;
    }
    if (Character::func_v70(a, b) != 0) {
        return 1;
    }
    switch (mUnk_618) {
        case 21:
        case 79:
        case 80:
        case 81:
        case 82:
            return 0;
    }
    return 1;
}

void Pokemon::vfunc_14() {
    s32 x;
    Vec3 v;
    Vec3 w;
    s32 y;
    s32 z;
    s32 t;
    if (MapAccess::mUnk_00 == 0) {
        return;
    }
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (((UnkStruct_020346f0 *) this)->IsLargeSize() != 0) {
            t = 24;
        } else if (((UnkStruct_020346f0 *) this)->IsSmallSize() != 0) {
            t = 10;
        } else {
            t = 16;
        }
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    } else {
        s32 p = mUnk_4b8->mUnk_09;
        s32 q = mUnk_4b8->mUnk_0a;
        s32 k = mUnk_4b8->mUnk_0b;
        z = k;
        if ((u32) ((UnkStruct_020346f0 *) this)->GetFacing() >= 2) {
            p = -p;
        }
        x = p + (Billboard::mUnk_2a0.mUnk_0a >> 8) << 9;
        y = q - (Billboard::mUnk_2a0.mUnk_0c >> 8) << 9;
        z <<= 9;
        t = mUnk_4b8->mSize;
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    }
    func_020b1468(&v, x, y, z);
    w = *vfunc_08();
    func_020b1434(&v, &w);
    Unk02040018F r = GetMapScreenPosition(&this->MapAccess::mUnk_00, &v);
    TPTarget::mUnk_18 = r.mUnk_00;
    TPTarget::mUnk_1c = r.mUnk_04;
    TPTarget::mUnk_20 = v.z;
}

#pragma thumb off
