#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_0200db4c.h"
#include "main/code_02007818.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_020029a8.h"
#include "main/code_02002e00.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"
#include "main/code_0201dba4.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_02008878() {
    mUnk_65c = 0;
    ClearVelocity();
    EnterState17();
    return 1;
}

s32 UnkStruct_02007bc4::func_02008744(Vec3 *param_1) {
    mUnk_65c = 0;
    ClearVelocity();
    Vec3 a;
    a.x = param_1->x;
    a.y = param_1->y;
    a.z = param_1->z;
    Vec3 b;
    Vec3 *w = vfunc_130();
    b.x = w->x;
    b.y = w->y;
    b.z = w->z;
    SubtractFromVec(&a, &b);
    a.y = 0;
    s32 m = VEC_Mag(&a);
    s32 q = (mUnk_62c->mUnk_be << 9) / 3600;
    s64 r = (s64) (m << 1) * q;
    mUnk_664 = FX_Sqrt(r + 0x800 >> 12);
    mUnk_724 = param_1->x;
    mUnk_728 = param_1->y;
    mUnk_72c = param_1->z;
    mUnk_708 = mUnk_664;
    Unk02003260L *l = mUnk_62c;
    s32 c = (l->mUnk_be << 9) / 3600 * 2;
    s32 d = (l->mUnk_c4 << 9) / 3600;
    if (d >= c) {
        mUnk_70c = c;
    } else {
        mUnk_70c = d;
    }
    mUnk_710 = 0;
    func_02004ed4(1);
    EnterState37(param_1);
    return 1;
}

s32 UnkStruct_02007bc4::func_02008618(Unk02003260A *param_1) {
    s32 k;
    s32 v = param_1->vfunc_10();
    if (v == 56) {
        k = 1;
    } else if (v == 57) {
        k = 2;
    } else if (v == 90) {
        k = 3;
    } else {
        k = 0;
    }
    SetCharacterHandle(&mUnk_754, param_1);
    if (k != 3) {
        Vec3 t = *vfunc_130();
        t.z -= 0x200;
        SetRunControl(gCharacterMgr, param_1, &t);
        param_1->mUnk_2fc.mDisabled = 1;
        param_1->mUnk_2bf &= ~COLLISION_FLAG_SOLID;
    }
    mUnk_65c = 0;
    ClearVelocity();
    s32 q;
    if (mUnk_68c.mAngle > 0) {
        q = 0x25b3;
    } else {
        q = -0x25b3;
    }
    if (k != 3) {
        EnterState18();
    } else {
        EnterState24();
    }
    SetupRide(k, 1);
    SetCharacterHeading(this, q);
    SetRideHeading(q);
    return 1;
}

Unk02003260A *UnkStruct_02007bc4::func_02008488() {
    Unk02003260A *a;
    if (IsCharacterHandleValid(&mUnk_754) != 0) {
        a = mUnk_754.mCharacter;
    } else {
        a = 0;
    }
    if (a) {
        s32 i = FindMemberIndex(&gGameData->mParties[mUnk_558], a);
        Party *p = &gGameData->mParties[mUnk_558];
        if (p->mMembers[i].mKind == 1) {
            p->mMembers[i].mData.mRidden = 0;
        }
        a->vfunc_d0();
        a->vfunc_128(vfunc_130());
    } else {
        Unk02040018S q;
        switch (mUnk_750) {
            case 1:
                q.mUnk_00 = 56;
                break;
            case 2:
                q.mUnk_00 = 57;
                break;
        }
        q.mUnk_04 = 0;
        q.mUnk_08 = 0;
        q.mUnk_0c = *vfunc_130();
        q.mUnk_0c.z += 0x200;
        q.mUnk_18 = 0;
        q.mUnk_24 = 0;
        q.mUnk_26 = -1;
        q.mUnk_28 = 0;
        q.mUnk_2c = 0;
        a = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&q, mUnk_2f8);
        SetWaitControl(gCharacterMgr, a);
    }
    return a;
}

enum Unk02008364A { Unk02008364A_0, Unk02008364A_1 };

static inline Unk02008364A func_02008364_inline(Party *p, s32 i) {
    Unk02008364A z = Unk02008364A_0;
    if (p->mMembers[i].mKind == 1 && p->mMembers[i].mData.mRidden != 0) {
        z = Unk02008364A_1;
    }
    return z;
}

