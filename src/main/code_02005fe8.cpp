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

inline UnkStruct_02002970::UnkStruct_02002970() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

void UnkStruct_020028f4::func_v2(s32 a) {
    UnkStruct_020067ac::func_v2(a);
    s64 t = (s64) mUnk_08 * 0x955 + 0x800;
    mUnk_08 = (s32) (t >> 12);
    t = (s64) mUnk_0c * 0x955 + 0x800;
    mUnk_0c = (s32) (t >> 12);
}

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

UnkStruct_02006098::UnkStruct_02006098(s32 a, s32 b, s32 c) : UnkStruct_020067ac(0, c), mUnk_5c(a), mUnk_60(b) {
    mUnk_18 = func_02047acc((int) data_020f44bc, mUnk_5c);
}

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

UnkStruct_020060f8::UnkStruct_020060f8(s32 a, s32 b, s32 c, s32 d)
    : UnkStruct_020067ac(0, d), mUnk_5c(c), mUnk_60(a), mUnk_64(b) {
    mUnk_18 = func_02047acc((int) data_020f44bc, mUnk_60);
}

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

void UnkStruct_02006128::func_v2(s32 a) {
    if (mUnk_24 > 0) {
        mUnk_24--;
    } else {
        s32 b = mUnk_20;
        s32 d = b - mUnk_10;
        if (d > 214) {
            mUnk_10 += 214;
        } else if (d < -214) {
            mUnk_10 -= 214;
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
