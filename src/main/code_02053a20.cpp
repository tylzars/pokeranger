#include "main/code_02053a20.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "fixed_vector_math_4.h"
#include "main/code_02007818.h"
#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b494c.h"

#pragma thumb on

UnkStruct_02053f40::UnkStruct_02053f40() {
    mUnk_60 = 0;
    mUnk_b4.mCharacter = 0;
    func_02053ea8();
}

UnkStruct_02053f40::~UnkStruct_02053f40() {}

void UnkStruct_02053f40::func_02053ea8() {
    mUnk_7c.x = 0;
    mUnk_7c.y = 0;
    mUnk_7c.z = 0;
    mUnk_88 = 0x1000;
    mUnk_a4 = 0;
    mUnk_8c = 0;
    mUnk_90 = 0;
    mUnk_94 = 0;
    mUnk_98 = 0;
    mUnk_9c = 0;
    mUnk_a0 = 0;
    Vec3 v;
    SetVec(&v, 0, 0, 0);
    Vec3 w;
    SetVec(&w, 0, 0xb50, -0xb50);
    Vec3 u;
    u.x = w.x;
    u.y = w.y;
    u.z = w.z;
    CopyVec(&mUnk_00.mUnk_1c, &u);
    mUnk_64.x = v.x;
    mUnk_64.y = v.y;
    mUnk_64.z = v.z;
    func_02053c00();
}

Unk02053e88A func_02053e88(UnkStruct_02053f40 *a) {
    Vec3 r;
    VEC_Add(&a->mUnk_64, &a->mUnk_7c, &r);
    return (Unk02053e88A &) r;
}

#pragma thumb on

static inline void func_02053dd0_inline(Vec3 *d, Vec3 p) {
    d->x = p.x;
    d->y = p.y;
    d->z = p.z;
}

Unk02053e88A func_02053dd0(UnkStruct_02053f40 *a, Map *b) {
    Vec3 v = func_02053e88(a);
    Vec3 q;
    Vec3 t;
    if (b) {
        func_02053dd0_inline(&q, b->mUnk_19ec);
        func_02053dd0_inline(&t, b->mUnk_19f8);
        AddToVec(&t, &q);
        q.x += 0x10000;
        q.z += 0xc000;
        t.x -= 0x10000;
        t.z -= 0xc000;
        if (v.x < q.x) {
            v.x = q.x;
        } else if (v.x > t.x) {
            v.x = t.x;
        }
        if (v.z < q.z) {
            v.z = q.z;
        } else if (v.z > t.z) {
            v.z = t.z;
        }
    }
    return (Unk02053e88A &) v;
}

#pragma thumb on

static inline void func_02053d2c_inline(Vec3 *a, Vec3 *b) {
    Vec3 u;
    u.x = b->x;
    u.y = b->y;
    u.z = b->z;
    CopyVec(a, &u);
}

void UnkStruct_02053f40::func_02053d2c(Map *a) {
    Vec3 w = func_02053dd0(this, a);
    w.x &= 0xfffffe00;
    w.z &= 0xfffffe00;
    s32 t = mUnk_88;
    if (t != 0x1000) {
        w.x -= t << 4;
        w.z += t * 12;
    } else {
        w.x -= 0x10000;
        w.z += 0xc7d0;
    }
    Vec3 q = w;
    q.y += 0x100000;
    q.z += 0x100000;
    SetCameraPosition(&mUnk_00, &q);
    func_02053d2c_inline(&mUnk_00.mUnk_10, &w);
}

