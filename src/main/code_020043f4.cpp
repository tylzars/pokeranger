#include "main/code_020043f4.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02005214.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_0204fe18.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_020065d0.h"

#pragma thumb on

void UnkStruct_0200568c::func_02004718() {
    mUnk_39c = mUnk_384.x + mUnk_3a8;
    mUnk_3a0 = mUnk_384.y + mUnk_3ac;
    mUnk_3a4 = mUnk_384.z + mUnk_3b0;
}

void UnkStruct_0200568c::func_0200465c() {
    mUnk_390 = mUnk_384.x;
    mUnk_394 = mUnk_384.y;
    mUnk_398 = mUnk_384.z;
    mUnk_3b4 += mUnk_3c0;
    mUnk_3b8 += mUnk_3c4;
    mUnk_3bc += mUnk_3c8;
    mUnk_3c8 = 0;
    mUnk_3c4 = mUnk_3c8;
    mUnk_3c0 = mUnk_3c4;
    mUnk_384.x += mUnk_3b4;
    mUnk_384.y += mUnk_3b8;
    mUnk_384.z += mUnk_3bc;
}

void UnkStruct_0200568c::func_020045d4() {
    Unk02007048 *s;
    s32 a;
    u32 b;
    if ((mUnk_418 & 0x400) != 0) {
        if (func_02002290() != 3 && func_02002290() != 4 && mUnk_3f0 == 0) {
            b = mUnk_3f4;
            a = func_02005214(b, func_020024a0(), mUnk_404);
            if (a != mUnk_3f4) {
                func_02003d04((Unk02003260A *) this, a, 0);
            }
        }
        s = (Unk02007048 *) ((u8 *) this + 8);
        func_01ff8b04(s);
        func_02006c08(this);
    }
}

void UnkStruct_0200568c::func_020045c0() {
    func_0200702c((Unk02007010 *) ((u8 *) this + 8), &mUnk_384);
}

void UnkStruct_0200568c::func_0200455c() {
    if ((mUnk_418 & 0xe000) == 0) {
        func_020071f8((Unk020071f8 *) ((u8 *) this + 8), 0, 0, 3, 0, mUnk_41f, 0);
        func_02006fc8((Unk02006fc8 *) ((u8 *) this + 8), 0x7fff);
        func_02007484((Unk02007354 *) ((u8 *) this + 8), func_02002544()->z, 3);
    }
}

s32 func_0200446c(UnkStruct_0200568c *a) {
    u32 f = a->mUnk_418;
    s32 k;
    if ((f & 0x80) != 0) {
        return func_020b63a0(&data_020f1884->mUnk_94[2]);
    }
    if ((f & 0x100) != 0) {
        return func_020b63a0(&data_020f1884->mUnk_94[3]);
    }
    if ((f & 0x20) != 0) {
        k = a->func_02002294();
        if (k == 4 || k == 0) {
            return func_020b63a0(&data_020f1884->mUnk_94[1]);
        }
        if (k == 5) {
            return func_020b63a0(&data_020f1884->mUnk_94[3]);
        }
        if (k == 6) {
            return func_020b63a0(&data_020f1884->mUnk_94[3]);
        }
        if (k == 2) {
            return func_020b63a0(&data_020f1884->mUnk_94[3]);
        }
        if ((a->mUnk_418 & 0x80000) != 0) {
            return func_020b63a0(&data_020f1884->mUnk_94[3]);
        }
        return func_020b63a0(&data_020f1884->mUnk_94[0]);
    }
    if ((f & 0x40) != 0) {
        return func_020b63a0(&data_020f1884->mUnk_94[1]);
    }
    if ((f & 0x200) != 0) {
        return func_020b63a0(&data_020f1884->mUnk_94[4]);
    }
    return 0;
}

// non-matching: size, frame: the 12-byte copy of the parameter is stored at [sp, #0] and its three words are reloaded
// from the stack, where this one keeps them in r4, r3, r1; frame is 8 bytes smaller; 20 bytes smaller
s32 UnkStruct_0200568c::func_020043f4(Vec3 *a, s32 b) {
    Vec3 v;
    Vec3 p;
    Vec3 q;
    if (UnkStruct_020e421c::mUnk_00 != 0) {
        v = *a;
        if (b > 0) {
            p.x = v.x + b;
            p.y = v.y;
            p.z = v.z + b;
            q.x = v.x - b;
            q.y = v.y;
            q.z = v.z - b;
        } else {
            p.x = v.x + 0x3000;
            p.y = v.y;
            p.z = v.z + 0x3000;
            q.x = v.x - 0x3000;
            q.y = v.y;
            q.z = v.z - 0x3000;
        }
        if (func_0204fe18((Unk0204fe90 *) UnkStruct_020e421c::mUnk_00, &p, &q) == 0) {
            return 0;
        }
    }
    return 1;
}