s32 UnkStruct_02007bc4::func_02008364(Vec3 *param_1, s32 param_2, s32 param_3) {
    mUnk_75c = param_3;
    SetCharacterHandle(&mUnk_754, 0);
    if (mUnk_48c == 1) {
        Party *p = &gGameData->mParties[mUnk_558];
        s32 v1 = p->mMemberCount;
        s32 i;
        for (i = 0; i < v1; i++) {
            if (func_02008364_inline(&gGameData->mParties[mUnk_558], i)) {
                SetCharacterHandle(&mUnk_754, GetMemberCharacter(p, i));
                break;
            }
        }
    }
    if (param_2) {
        if (mUnk_750 == 3) {
            EnterState25(param_1);
        } else {
            EnterState22();
        }
    } else {
        func_02008488();
        ReleaseRide();
        EnterRestState();
    }
    return 1;
}

void UnkStruct_02007bc4::func_02008308(s32 param_1) {
    enum Unk02008308A { Unk02008308A_0 };
    Unk02008308A v = (Unk02008308A) mUnk_5f0;
    if (gPlayerStateFlags[v].mFlags[11] != 0) {
        if (param_1) {
            vfunc_3c(10);
        } else {
            vfunc_3c(9);
        }
    }
}

void UnkStruct_02007bc4::func_020082d4() {
    if ((u32) (mUnk_5f0 - 9) > 1) {
        return;
    }
    ReleaseExtraBillboard();
    mUnk_2b7 &= ~ANIM_FLAG_PAUSED;
    EnterRestState();
}

void UnkStruct_02007bc4::func_02008298(s32 param_1) {
    if (param_1) {
        vfunc_3c(2);
    } else {
        vfunc_3c(1);
    }
}

s32 UnkStruct_02007bc4::func_0200828c() {
    return EnterState32();
}

void UnkStruct_02007bc4::func_0200827c() {
    EnterLandingState(10);
}

s32 Player::func_0200240c() {
    if (mUnk_48c == 1) {
        return 1;
    }
    if (mUnk_48c == 2) {
        if (func_020024ec() == 0xff) {
            return 1;
        }
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_0200820c(s32 param_1) {
    if (param_1 == 0) {
        param_1 = 0x2000;
    }
    EnterState29();
    mUnk_6e8 = param_1;
    return 1;
}

void UnkStruct_02007bc4::func_02008194() {
    enum Unk02008194A { Unk02008194A_0 };
    Unk02008194A v = (Unk02008194A) mUnk_5f0;
    if (v == 30) {
        func_020117f4();
        EnterLadderState();
        mUnk_508[0].Play(GetLadderStepFgm(GetProbeTerrainAt(&mUnk_2fc, vfunc_130())));
    } else if (v == 31) {
        func_020117f4();
        EnterLadderDownState();
    }
}

s32 ModeBase::TryRequestCaptureAt(s32 player, Vec3 *position, Unk0210b404B *character) {
    return 0;
}

s32 ModeMgr::TryRequestCaptureAt(s32 player, Vec3 *position, Unk0210b404B *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->TryRequestCaptureAt(player, position, character);
    }
    return 0;
}

s32 ModeBase::ForceCaptureAt(s32 player, Vec3 *position, Unk0210b404B *character) {
    return 0;
}

s32 ModeMgr::ForceCaptureAt(s32 player, Vec3 *position, Unk0210b404B *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ForceCaptureAt(player, position, character);
    }
    return 0;
}

enum Unk02007bc4A { Unk02007bc4A_0 };

