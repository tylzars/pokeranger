#include "main/code_020aef18.h"
#include "main/code_020af4c8.h"
#include "main/code_020ad118.h"
#include "main/code_020ac3ac.h"
#include "main/code_020ab8ac.h"
#include "main/code_020a9470.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_0200140c.h"
#include "main/code_02001af4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_020b132c.h"
#include "main/code_0206fd84.h"
#include "main/code_02096248.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206e888.h"
#include "main/code_0206a390.h"
#include "main/code_020077e0.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_02047210.h"

static s32 data_020f4fc0;
static s32 data_020f4fc4;
static char data_020ef54c[] = "standObjDesc";
static char data_020ef55c[] = "demo/pen.dat";

#pragma thumb on

void func_020af5cc(Unk020af558A *a, Unk02003260A *b, u32 c) {
    u32 i;
    s32 d;
    Unk0206a318C e;
    EffectEmitter *f;
    Unk020af558B *g;
    s32 h;
    s32 j;
    s32 k;
    if (c > 20) {
        c = 20;
    }
    func_020af558(a);
    a->mUnk_bc = c;
    a->mUnk_be = 0x10000 / c;
    SetCharacterHandle(&a->mUnk_a0, b);
    i = 0;
    a->mUnk_b8 = i;
    a->mUnk_c0 = i;
    d = 0;
    h = 0;
    j = 0;
    k = 0;
    for (; i < c; i++) {
        f = SpawnEffect(&GetCharacterHandleMap(&a->mUnk_a0)->mUnk_19b0, 0x132, 0, 0, 0, 0, 0xffff, d, d, 6);
        SetEffectHandle(&e, f);
        g = &a->mUnk_00[i];
        g->mUnk_00 = e;
        SetEffectViewCull(&g->mUnk_00_b, h);
        SetEffectAlphaMax(&g->mUnk_00_b, j);
        SetEffectViewCull(&g->mUnk_00_b, k);
    }
}

s32 func_020af59c(Unk020af558A *a) {
    s16 b = a->mUnk_bc;
    if (b == 0) {
        return 1;
    }
    if (a->mUnk_b8 >= a->mUnk_c0 + 100 + (b - 1) * 10) {
        return 1;
    }
    return 0;
}

s32 func_020af57c(Unk020af558A *a) {
    if (func_020af59c(a)) {
        return 1;
    }
    if (a->mUnk_b8 >= 60) {
        return 1;
    }
    return 0;
}

void func_020af558(Unk020af558A *a) {
    u32 i;
    Unk020af558B *b;
    for (i = 0; i < 20; i++) {
        b = &a->mUnk_00[i];
        if (IsEffectAlive(&b->mUnk_00_b)) {
            StopEffect(&b->mUnk_00);
        }
    }
}

template struct Unk020af21c<Com *>;

s32 func_020af1f8(s32 a, s32 b, s32 c) {
    s32 d = b - a;
    return a + MUL_FIXED12_ROUNDED(d, c);
}

s32 ComWait::func_v0(u32 b, Vec3 *c) {
    c->z = mUnk_08;
    if (b >= mUnk_04) {
        return 1;
    }
    return 0;
}

s32 ComDebug::func_v0(u32 b, Vec3 *c) {
    data_020f4fc0 = data_020f4fc4;
    return 1;
}

DemoPen::~DemoPen() {}

void func_020af0d0(Unk020aef18B *a) {
    Unk020aef18D *p;
    Com **v1;
    Com **e;
    InputMgr *q;
    s32 c;
    s32 d;
    s32 f;
    if (a->mUnk_ac.mUnk_00 == a->mUnk_a0.mUnk_00 + a->mUnk_a0.mUnk_04) {
        return;
    }
    data_020f4fc4 = a->mUnk_54;
    p = &a->mUnk_ac;
    for (;;) {
        v1 = a->mUnk_ac.mUnk_00;
        if ((*v1)->func_v0(a->mUnk_58++, &a->mUnk_5c) == 0) {
            break;
        }
        e = a->mUnk_a0.mUnk_00 + a->mUnk_a0.mUnk_04;
        p->mUnk_00++;
        if (a->mUnk_ac.mUnk_00 == e) {
            return;
        }
        a->mUnk_58 = 0;
    }
    a->mUnk_54++;
    c = a->mUnk_5c.z == DEMO_PEN_DOWN ? 0x4000 : 0;
    f = a->mUnk_5c.y;
    q = gInputMgr;
    q->mDemoPenInput[0] = a->mUnk_5c.x;
    q->mDemoPenInput[1] = f;
    q->mDemoPenInput[2] = c;
    SetObjPosition(&a->mUnk_00, gInputMgr->mUnk_54.mTouchX, gInputMgr->mUnk_54.mTouchY);
    d = (GetHeldKeys(&gInputMgr->mUnk_54) & 0x4000) != 0 ? 1 : 0;
    SetObjAnim(&a->mUnk_00, d);
    SetObjParked(&a->mUnk_00, a->mUnk_5c.z == DEMO_PEN_HIDDEN ? 1 : 0);
}

static inline Unk020aef18D func_020aed20_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00;
    return r;
}

static inline Unk020aef18D func_020aed14_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00 + a->mUnk_04;
    return r;
}

static inline void func_020aef80_inline(Unk020aef18D a, Unk020aef18D b) {
    for (; a.mUnk_00 != b.mUnk_00; a.mUnk_00++) {
        ::operator delete(*a.mUnk_00);
    }
}

void func_020aef80(Unk020aef18B *a, s32 b) {
    u8 e[2];
    u32 i;
    __clear(&e[0], 1);
    func_020aef80_inline(func_020aed20_inline(&a->mUnk_a0), func_020aed14_inline(&a->mUnk_a0));
    i = a->mUnk_a0.mUnk_04;
    __clear(&e[1], 1);
    a->mUnk_a0.mUnk_04 = a->mUnk_a0.mUnk_04 - i;
    Unk020aef18E g(OFFSET_PTR(u8, a, 0x68));
    a->mUnk_58 = 0;
    a->mUnk_54 = a->mUnk_58;
    a->mUnk_ac.mUnk_00 = a->mUnk_a0.mUnk_00;
    switch (b) {
        case 0:
            AddHayateDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 1:
            AddHeroineDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 10:
            AddDoctor20Demo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 11:
            AddDoctor48Demo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 21:
            AddTapDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 22:
            AddArcDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 23:
            AddHoldDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 24:
            AddTapAndLiftDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
        case 25:
            AddGlideDemo(&a->mUnk_00, &a->mUnk_a0);
            break;
    }
}

DemoPen::DemoPen() : ObjBase(0, 0) {
    Vec3 v;
    LoadDataFile(data_020ef55c);
    mUnk_50 = FindDesc(data_020ef54c);
    SetObjDesc(this, (s32) mUnk_50, 0, 1);
    SetVec(&v, 64, 64, 0x800);
    SetObjPositionVec(this, &v);
}

void func_020aef18(Vec3 *a) {
    a->x = 0;
    a->y = 0;
    a->z = 2;
}
