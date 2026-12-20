#include "main/code_02014158.h"
#include "main/code_0201233c.h"
#include "main/code_0200f410.h"
#include "main/code_020b20b0.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020346f0.h"
#include "main/code_02074ad4.h"
#include "main/code_020b12fc.h"
#include "main/code_02016000.h"
#include "main/code_02058000.h"
#include "main/code_020147d4.h"
#include "main/code_02012ef4.h"

#pragma thumb on

inline UnkStruct_02002760::~UnkStruct_02002760() {
    mUnk_04 = 0;
}

// non-matching: size: the D1 copy this definition emits is 0x18 bytes (Thumb) where the function at its address is 0x24
// bytes (ARM); the D0 copy matches
UnkStruct_020138ec::~UnkStruct_020138ec() {}

s32 UnkStruct_020138ec::func_v5() {
    return 0;
}

// non-matching: frame, pool, regs, order: the stack adjustment is 44 bytes where it is 52; the first four values live
// in r5, r7, r4 and the word at sp+4 where they live in r4, r6, r5 and r7, with the word at sp+4 holding the result of
// the call through offset 0x18c; the shifted fourth argument is stored to sp+4
void func_0201417c(Unk0200cd7cA *a, UnkStruct_02007bc4 *b, s32 c, s32 d) {
    Vec3 w;
    Vec3 x;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    h = d << 13;
    if (h < 0) {
        h = 0;
    }
    Vec3 v = *b->vfunc_130();
    f = b->vfunc_18c();
    if (func_020161f4(&data_020f18ac->mUnk_60dc[c], f) == 0) {
        e = 1;
    } else {
        e = 0;
    }
    func_0201625c(&data_020f18ac->mUnk_60dc[c], f, &a->mUnk_30);
    if (e != 0 || func_020587d8((u8 *) b + 0x2fc, &a->mUnk_30) == 0) {
        func_0201625c(&data_020f18ac->mUnk_60dc[b->vfunc_34()], f, &a->mUnk_30);
    }
    a->mUnk_3c = h;
    a->mUnk_2c = 0;
    a->mUnk_2d = 0;
    a->mUnk_30.y = 0;
    w.x = a->mUnk_30.x;
    w.y = a->mUnk_30.y;
    w.z = a->mUnk_30.z;
    x.x = v.x;
    x.y = v.y;
    x.z = v.z;
    func_020b141c(&w, &x);
    g = VEC_Mag(&w);
    if (a->mUnk_29 != 0) {
        if (g < 0x800) {
            a->mUnk_29 = 0;
        }
    } else if (g > 0xc00) {
        a->mUnk_29 = 1;
        a->mUnk_2b = 1;
    }
    i = func_020c1b28(-w.x, -w.z);
    c = i - b->vfunc_138();
    if (c > 0x3244) {
        c = c - 0x6488;
    } else if (c < -0x3244) {
        c = c + 0x6488;
    }
    if (a->mUnk_29 == 0) {
        a->mUnk_08 = 0;
        a->mUnk_0c = 0;
    } else {
        if (c < 0) {
            c = -c;
        }
        if (c > 0x1922) {
            func_020b12fc(&w, 0x2aa);
            a->mUnk_08 = w.x;
            a->mUnk_0c = -w.z;
        } else {
            if (a->mUnk_2d == 0) {
                g = (a->mUnk_3c + g) - h;
            }
            if (g > 0x6000) {
                func_020b12fc(&w, 0x1400);
            } else if (g > 0xc00) {
                func_020b12fc(&w, 0x1020);
            } else {
                func_020b12fc(&w, 0x955);
            }
            a->mUnk_08 = w.x;
            a->mUnk_0c = -w.z;
        }
    }
}

static inline Unk02001af4 *func_02014378_inline(UnkStruct_020138ec *a) {
    return &data_020f1878->mUnk_8c + *(u16 *) ((u8 *) data_020f18ac + a->mUnk_10 * 2 + 0x56e8);
}

