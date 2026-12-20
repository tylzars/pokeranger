#include "main/code_02005fe8.h"
#include "main/code_02047acc.h"
#include "code_020c1734.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_020a410c.h"
#include "main/code_020029a8.h"

#pragma thumb on

inline UnkStruct_02002760::~UnkStruct_02002760() {
    mUnk_04 = 0;
}

UnkStruct_02005fe8::~UnkStruct_02005fe8() {}

inline UnkStruct_02013910::UnkStruct_02013910() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

// non-matching: regs: the final lsls/lsrs/orrs of the second product at +0x36 use r1, r2 and r2 (stored from r2) where
// the first product uses r0, r1 and r1
void UnkStruct_020028f4::func_v2(s32 a) {
    UnkStruct_020067ac::func_v2(a);
    s64 t = (s64) mUnk_08 * 0x955 + 0x800;
    mUnk_08 = (s32) (t >> 12);
    t = (s64) mUnk_0c * 0x955 + 0x800;
    mUnk_0c = (s32) (t >> 12);
}

// non-matching: size, frame: push {r4, r5, r6, r7, lr} and sub sp, #4 where r7 holds the 0x800 pool word across the
// products; 4 bytes larger
void UnkStruct_020060c8::func_v2(s32 a) {
    UnkStruct_020067ac::func_v2(a);
    mUnk_08 = (s32) ((((s64) mUnk_08 << 12) + 0x800) >> 12);
    mUnk_0c = (s32) ((((s64) mUnk_0c << 12) + 0x800) >> 12);
    if (mUnk_5c != 0 && ((Unk02003260A *) a)->mUnk_3d0 != 0) {
        s32 t = (s32) (((s64) func_020c1734(mUnk_5c, ((Unk02003260A *) a)->mUnk_3d0) * 0xd56 + 0x800) >> 12) + 0x2aa;
        s32 q = (t << 12) / 0x1000;
        mUnk_08 = (s32) (((s64) mUnk_08 * q + 0x800) >> 12);
        mUnk_0c = (s32) (((s64) mUnk_0c * q + 0x800) >> 12);
    }
}

// non-matching: size: new (&p->mUnk_24) UnkStruct_02013910() with cmp r4, #0 / beq.n before the member constructor call
// and the stored arguments in r6 and r7 vs the call without a check and the arguments in r4 and r6
void *func_02006430(void *a, s32 b, s32 c, s32 d) {
    UnkStruct_02006098 *p = (UnkStruct_02006098 *) a;
    *(void **) p = data_020e48a8;
    p->mUnk_04 = 1;
    *(void **) p = data_020e4aa0;
    p->mUnk_08 = 0;
    p->mUnk_0c = 0;
    p->mUnk_10 = d;
    p->mUnk_14 = 0;
    new (&p->mUnk_24) UnkStruct_02013910();
    p->mUnk_44 = 0;
    p->mUnk_48.mUnk_00 = 0;
    p->mUnk_50 = 0;
    p->mUnk_51 = 0;
    p->mUnk_52 = 0;
    p->mUnk_53 = 0;
    *(void **) p = data_020e4b30;
    p->mUnk_5c = b;
    p->mUnk_60 = c;
    *(Vec3 *) &p->mUnk_18 = func_02047acc((int) data_020f44bc, p->mUnk_5c);
    return p;
}

// non-matching: regs: the byte at +0x50 is loaded through r1 where r0 is used; the two words compared at +0x5c and
// +0x60 are in r2 and r1 instead of r1 and r0; the three words loaded from the stack are loaded into r2, r1, r0 before
// the stores; the last product at +0x84 uses r1, r2 and r2
void UnkStruct_02006098::func_v2(s32 a) {
    while (1) {
        UnkStruct_020067ac::func_v2(a);
        if (mUnk_50 == 0) {
            break;
        }
        if (mUnk_5c == mUnk_60) {
            return;
        }
        mUnk_50 = 0;
        if (mUnk_60 > mUnk_5c) {
            mUnk_5c++;
        } else {
            mUnk_5c--;
        }
        *(Vec3 *) &mUnk_18 = func_02047acc((int) data_020f44bc, mUnk_5c);
    }
    mUnk_08 = (s32) (((s64) mUnk_08 * 0x955 + 0x800) >> 12);
    mUnk_0c = (s32) (((s64) mUnk_0c * 0x955 + 0x800) >> 12);
}

