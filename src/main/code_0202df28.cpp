#include "main/code_0202df28.h"
#include "main/code_0203ea1c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020426a4.h"
#include "main/code_02065658.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0202c42c.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_020b1218.h"
#include "main/code_0202cb30.h"
#include "main/code_020346f0.h"
#include "main/code_0206549c.h"
#include "main/code_0202e1d0.h"

#pragma thumb on

s32 Pokemon::func_02003e88(s32 a) {
    if (Character::func_02003e88(a) != 0) {
        return 1;
    }
    switch (mUnk_4a0) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            switch (mUnk_618) {
                case 100:
                case 109:
                case 110:
                case 111:
                case 112:
                case 113:
                    break;
                case 101:
                case 102:
                case 103:
                case 104:
                case 105:
                case 106:
                case 107:
                case 108:
                default:
                    if (data_020f18c8->vfunc_76(a, (UnkStruct_020346f0 *) this) != 0) {
                        return 1;
                    }
                    break;
            }
            break;
    }
    return 0;
}

void Pokemon::func_v2(CollCommon *a) {
    Vec3 v;
    Vec3 u;
    Vec3 w;
    switch (a->mKindBits) {
        case 1:
        case 16:
        case 32:
        case 64:
            v = *a->vfunc_4();
            w = *vfunc_4();
            u = *func_020b141c(&w, &v);
            func_020b144c(&v, &u);
            if (func_020b1228(&v) == 0) {
                func_020b132c(&v);
                func_020b13b4(&v, 0x800);
                mUnk_370 = v.x;
                mUnk_374 = v.y;
                mUnk_378 = v.z;
            }
            break;
    }
}

s32 func_0202dfa0(UnkStruct_020346f0 *a) {
    s32 n;
    HitArea *p;
    s32 f;
    UnkStruct_020346f0 *z;
    s32 y;
    u8 b;
    if ((a->mUnk_2bf & 1) == 0) {
        return 0;
    }
    if (a->mUnk_639 != 0) {
        return 0;
    }
    if (a->mKind == 3) {
        return 0;
    }
    n = 0;
    z = 0;
    y = 0;
    if (&data_020f44bc->mUnk_6f2c->mUnk_798 != 0) {
        for (p = data_020f44bc->mUnk_6f2c->mUnk_798.mHead; p != 0; p = GetNextHitArea(p)) {
            if ((p->mFlags & 1) != 0) {
                f = (((IsCharacterHandleValid(&p->mOwner) != 0) ? ((UnkStruct_020346f0 *) p->mOwner.mUnk_00) : (z)) ==
                     a)
                        ? (1)
                        : (y);
                b = p->mTargetMask;
                if (f != 0 && (b & 2) != 0 || f == 0 && (b & 4) != 0) {
                    RefreshCollisionShape((CollCommon *) ((u32 *) ((u8 *) a + 0x2b8)));
                    n++;
                    if (func_01ffea60(p, (u8 *) a + 0x2c0) != 0) {
                        CallOwnerOnHit(p, (UnkStruct_02007bc4 *) a);
                        a->vfunc_83(p);
                    }
                }
            }
        }
    }
    return n;
}

void func_0202df94(UnkStruct_020346f0 *a, HitArea *b) {
    a->func_0203ea1c(b->mKindBits, (Unk020655e0 *) b);
}

void func_0202df28(UnkStruct_020346f0 *a, Unk020655e0 *b, UnkStruct_020346f0 *c) {
    if (c->vfunc_2() == 1) {
        if (GetHitEffectId(b) == 29) {
            a->func_020426a4();
            Vec3 *v = c->vfunc_76();
            a->mTargetX = v->x;
            a->mTargetY = v->y;
            a->mTargetZ = v->z;
            a->mUnk_653 = 1;
            a->mRunning = 1;
            a->SetState(3);
        }
    }
}