void Player::func_v2(CollCommon *b) {
    UnkStruct_02007bc4 *self = (UnkStruct_02007bc4 *) this;
    UnkStruct_B *param_1 = (UnkStruct_B *) b;
    u8 t = param_1->mUnk_04;
    s32 a;
    Vec3 v;
    Vec3 c3;
    Vec3 c;
    Vec3 d;
    Vec3 d3;
    if (self->mUnk_48c == 1) {
        if (self->mUnk_615 != 0) {
            return;
        }
        if (self->mUnk_617 != 0) {
            return;
        }
        if (self->mUnk_61a != 0) {
            return;
        }
        if (t == 2) {
            if (param_1->vfunc_3() != 0) {
                return;
            }
        }
        if (t != 32) {
            return;
        }
        if (param_1->vfunc_3() == 0) {
            return;
        }
        if (self->mUnk_2f8 == 0) {
            return;
        }
        Unk02003260P *k = self->mUnk_2f8->mUnk_1a68;
        s32 f;
        if (k) {
            f = k->mUnk_10 != 0;
        } else {
            f = 0;
        }
        if (f) {
            return;
        }
        u8 v1 = param_1->mUnk_06;
        UnkStruct_02007bc4 *v2 = param_1->mUnk_34;
        if (v1 == 1) {
            Unk02007bc4A i = (Unk02007bc4A) self->mUnk_5f0;
            if (gPlayerStateFlags[i].mFlags[7] == 0) {
                return;
            }
            if (self->mUnk_418 & 0x80000) {
                return;
            }
            if (v2->mUnk_418 & 0x80000) {
                return;
            }
            Party *y = &gGameData->mParties[self->mUnk_558];
            gModeMgr->vfunc_51(self->mUnk_558, &y->mCameraGoal, v2);
            self->mUnk_61a = 60;
        } else if (v1 == 2) {
            Unk02007bc4A i1 = (Unk02007bc4A) self->mUnk_5f0;
            if (gPlayerStateFlags[i1].mFlags[8] == 0) {
                return;
            }
            v.z = 0;
            v.y = 0;
            v.x = 0;
            if (v2) {
                v2->vfunc_98(&v, &a);
                a = (s32) (((s64) a * ((self->mUnk_62c->mUnk_a6 << 12) / 100) + 0x800) >> 12);
            } else {
                Vec3 *w = self->vfunc_140();
                c.x = w->x;
                c.y = w->y;
                c.z = w->z;
                CopyVec(&v, &c);
                Vec3 *u = param_1->vfunc_4();
                d.x = u->x;
                d.y = u->y;
                d.z = u->z;
                SubtractFromVec(&v, &d);
                v.y = 0;
                a = (self->mUnk_62c->mUnk_a8 << 12) / 100;
            }
            if (IsZeroVec(&v) == 0) {
                ResizeVec(&v, a);
                v.y = (self->mUnk_62c->mUnk_aa << 9) / 60;
                if (self->mUnk_750 != 0) {
                    self->EnterRideDamageState(&v, (self->mUnk_62c->mUnk_ac << 9) / 3600);
                } else {
                    self->EnterDamageState(&v, (self->mUnk_62c->mUnk_ac << 9) / 3600);
                }
            } else {
                if (self->mUnk_750 != 0) {
                    self->EnterRideDamageStateStill();
                } else {
                    self->EnterDamageStateStill();
                }
            }
            self->func_02004ed4(1);
            self->mUnk_610 = self->mUnk_62c->mUnk_a4;
            s32 x = self->mUnk_62c->mUnk_ae;
            self->mUnk_618 = x;
            if (x > 0) {
                self->mUnk_615 = 1;
            } else {
                self->mUnk_615 = 0;
            }
        } else if (v1 == 3) {
            Unk02007bc4A i2 = (Unk02007bc4A) self->mUnk_5f0;
            if (gPlayerStateFlags[i2].mFlags[9] == 0) {
                return;
            }
            if (v2 == 0) {
                return;
            }
            Vec3 *w = self->vfunc_140();
            c3.x = w->x;
            c3.y = w->y;
            c3.z = w->z;
            Vec3 *u = param_1->vfunc_4();
            d3.x = u->x;
            d3.y = u->y;
            d3.z = u->z;
            AddToVec(&c3, &d3);
            ScaleVec(&c3, 0x800);
            gModeMgr->vfunc_52(self->mUnk_558, &c3, v2);
            self->mUnk_61a = 3;
        } else if (v1 == 4) {
            Unk02007bc4A i3 = (Unk02007bc4A) self->mUnk_5f0;
            if (gPlayerStateFlags[i3].mFlags[10] == 0) {
                return;
            }
            if (v2 == 0) {
                return;
            }
            if (v2->vfunc_170(self) != 0) {
                self->vfunc_174();
            }
        }
    } else if (self->mUnk_48c == 2) {
        if ((self->mUnk_418 & 0x80000) == 0) {
            return;
        }
        if (self->mUnk_615 != 0) {
            return;
        }
        if (self->mUnk_617 != 0) {
            return;
        }
        if (self->mUnk_61a != 0) {
            return;
        }
        if (t != 32) {
            return;
        }
        if (param_1->vfunc_3() == 0) {
            return;
        }
        u8 v1 = param_1->mUnk_06;
        UnkStruct_02007bc4 *v2 = param_1->mUnk_34;
        if (v1 != 1) {
            if (v1 != 2) {
                return;
            }
        }
        {
            Unk02007bc4A i4 = (Unk02007bc4A) self->mUnk_5f0;
            if (gPlayerStateFlags[i4].mFlags[7] != 0) {
                UnkStruct_020f18c8 *g = gModeMgr;
                g->vfunc_51(self->mUnk_558, self->vfunc_130(), v2);
            }
        }
    }
}
