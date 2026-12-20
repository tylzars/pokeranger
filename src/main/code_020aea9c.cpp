#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020aee8c.h"
#include "main/code_020ad118.h"
#include "main/code_02063534.h"
#include "main/code_02096248.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_02029f5c.h"
#include "main/code_020a2fb4.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "fixed_arctangent.h"

UnkStruct_020636ac *func_020aee8c(UnkStruct_020636ac *a, u32 b);

#pragma thumb on

void func_020aee80(Unk020a9b4cA *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
}

void func_020aee7c(Unk020aef18D *a) {}

void func_020aee68(Unk020a9b4cA *a, u32 b) {
    if (b > a->mUnk_08) {
        func_020af26c(a, b);
    }
}

Unk020aef18D func_020aee60(Unk020aef18D *a, s32 b) {
    return *a;
}

Unk020aef18D func_020aee58(Unk020aef18D *a) {
    return *a;
}

// non-matching: size, frame: a second compare of the allocation result against zero follows the first (cmp r4, #0;
// beq.n) before the call to func_020aef24; the frame is 8 bytes larger; the allocation result is in r4 and the
// parameter in r5, where the parameter is in r4 and the allocation result in r5; 8 bytes larger
Unk020aef18C *func_020aed98(Unk020aef18C *a) {
    UnkStruct_020ad118 s;
    Unk020aef18B *b;
    b = (Unk020aef18B *) func_020b2118(0xb0);
    if (b != 0) {
        new (OFFSET_PTR(UnkStruct_020aeccc, b, 0)) UnkStruct_020aeccc;
        b->mUnk_54 = 0;
        b->mUnk_58 = 0;
        func_020aef18(&b->mUnk_5c);
        func_020aee8c(OFFSET_PTR(UnkStruct_020636ac, b, 0x68), 0x800);
        func_020aee80(&b->mUnk_a0);
        func_020aee7c(&b->mUnk_ac);
        func_020aee68(&b->mUnk_a0, 0x80);
        Unk020aef18D c(func_020aed14(&b->mUnk_a0));
        Unk020aef18D d(func_020aee60(&c, 0));
        b->mUnk_ac = func_020aee58(&d);
        func_02029f5c(b, 1);
    }
    a->mUnk_00 = b;
    return a;
}

Unk020aef18C *func_020aed28(Unk020aef18C *a) {
    Unk020aef18B *b;
    u8 e;
    b = a->mUnk_00;
    if (b != 0) {
        func_020aecec(func_020aed20(&b->mUnk_a0), func_020aed14(&b->mUnk_a0), *(Unk020aef18G *) func_020d93b4(&e, 1));
        func_020aece0(&b->mUnk_a0);
        OFFSET_PTR(UnkStruct_020636ac, b, 0x68)->UnkStruct_020636ac::~UnkStruct_020636ac();
        b->UnkStruct_020aeccc::~UnkStruct_020aeccc();
        func_020b20cc(b);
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
    Unk020a9b4cB **d;
    Unk020a9b4cB **e;
    e = b.mUnk_00;
    d = a.mUnk_00;
    for (; d != e; d++) {
        func_020b20cc(*d);
    }
    return c;
}

Unk020a9b4cA *func_020aece0(Unk020a9b4cA *a) {
    func_020af21c(a);
    return a;
}

UnkStruct_020aeccc::~UnkStruct_020aeccc() {}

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

s32 UnkStruct_020ef298::func_v0(u32 b, Vec3 *c) {
    s32 d;
    if (b == 0) {
        mUnk_0c = c->x;
        mUnk_10 = c->y;
    } else {
        d = func_020c1734(b << 12, mUnk_04 << 12);
        c->x = func_020af1f8(mUnk_0c, mUnk_14, d);
        c->y = func_020af1f8(mUnk_10, mUnk_18, d);
    }
    c->z = mUnk_08;
    if (b >= mUnk_04) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020ac32c::func_v0(u32 b, Vec3 *c) {
    s32 d;
    s32 e;
    s64 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    if (b == 0) {
        d = TO_FIXED12(c->x - mUnk_0c);
        e = TO_FIXED12(c->y - mUnk_10);
        mUnk_18 = FROM_FIXED12(FX_Sqrt(MUL_FIXED12_ROUNDED(d, d) + MUL_FIXED12_ROUNDED(e, e)));
        mUnk_1c = FX_Atan2Idx(e, d) >> 4;
    } else {
        f = func_020c1734(b << 12, mUnk_04 << 12);
        g = mUnk_1c + MUL_FIXED12_ROUNDED(mUnk_20, f);
        h = ((g << 4) & 0xffff) >> 4;
        i = data_020df688[h * 2 + 1];
        j = data_020df688[h * 2];
        c->x = mUnk_0c + MUL_FIXED12_ROUNDED(i, mUnk_14);
        c->y = mUnk_10 + MUL_FIXED12_ROUNDED(j, mUnk_14);
        g = mUnk_1c + MUL_FIXED12_ROUNDED(mUnk_24, f);
        h = ((g << 4) & 0xffff) >> 4;
        i = data_020df688[h * 2 + 1];
        j = data_020df688[h * 2];
        c->x += MUL_FIXED12_ROUNDED(i, mUnk_18 - mUnk_14);
        c->y += MUL_FIXED12_ROUNDED(j, mUnk_18 - mUnk_14);
    }
    c->z = mUnk_08;
    if (b >= mUnk_04) {
        return 1;
    }
    return 0;
}
