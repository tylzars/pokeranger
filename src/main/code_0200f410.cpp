#include "main/code_0200f410.h"
#include "main/code_020140c8.h"
#include "main/code_0201233c.h"
#include "main/code_02058918.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_0200a0d8.h"
#include "main/code_02004768.h"

#pragma thumb off

void UnkStruct_02007bc4::func_0200f410() {
    func_0201044c();
    mUnk_5f0 = 22;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    Unk02003260A *b = func_02008488();
    if (b != 0) {
        if (mUnk_75c != 0) {
            b->vfunc_70();
        } else {
            func_02017244(&data_020f18ac->mUnk_60dc[mUnk_558], b);
        }
    }
    func_02011f04(vfunc_130());
}

void UnkStruct_02007bc4::func_0200f4cc() {
    mUnk_5f0 = 19;
    mUnk_60a = 0;
    func_020127d0(12);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f50c() {
    mUnk_5f0 = 18;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f54c() {
    mUnk_5f0 = 21;
    mUnk_60a = 0;
    func_020127d0(15);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_0200f594() {
    mUnk_5f0 = 20;
    mUnk_60a = 0;
    func_020127d0(14);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f5d4() {
    mUnk_5f0 = 51;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
    func_02004ed4(1);
}

void UnkStruct_02007bc4::func_0200f628(Vec3 *b) {
    mUnk_5f0 = 50;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = 0;
    mUnk_618 = 60;
    mUnk_615 = 1;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f6fc(Vec3 *b) {
    mUnk_5f0 = 49;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = mUnk_62c->mUnk_98;
    s32 c = mUnk_62c->mUnk_a2;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::func_0200f7e0(Vec3 *b) {
    mUnk_5f0 = 48;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    mUnk_610 = mUnk_62c->mUnk_8c;
    s32 c = mUnk_62c->mUnk_96;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::func_0200f8b8() {
    mUnk_5f0 = 47;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f8f8(Vec3 *b, s32 c) {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    func_020127d0(16);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200f984() {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    func_020127d0(16);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::func_0200f9dc(Vec3 *b, s32 c) {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_620 = b->x;
    mUnk_624 = b->y;
    mUnk_628 = b->z;
    mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(this, func_020c1b28(b->x, b->z));
    }
    func_02005530(this, 0);
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::func_0200fa74() {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::func_0200facc(u32 b) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_730 = b;
}

void UnkStruct_02007bc4::func_0200fb18(u32 b) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    func_020127d0(11);
    func_0201014c();
    mUnk_600 = 1;
    mUnk_730 = b;
}

void UnkStruct_02007bc4::func_0200fb60() {
    mUnk_5f0 = 45;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    func_02010514(&mUnk_508);
}

void UnkStruct_02007bc4::func_0200fba8() {
    mUnk_5f0 = 44;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
}

void UnkStruct_02007bc4::func_0200fbd8() {
    mUnk_5f0 = 43;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fc10() {
    mUnk_5f0 = 42;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fc48() {
    mUnk_5f0 = 41;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fc80() {
    mUnk_5f0 = 39;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::func_0200fcb8() {
    mUnk_5f0 = 38;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200fcf8() {
    mUnk_5f0 = 31;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    func_020140ac(this, 0x3244);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200fd50() {
    mUnk_5f0 = 30;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    func_020140ac(this, 0);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200fda4() {
    Vec3 v;
    Vec3 w;
    mUnk_5f0 = 35;
    mUnk_60a = 0;
    func_020127d0(10);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    v = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_738, &v);
    mUnk_740 = mUnk_740 + 0x4000;
    w = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_744, &w);
    func_020b141c((Vec3 *) &mUnk_744, (Vec3 *) &mUnk_738);
}

struct Unk0200fe80A {
    Vec3 m;
};

void UnkStruct_02007bc4::func_0200fe80() {
    Unk0200fe80A v;
    Vec3 w;
    Vec3 x;
    mUnk_5f0 = 34;
    mUnk_60a = 0;
    func_020127d0(9);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    w = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_738, &w);
    mUnk_740 = mUnk_740 - 0x4000;
    x = *vfunc_130();
    func_020b144c((Vec3 *) &mUnk_744, &x);
    func_020b141c((Vec3 *) &mUnk_744, (Vec3 *) &mUnk_738);
    v = *(Unk0200fe80A *) vfunc_130();
    v.m.z = v.m.z - 0x3000;
    mUnk_384 = v.m.x;
    mUnk_388 = v.m.y;
    mUnk_38c = v.m.z;
}

void UnkStruct_02007bc4::func_0200ff9c() {
    mUnk_5f0 = 7;
    mUnk_60a = 0;
    func_020127d0(8);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200ffd8() {
    mUnk_5f0 = 6;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_0201001c() {
    mUnk_5f0 = 5;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::func_02010060() {
    mUnk_5f0 = 4;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0201009c() {
    mUnk_5f0 = 3;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_020100d8() {
    mUnk_5f0 = 2;
    mUnk_60a = 0;
    func_020127d0(20);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_02010114() {
    mUnk_5f0 = 1;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0201014c() {
    mUnk_600 = 0;
    mUnk_616 = 0;
    mUnk_670 = mUnk_674 = mUnk_678 = 0;
    mUnk_702 = 0;
    mUnk_41f = 30;
    mUnk_3d0 = mUnk_640;
}

void UnkStruct_02007bc4::func_02010184() {
    Vec3 v;
    if (mUnk_6e0 != 0) {
        func_020102b4();
    }
    if (mUnk_5c0 != 0) {
        mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
        if (mUnk_6e0 != 0) {
            func_02005450((Unk02005450 *) mUnk_6e0, (Unk02005450B **) &mUnk_574, 31, 1);
            func_020b1468(&v, 0x10000, 0x10000, 0x1000);
            Billboard *q = (Billboard *) mUnk_6e0;
            q->mUnk_70 = v.x;
            q->mUnk_74 = v.y;
            q->mUnk_78 = v.z;
            func_020071f8((Unk020071f8 *) mUnk_6e0, 0, 0, 3, 21, 30, 0);
            Unk02006dbc *p = mUnk_6e0;
            func_020079b0(&mUnk_6b8);
            mUnk_6b8.mUnk_00 = (s32) p;
            mUnk_6b8.mUnk_04 = &mUnk_574;
            if (mUnk_6b8.mUnk_00 != 0) {
                Unk02007048B *r = *(Unk02007048B **) (mUnk_6b8.mUnk_04 + 0x4c);
                if (r != 0) {
                    func_020070c8((Billboard *) mUnk_6b8.mUnk_00, r);
                    mUnk_6b8.mUnk_0a = 19;
                    mUnk_6b8.mUnk_10 = -1;
                    mUnk_6b8.mUnk_0e = 0;
                    mUnk_6b8.mUnk_18 = 0;
                    func_02007960((Unk02007960 *) &mUnk_6b8);
                }
            }
        }
    }
}

void UnkStruct_02007bc4::func_020102b4() {
    if (mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, mUnk_6e0);
        mUnk_6e0 = 0;
    }
    func_020079b0(&mUnk_6b8);
}

void UnkStruct_02007bc4::func_020102f4(s32 b, s32 c) {
    Vec3 v;
    if (c != 0) {
        if (mUnk_750 != 0) {
            func_0201044c();
        }
        if (b != 0) {
            mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
            if (mUnk_6e0 != 0) {
                Unk0200f410 *e = &data_020dc748[b];
                const void *d = e->mUnk_04;
                if (mUnk_760 == 0) {
                    mUnk_760 = new (&mUnk_764) Unk0206450cB;
                }
                func_02005420(mUnk_760, (Billboard *) mUnk_6e0, d, (Unk020054e0B *) data_020dc784, 31,
                              (Unk02005450B **) ((u8 *) this + 0x76c), 1);
                func_020b1468(&v, 0x10000, 0x10000, 0x1000);
                Billboard *q = (Billboard *) mUnk_6e0;
                q->mUnk_70 = v.x;
                q->mUnk_74 = v.y;
                q->mUnk_78 = v.z;
                func_020071f8((Unk020071f8 *) mUnk_6e0, 0, 0, 3, 21, 30, 0);
                Unk02006dbc *p = mUnk_6e0;
                func_020079b0(&mUnk_6b8);
                mUnk_6b8.mUnk_00 = (s32) p;
                mUnk_6b8.mUnk_04 = (u8 *) this + 0x76c;
            }
        }
    }
    mUnk_750 = b;
    mUnk_8c |= 4;
    func_02013948();
}

void UnkStruct_02007bc4::func_0201044c() {
    if (mUnk_750 != 0) {
        if (mUnk_760 != 0) {
            func_02064440(mUnk_760);
            mUnk_760 = 0;
        }
        if (mUnk_6e0 != 0) {
            func_02006dbc(data_020f1888, mUnk_6e0);
            mUnk_6e0 = 0;
        }
        func_020079b0(&mUnk_6b8);
        if (mUnk_550->mUnk_05 != 0) {
            mUnk_8c |= 4;
        } else {
            mUnk_8c &= ~4;
        }
    }
    mUnk_750 = 0;
    func_02013948();
}

void func_020104e4(Unk02003260I *a) {
    a->vfunc_2(11);
    (a + 1)->vfunc_4(0);
}

void func_02010514(Unk02003260I *a) {
    (a + 1)->vfunc_2(46);
}

void func_02010534(Unk02003260I *a) {
    a->vfunc_2(47);
}

void UnkStruct_02007bc4::func_02010554() {}

s32 UnkStruct_02007bc4::func_02010558() {
    return mUnk_558;
}

void Player::vfunc_14() {
    UnkStruct_02007bc4 *a = (UnkStruct_02007bc4 *) this;
    if (a->mUnk_2f8 != 0) {
        Unk02040018F q = func_020567c4(&a->mUnk_2f8, a->vfunc_130());
        s32 x = q.mUnk_00;
        s32 y = q.mUnk_04;
        if (a->mUnk_48c == 1) {
            a->mUnk_35c = x;
            a->mUnk_360 = *(s32 *) &q.mUnk_04 - 20;
        } else {
            s32 t = a->mUnk_550->mUnk_09;
            a->mUnk_35c = x;
            a->mUnk_360 = y - t;
        }
        a->mUnk_364 = a->vfunc_130()->z;
    }
}

s32 UnkStruct_02007bc4::func_020105f4(s32 b) {
    Unk02059db8E *d;
    s32 e;
    s32 f;
    if (mUnk_48c == 2) {
        if (func_0200405c((Character *) this) == 0) {
            return 0;
        }
    }
    if (((Character *) this)->Character::func_02003e88(b) != 0) {
        return 1;
    }
    if (mUnk_48c != 1 && mUnk_48c == 2) {
        if (mUnk_560 != -1) {
            d = mUnk_2f8->mUnk_19e4;
            if (d != 0) {
                e = func_02058a94(d, mUnk_560);
                f = func_02058af4(d, mUnk_560);
                if (e != 0) {
                    data_020f18c8->vfunc_112(b, e, this, 0);
                    return 1;
                }
                if (f != 0) {
                    data_020f18c8->vfunc_30(b, f, this);
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 Player::func_v70(s32 b, s32 c) {
    Character::func_v70(b, c);
    return 1;
}

void UnkStruct_02007bc4::func_02010718(s32 b) {
    func_02012c44(this);
    if (b == 3 || b == 4 || b == 1) {
        s32 c = mUnk_62c->mUnk_96;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    } else if (b == 2) {
        s32 c = mUnk_62c->mUnk_a2;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    }
}

void UnkStruct_02007bc4::func_020107b0() {
    mUnk_61a = 60;
}

Vec3 UnkStruct_02007bc4::func_020107c0() {
    Vec3 v;
    Vec3 w;
    func_020b1468(&v, mUnk_550->mUnk_0c << 9, mUnk_550->mUnk_0d << 9, 0);
    w.x = mUnk_670;
    w.y = mUnk_674;
    w.z = mUnk_678;
    func_020b1434(&v, &w);
    return v;
}

void func_02010828() {}