// non-matching: size, frame: the stack adjustment is 36 bytes where it is 52; the two pairs of stores at sp+20/sp+24
// and sp+28/sp+32 of the values used for the two products are not emitted, so every later stack offset is 16 bytes
// lower
void UnkStruct_020138ec::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    Unk0201233cB w;
    Unk0201233cB u;
    Vec3 v;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    Unk02001af4 *t;
    s32 k;
    Unk02040018E *q;
    func_020b1468(&v, 0, 0, 0);
    b = func_02001af4(func_02014378_inline(this)) & 0x4000;
    t = func_02014378_inline(this);
    k = (func_02001af4(t) & func_02001b68(t)) != 0;
    b |= k ? 0x40 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af4(t) & func_02001b50(t)) != 0;
    b |= k ? 0x80 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af4(t) & func_02001b34(t)) != 0;
    b |= k ? 0x20 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af4(t) & func_02001b1c(t)) != 0;
    b |= k ? 0x10 : 0;
    c = func_02001af8(func_02014378_inline(this)) & 0x4000;
    t = func_02014378_inline(this);
    k = (func_02001af8(t) & func_02001b68(t)) != 0;
    c |= k ? 0x40 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af8(t) & func_02001b50(t)) != 0;
    c |= k ? 0x80 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af8(t) & func_02001b34(t)) != 0;
    c |= k ? 0x20 : 0;
    t = func_02014378_inline(this);
    k = (func_02001af8(t) & func_02001b1c(t)) != 0;
    c |= k ? 0x10 : 0;
    mUnk_18 = 0;
    if (c != 0 && (mUnk_1a != 0 || (c & 0xf0) == 0)) {
        if (mUnk_14 == 0 && (b & c) == 0) {
            if (mUnk_1b != 0) {
                mUnk_1b = 0;
                mUnk_19 = 0;
            } else {
                mUnk_19 = 1;
            }
        }
    } else {
        mUnk_1b = 0;
        mUnk_19 = 0;
        mUnk_1a = 0;
    }
    if (mUnk_19 != 0) {
        c = 0;
    }
    if ((c & 0x4000) != 0) {
        q = *(Unk02040018E **) ((u8 *) p + 0x2f8);
        if (q != 0) {
            Vec3 *r = p->vfunc_130();
            d = (r->z - q->mUnk_1a10.z - q->mUnk_19ec.z) >> 9;
            e = (r->y - q->mUnk_1a10.y - q->mUnk_19ec.y) >> 9;
            d = d - e;
            e = ((r->x - q->mUnk_1a10.x - q->mUnk_19ec.x) >> 9) + 0x80;
            u.mUnk_00 = e;
            d = d + 0x60;
            u.mUnk_04 = d;
            w.mUnk_00 = e;
            w.mUnk_04 = d;
            v.x = (data_020f1878->mUnk_1c.mUnk_02 - e) << 12;
            v.y = -(data_020f1878->mUnk_1c.mUnk_04 - d) << 12;
            mUnk_18 = 1;
        }
    } else {
        if ((c & 0x40) != 0) {
            v.y = 0x1000;
        } else if ((c & 0x80) != 0) {
            v.y = -0x1000;
        }
        if ((c & 0x10) != 0) {
            v.x = 0x1000;
        } else if ((c & 0x20) != 0) {
            v.x = -0x1000;
        }
    }
    if (v.x == 0 && v.y == 0) {
        mUnk_08 = 0;
        mUnk_0c = 0;
    } else {
        h = 0x1020;
        if (func_020147b0() != 0 && (c & 0x100) != 0) {
            h = h << 3;
        }
        func_020b12e4(&v);
        func_020b13b4(&v, h);
        mUnk_08 = v.x;
        mUnk_0c = v.y;
    }
    if (mUnk_24 != 0) {
        mUnk_24 = mUnk_24 - 1;
        if (mUnk_24 == 0) {
            mUnk_26 = 0;
            mUnk_1c = 0;
        }
    }
    if (c != 0 && (c ^ mUnk_20) != 0) {
        if (mUnk_26 == 2) {
            mUnk_1c = 1;
        } else {
            mUnk_26 = mUnk_26 + 1;
        }
        mUnk_20 = c;
        mUnk_24 = 20;
    }
    data_020f18c8->vfunc_104(c == 0);
    mUnk_14 = c;
}

s32 func_020147b0() {
    return 0;
}

Unk020147b4A *func_020147b4(Unk020147b4A *a) {
    func_020b20b0(a->mUnk_00);
    func_020b20b0(a->mUnk_04);
    data_020f1898 = 0;
    return a;
}
