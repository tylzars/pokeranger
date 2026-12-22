#include "main/code_0200db4c.h"
#include "main/code_02002398.h"
#include "main/code_0205611c.h"
#include "main/code_0204fc68.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 func_0200db4c(Unk02003260A *a, s32 b) {
    return a->vfunc_14(b) == 0;
}

void UnkStruct_02007bc4::func_0200db74() {
    if (mUnk_5fa != 0) {
        mUnk_5fa = mUnk_5fa - 1;
        if (mUnk_5fa == 0) {
            func_0200dc0c();
        } else if (mUnk_6e4 != 0) {
            mUnk_6e4 = mUnk_6e4 - 1;
        } else {
            func_02010b58();
        }
    }
    if (mUnk_5fc != 0) {
        mUnk_5fc = mUnk_5fc - 1;
        if (mUnk_5fc == 0) {
            func_0200dbf4();
        }
    }
}

void UnkStruct_02007bc4::func_0200dbf4() {
    mUnk_5fc = 0;
    func_02005008(this, 0);
}

void UnkStruct_02007bc4::func_0200dc0c() {
    mUnk_5fa = 0;
    func_02004f14(this, 0);
}

s32 func_0200dc24(Unk02003260A *a) {
    if (a->mUnk_5f0 == 9) {
        return 0;
    }
    if (a->mUnk_5f0 == 10) {
        return 0;
    }
    return ((Character *) a)->Character::func_02005668();
}

s32 UnkStruct_02007bc4::func_0200dc54(s32 b) {
    s32 r = func_02056750(&mUnk_2f8, b);
    switch (mUnk_750) {
        case 1:
        case 2:
            if (r != 0x40) {
                r = 0x51;
            }
    }
    return r;
}

void UnkStruct_02007bc4::func_0200dc84() {
    mUnk_650.z = 0;
    mUnk_650.y = mUnk_650.z;
    mUnk_650.x = mUnk_650.y;
}

s32 UnkStruct_02007bc4::func_0200dca0() {
    s32 r = mUnk_5f0;
    if (r == 0x34 || r == 0x35 || r == 0x2c || r == 0x2a || r == 0x37 || r == 0x39 || r == 0x3b || r == 0x3d ||
        (u32) (r - 13) <= 3) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_0200dd00() {
    Unk02040018F u = func_020567c4(&mUnk_2f8, vfunc_130());
    if (u.mUnk_00 < 8 || u.mUnk_04 < 8 || u.mUnk_00 > 248 || u.mUnk_04 > 184) {
        return 1;
    }
    return mUnk_612;
}

void UnkStruct_02007bc4::func_0200dd6c() {}

inline void func_0200dd70_inline(Vec3 *q, UnkStruct_02007bc4 *a) {
    Vec3 w;
    w.x = a->mUnk_7f0;
    w.y = a->mUnk_7f4;
    w.z = a->mUnk_7f8;
    func_020b141c(q, &w);
}

s32 UnkStruct_02007bc4::func_0200dd70(s32 *b) {
    if (mUnk_7fc != 0) {
        Vec3 q;
        const Vec3 &r = func_02053dd0((u8 *) data_020f18c8->vfunc_94(mUnk_558), (Unk02003260C *) mUnk_2f8);
        q = r;
        func_0200dd70_inline(&q, this);
        if (func_020b126c(&q) > 0) {
            q.y = 0;
            func_020b132c(&q);
            *b = func_020c1b28(-q.x, -q.z);
            return 1;
        }
    }
    return 0;
}

void func_0200de44(Unk0206a318C *a, UnkStruct_02007bc4 *b, s32 c, s32 d) {
    Unk02040018E *e = b->mUnk_2f8;
    Vec3 v;
    func_020b1468(&v, 0, c << 9, 1);
    func_0206f048(
        a, func_0206a390((u8 *) e + 0x19b0, func_0204fc68(e, d), (UnkStruct_020346f0 *) b, 0, 0, &v, 0xffff, 0, 0, 6));
}

void func_0200ded4(Unk02040018E *a, Vec3 *b) {}

static inline Vec3 func_0200ded8_inline(s32 c) {
    s32 d;
    if (c >= 0) {
        d = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        d = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 e;
    e.x = -d;
    e.y = 0;
    if (c < 0) {
        c = -c;
    }
    e.z = -data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return e;
}

void func_0200ded8(Unk02040018E *a, Vec3 *b, s32 c) {
    Unk0200db4cA u = func_0204fcc8(a, func_02057c68(b));
    if (u.mUnk_00 != 0 || u.mUnk_02 != 0) {
        Vec3 p = *b;
        Vec3 q;
        Vec3 v = func_0200ded8_inline(c);
        q = v;
        Unk0206a318C r;
        Unk0206a318C s;
        func_020b13b4(&q, -256);
        if (u.mUnk_00 != 0) {
            func_0206f048(&r, func_0206a390((u8 *) a + 0x19b0, u.mUnk_00, 0, &p, &q, 0, 0xffff, 0, 0, 6));
        }
        if (u.mUnk_02 != 0) {
            func_0206f048(&s, func_0206a390((u8 *) a + 0x19b0, u.mUnk_02, 0, &p, &q, 0, 0xffff, 0, 0, 6));
        }
    }
}

void UnkStruct_02007bc4::func_0200e0d8() {
    if (mUnk_610 != 0) {
        mUnk_60e = 1;
        mUnk_610 = mUnk_610 - 1;
    } else {
        mUnk_60e = 0;
    }
}

void UnkStruct_02007bc4::func_0200e108() {
    mUnk_614 = 0;
}

void UnkStruct_02007bc4::func_0200e114() {
    if (mUnk_618 != 0) {
        mUnk_615 = 1;
        if (mUnk_616 == 0) {
            mUnk_618 = mUnk_618 - 1;
        }
    } else {
        mUnk_615 = 0;
    }
    if (mUnk_61a != 0) {
        mUnk_61a = mUnk_61a - 1;
    }
}