void UnkStruct_02053f40::func_02053c00() {
    if (mUnk_60 == 0) {
        return;
    }
    s32 x;
    s32 y;
    s32 z;
    switch (mUnk_a4) {
        case 1: {
            Party *p = &gGameData->mParties[mUnk_a8];
            Vec3 *q = &p->mCameraGoal;
            x = q->x;
            y = q->y;
            z = q->z;
            break;
        }
        case 2:
            x = mUnk_a8;
            y = mUnk_ac;
            z = mUnk_b0;
            break;
        case 3: {
            Vec3 *p = (Vec3 *) mUnk_a8;
            x = p->x;
            y = p->y;
            z = p->z;
            break;
        }
        case 4:
            if (IsCharacterHandleValid(&mUnk_b4) != 0) {
                Vec3 *p = GetCharacterHandlePosition(&mUnk_b4);
                x = p->x;
                y = p->y;
                z = p->z;
            } else {
                x = mUnk_64.x;
                y = mUnk_64.y;
                z = mUnk_64.z;
            }
            break;
    }
    if (mUnk_8c < mUnk_90) {
        Vec3 a;
        a.x = x;
        a.y = y;
        a.z = z;
        mUnk_8c = mUnk_8c + 1;
        s32 t = (mUnk_8c << 12) / mUnk_90;
        Vec3 b;
        b.x = mUnk_70.x;
        b.y = mUnk_70.y;
        b.z = mUnk_70.z;
        SubtractFromVec(&a, &b);
        ScaleVec(&a, t);
        Vec3 c;
        c.x = mUnk_70.x;
        c.y = mUnk_70.y;
        c.z = mUnk_70.z;
        AddToVec(&a, &c);
        x = a.x;
        y = a.y;
        z = a.z;
    } else {
        mUnk_90 = 0;
        mUnk_8c = mUnk_90;
    }
    mUnk_64.x = x;
    mUnk_64.y = y;
    mUnk_64.z = z;
}

enum Unk02053b5cA { Unk02053b5cA_0 };

s32 UnkStruct_02053f40::func_02053b5c(Map *a) {
    if (mUnk_60 == 0) {
        return 0;
    }
    s32 b = 0x11750;
    s32 c = 0x7d0;
    Unk02053b5cA d = (Unk02053b5cA) 0;
    s32 e = 0x20000;
    s32 t = mUnk_88;
    if (t != 0x1000) {
        b = MUL_FIXED12_ROUNDED(t, 0x11750);
        c = MUL_FIXED12_ROUNDED(t, 0x7d0);
        e = MUL_FIXED12_ROUNDED(t, 0x20000);
        d = (Unk02053b5cA) 0;
    }
    mUnk_00.mUnk_40 = 2;
    mUnk_00.mUnk_30 = b;
    mUnk_00.mUnk_34 = c;
    mUnk_00.mUnk_38 = (s32) d;
    mUnk_00.mUnk_3c = e;
    func_02053d2c(a);
    return mUnk_00.func_v0();
}

void UnkStruct_02053f40::func_02053b44() {
    if (mUnk_60 != 0) {
        mUnk_00.func_v1();
    }
}

void UnkStruct_02053f40::func_02053b28(s32 a) {
    func_02053a64(gGameData->mLocalPlayerIndex, a);
}

void UnkStruct_02053f40::func_02053adc(Vec3 *a, s32 b) {
    mUnk_a4 = 2;
    mUnk_a8 = a->x;
    mUnk_ac = a->y;
    mUnk_b0 = a->z;
    mUnk_70.x = mUnk_64.x;
    mUnk_70.y = mUnk_64.y;
    mUnk_70.z = mUnk_64.z;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053aa0(s32 a, s32 b) {
    mUnk_a4 = 3;
    mUnk_a8 = a;
    mUnk_70.x = mUnk_64.x;
    mUnk_70.y = mUnk_64.y;
    mUnk_70.z = mUnk_64.z;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053a64(s32 a, s32 b) {
    mUnk_a4 = 1;
    mUnk_a8 = a;
    mUnk_70.x = mUnk_64.x;
    mUnk_70.y = mUnk_64.y;
    mUnk_70.z = mUnk_64.z;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}

void UnkStruct_02053f40::func_02053a20(Unk02003260A *a, s32 b) {
    mUnk_a4 = 4;
    SetCharacterHandle(&mUnk_b4, a);
    mUnk_70.x = mUnk_64.x;
    mUnk_70.y = mUnk_64.y;
    mUnk_70.z = mUnk_64.z;
    mUnk_8c = 0;
    mUnk_90 = b;
    if (mUnk_90 == 0) {
        func_02053c00();
    }
}
