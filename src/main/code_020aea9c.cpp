#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020aee8c.h"
#include "main/code_020ad118.h"
#include "main/code_020621d8.h"
#include "main/code_02096248.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_02029f5c.h"
#include "main/code_020a2fb4.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "fixed_arctangent.h"

#pragma thumb on

void func_020aee80(Unk020a9b4cA *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
}

void func_020aee7c(Unk020aef18D *a) {}

void func_020aee68(Unk020a9b4cA *a, u32 b) {
    if (b > a->mUnk_08) {
        a->func_t2(b);
    }
}

Unk020aef18D func_020aee60(const Unk020aef18D &a, s32 b) {
    return a;
}

void func_020aee58(Unk020aef18D *a, const Unk020aef18D &b) {
    a->mUnk_00 = b.mUnk_00;
}

inline Unk020aef18B::Unk020aef18B() : mUnk_54(0), mUnk_58(0), mUnk_68(0x800) {
    func_020aee80(&mUnk_a0);
    func_020aee7c(&mUnk_ac);
    func_020aee68(&mUnk_a0, 0x80);
    func_020aee58(&mUnk_ac, func_020aee60(func_020aed14(&mUnk_a0), 0));
    func_02029f5c(&mUnk_00, 1);
}

Unk020aef18C *func_020aed98(Unk020aef18C *a) {
    UnkStruct_020ad118 s;
    a->mUnk_00 = new Unk020aef18B;
    return a;
}

Unk020aef18C *func_020aed28(Unk020aef18C *a) {
    Unk020aef18B *b;
    u8 e;
    b = a->mUnk_00;
    if (b != 0) {
        func_020aecec(func_020aed20(&b->mUnk_a0), func_020aed14(&b->mUnk_a0), *(Unk020aef18G *) __clear(&e, 1));
        func_020aece0(&b->mUnk_a0);
        b->mUnk_68.HSN::HeapExpBuf::~HeapExpBuf();
        b->mUnk_00.DemoPen::~DemoPen();
        ::operator delete(b);
    }
    return a;
}

Unk020aef18D func_020aed20(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00;
    return r;
}

Unk020aef18D func_020aed14(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00 + a->mUnk_04;
    return r;
}

Unk020aef18G func_020aecec(Unk020aef18D a, Unk020aef18D b, Unk020aef18G c) {
    Com **d;
    Com **e;
    e = b.mUnk_00;
    d = a.mUnk_00;
    for (; d != e; d++) {
        ::operator delete(*d);
    }
    return c;
}

Unk020a9b4cA *func_020aece0(Unk020a9b4cA *a) {
    a->func_t0();
    return a;
}

DemoPen::~DemoPen() {}

void func_020aecc0(Unk020aef18C *a) {
    func_020af0d0(a->mUnk_00);
}

void func_020aecb4(Unk020aef18C *a, s32 b) {
    func_020aef80(a->mUnk_00, b);
}

s32 func_020aec90(Unk020aef18C *a) {
    if (a->mUnk_00->mUnk_ac.mUnk_00 == a->mUnk_00->mUnk_a0.mUnk_00 + a->mUnk_00->mUnk_a0.mUnk_04) {
        return 1;
    }
    return 0;
}

s32 ComLinear::func_v0(u32 b, Vec3 *c) {
    s32 d;
    if (b == 0) {
        mUnk_0c = c->x;
        mUnk_10 = c->y;
    } else {
        d = DivideFixed(b << 12, mUnk_04 << 12);
        c->x = func_020af1f8(mUnk_0c, mUnk_14, d);
        c->y = func_020af1f8(mUnk_10, mUnk_18, d);
    }
    c->z = mUnk_08;
    if (b >= mUnk_04) {
        return 1;
    }
    return 0;
}

s32 ComArc::func_v0(u32 b, Vec3 *c) {
    s32 d;
    s32 e;
    s64 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    if (b == 0) {
        d = TO_FIXED12(c->x - mCenterX);
        e = TO_FIXED12(c->y - mCenterY);
        mStartDistance = FROM_FIXED12(FX_Sqrt(MUL_FIXED12_ROUNDED(d, d) + MUL_FIXED12_ROUNDED(e, e)));
        mStartAngle = FX_Atan2Idx(e, d) >> 4;
    } else {
        f = DivideFixed(b << 12, mUnk_04 << 12);
        g = mStartAngle + MUL_FIXED12_ROUNDED(mInnerSweep, f);
        h = ((g << 4) & 0xffff) >> 4;
        i = gSinCosTable[h * 2 + 1];
        j = gSinCosTable[h * 2];
        c->x = mCenterX + MUL_FIXED12_ROUNDED(i, mInnerRadius);
        c->y = mCenterY + MUL_FIXED12_ROUNDED(j, mInnerRadius);
        g = mStartAngle + MUL_FIXED12_ROUNDED(mOuterSweep, f);
        h = ((g << 4) & 0xffff) >> 4;
        i = gSinCosTable[h * 2 + 1];
        j = gSinCosTable[h * 2];
        c->x += MUL_FIXED12_ROUNDED(i, mStartDistance - mInnerRadius);
        c->y += MUL_FIXED12_ROUNDED(j, mStartDistance - mInnerRadius);
    }
    c->z = mPenState;
    if (b >= mUnk_04) {
        return 1;
    }
    return 0;
}