// non-matching: size, frame: a cmp r4, #0 / beq.n precedes the call at +0x2c; the stored arguments are held in r6, r7
// and sp instead of r4, r6 and r7; 4 bytes larger
void *func_020062f8(void *a, s32 b, s32 c, s32 d, s32 e) {
    UnkStruct_020060f8 *p = (UnkStruct_020060f8 *) a;
    *(void **) p = data_020e48a8;
    p->mUnk_04 = 1;
    *(void **) p = data_020e4aa0;
    p->mUnk_08 = 0;
    p->mUnk_0c = 0;
    p->mUnk_10 = e;
    p->mUnk_14 = 0;
    new (&p->mUnk_24) UnkStruct_02013910();
    p->mUnk_44 = 0;
    p->mUnk_48.mUnk_00 = 0;
    p->mUnk_50 = 0;
    p->mUnk_51 = 0;
    p->mUnk_52 = 0;
    p->mUnk_53 = 0;
    *(void **) p = data_020e4a70;
    p->mUnk_5c = d;
    p->mUnk_60 = b;
    p->mUnk_64 = c;
    *(Vec3 *) &p->mUnk_18 = func_02047acc((int) data_020f44bc, p->mUnk_60);
    return p;
}

// non-matching: regs, order: the byte at +0x50 is loaded through r1 where r0 is used; the two words compared at +0x60
// and +0x64 are in r2 and r1 instead of r1 and r0; the word at +0x5c is loaded into r2 instead of r0; the products use
// r1, r2 and r2 at the last store of each pair
void UnkStruct_020060f8::func_v2(s32 a) {
    s32 t;
    while (1) {
        UnkStruct_020067ac::func_v2(a);
        if (mUnk_50 == 0) {
            break;
        }
        if (mUnk_60 == mUnk_64) {
            return;
        }
        mUnk_50 = 0;
        if (mUnk_64 > mUnk_60) {
            mUnk_60++;
        } else {
            mUnk_60--;
        }
        *(Vec3 *) &mUnk_18 = func_02047acc((int) data_020f44bc, mUnk_60);
    }
    mUnk_08 = (s32) (((s64) mUnk_08 * 0x955 + 0x800) >> 12);
    mUnk_0c = (s32) (((s64) mUnk_0c * 0x955 + 0x800) >> 12);
    if (mUnk_5c != 0 && ((Unk02003260A *) a)->mUnk_3d0 != 0) {
        t = func_020c1734(mUnk_5c, ((Unk02003260A *) a)->mUnk_3d0);
        mUnk_08 = (s32) (((s64) mUnk_08 * t + 0x800) >> 12);
        mUnk_0c = (s32) (((s64) mUnk_0c * t + 0x800) >> 12);
    }
}

// non-matching: regs: the word at +0x10 is loaded into r3 and the difference into r2, where r2 and r3 are used the
// other way round
void UnkStruct_02006128::func_v2(s32 a) {
    if (mUnk_24 > 0) {
        mUnk_24--;
    } else {
        s32 b = mUnk_20;
        s32 c = mUnk_10;
        s32 d = b - c;
        if (d > 214) {
            mUnk_10 = c + 214;
        } else if (d < -214) {
            mUnk_10 = c - 214;
        } else {
            mUnk_10 = b;
        }
    }
    UnkStruct_02005fe8::func_v2(a);
    mUnk_08 = (s32) (((s64) mUnk_08 * 0xcc33 + 0x800) >> 12);
    mUnk_0c = (s32) (((s64) mUnk_0c * 0xcc33 + 0x800) >> 12);
}

s32 UnkStruct_02005fe8::func_v5() {
    return mUnk_1d;
}

s32 UnkStruct_02005fe8::func_v4() {
    return mUnk_0c;
}

s32 UnkStruct_02005fe8::func_v3() {
    return mUnk_08;
}

s32 UnkStruct_020067ac::func_v5() {
    return mUnk_50;
}

s32 UnkStruct_020067ac::func_v4() {
    return mUnk_0c;
}

s32 UnkStruct_020067ac::func_v3() {
    return mUnk_08;
}

// non-matching: size: the base destructor is called with bl instead of storing the two base vtable pointers and
// clearing the byte at +4 in place; 12 bytes smaller in both copies
UnkStruct_02006128::~UnkStruct_02006128() {}

UnkStruct_020060f8::~UnkStruct_020060f8() {}

UnkStruct_020060c8::~UnkStruct_020060c8() {}

UnkStruct_02006098::~UnkStruct_02006098() {}

UnkStruct_020028f4::~UnkStruct_020028f4() {}

// non-matching: size: the base destructor is called with bl instead of storing the two base vtable pointers and
// clearing the byte at +4 in place; 12 bytes smaller in both copies
UnkStruct_02006020::~UnkStruct_02006020() {}
