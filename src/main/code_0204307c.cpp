#include "main/code_0204307c.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02003260.h"
#include "main/code_0202cb30.h"
#include "main/code_02015cb4.h"
#include "main/code_02041f44.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02044934.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_020a5c54.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_02001afc.h"
#include "main/code_0206eb40.h"
#include "main/code_02026ff0.h"
#include "main/code_0203ce74.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fdf4.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0206a390.h"
#include "main/code_02007818.h"
#include "main/code_02040fe0.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02041d88.h"
#include "main/code_02042acc.h"
#include "main/code_02042e7c.h"
#include "main/code_020448bc.h"
#include "main/code_020415d8.h"
#include "main/code_0205611c.h"
#include "main/code_02007bc4.h"
#include "main/code_0204487c.h"
#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020077c8.h"
#include "main/code_02041ce8.h"
#include "fixed_vector_math.h"
#include "main/code_020411d0.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02047210.h"

s32 data_020e6958[4] = {9651, 3217, -3217, -9651};

int func_02044854(int a) {
    if (a <= -6434) {
        return 3;
    }
    if (a < 0) {
        return 2;
    }
    if (a < 6434) {
        return 1;
    }
    return 0;
}

s32 func_02044844(s32 a) {
    return data_020e6958[a & 3];
}

Vec3 func_020447c0(s32 a) {
    Vec3 c;
    s32 d;
    s32 e;

    e = data_020df688[((((((a < 0) ? -a : a) << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
    if (a >= 0) {
        d = data_020df688[(((a << 16) / 0x6488) & 0xffff) >> 4 << 1];
    } else {
        d = -data_020df688[(((-a << 16) / 0x6488) & 0xffff) >> 4 << 1];
    }
    func_020b1468(&c, -d, 0, -e);
    return c;
}

int func_02044728(int a, int b, int c) {
    s32 d;

    if (((a < 0) ? -a : a) >= 0x6488) {
        a = a % 0x6488;
    }
    if (((b < 0) ? -b : b) >= 0x6488) {
        b = b % 0x6488;
    }
    if (a < 0) {
        a += 0x6488;
    }
    if (b < 0) {
        b += 0x6488;
    }
    d = b - a;
    if (d >= 0) {
        if (d < 0x3244) {
            if (c > d) {
                c = d;
            }
        } else {
            d = 0x6488 - d;
            if (c > d) {
                c = d;
            }
            c = -c;
        }
    } else if (d > -0x3244) {
        c = -c;
        if (c < d) {
            c = d;
        }
    } else {
        d = -0x6488 - d;
        if (-c < d) {
            c = -d;
        }
    }
    return c;
}

int func_020446f0(int a, int b) {
    s64 c;
    s64 d;

    c = a;
    d = b;
    return FX_Sqrt((s32) ((c * c) >> 12) + (s32) ((d * d) >> 12));
}

static inline void func_02044678_inline(Vec3 *o) {
    if (data_020f44bc->mUnk_6f2c != 0) {
        *(Unk02040480A *) o = *(Unk02040480A *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x19ec);
    } else {
        Vec3 u;
        u.z = 0;
        u.y = 0;
        u.x = 0;
        *(Unk02040480A *) o = *(Unk02040480A *) &u;
    }
}

s32 func_02044678(Vec3 *a, s32 b) {
    Vec3 v;
    func_02044678_inline(&v);
    s32 x = v.x;
    s32 z = v.z;
    if (a->x > x - b && a->x < x + b + 0x100 && a->z > z - b && a->z < z + b + 0xc0) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_0204462c(s32 b, s32 c, Vec3 *d) {
    if (mUnk_623 != 0) {
        func_02016284((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + b * 0x1340), c, d);
    } else {
        func_02016298((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + b * 0x1340), c, d);
    }
}

void UnkStruct_020346f0::func_02044504(u32 b) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    if ((b & 0x20) != 0 && mKind == 0) {
        if (mUnk_6f4 != 0) {
            func_020438b4(mUnk_5f4);
        } else {
            func_020438e0();
        }
    } else if ((b & 0x10) != 0) {
        mUnk_4a8 &= ~0x10;
    } else if ((b & 2) != 0) {
        func_0204307c();
    } else if ((b & 4) != 0) {
        func_020430cc();
    } else if ((b & 8) != 0) {
        func_02043124();
    } else if ((b & 0x100) != 0 && mKind == 0) {
        Vec3 *p = func_02044934();
        mTargetX = p->x;
        mTargetY = p->y;
        mTargetZ = p->z;
        mUnk_653 = 1;
        mRunning = 1;
        SetState(3);
    } else if ((b & 0x400) != 0) {
        mUnk_65d = 1;
        mUnk_8c |= 1;
        mUnk_520.mUnk_33 = 1;
        func_02041f44(1);
    }
}

int UnkStruct_020346f0::func_020444f4() {
    return vfunc_4();
}

s32 UnkStruct_020346f0::func_020444cc() {
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        return 0;
    }
    return mUnk_628;
}

void UnkStruct_020346f0::func_02044264(s32 b, s32 c) {
    u8 r7;
    if (mUnk_639 != 0) {
        return;
    }
    r7 = mUnk_63d;
    if (mUnk_632 != 0) {
        mUnk_630 = 0;
        SetState(2);
    }
    if (b > 255) {
        b = 255;
    }
    mUnk_63d = b;
    if (mUnk_63d != 0) {
        mUnk_63c = 1;
    }
    switch (mState) {
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x47:
        case 0x4a:
        case 0x5a:
            break;
        default:
            switch (func_02042d08()) {
                case 0x34:
                    mUnk_66c = 0;
                    SetState(0x21);
                    break;
                case 0x35:
                    mUnk_66c = 1;
                    SetState(0x21);
                    break;
            }
    }
    Unk0203f27cB *r1 = mUnk_4b8;
    s32 r6 = r1->mUnk_1a;
    if (b > 0) {
        if (r7 < b) {
            s32 t = r1->mUnk_1c;
            if (t > 0) {
                s32 u = r1->mUnk_1e;
                s32 d = b - func_02044038();
                if (d > 0) {
                    s32 g;
                    Unk020f398c *h = data_020f398c;
                    d--;
                    if ((u32) d > 31) {
                        d = 31;
                    }
                    g = *(u8 *) (u * 32 + ((u8 *) h->mUnk_0c + d));
                    if (g > 0) {
                        t = t * g;
                        mUnk_70c += t / 100;
                    }
                }
            }
            s32 w;
            switch (c) {
                case 0:
                case 1:
                    w = 0;
                    break;
                case 2:
                    w = r6 * 50 / 100;
                    break;
                case 3:
                    w = r6 * 70 / 100;
                    break;
                default:
                    w = r6 * 100 / 100;
                    break;
            }
            mUnk_70a = w;
        }
    } else {
        mUnk_70c = 0;
        mUnk_70a = 0;
    }
    if (mUnk_5f0 != 0 && r7 < b) {
        s32 i = (mUnk_5f0 - 1) * 8;
        if (func_0206efd8((Unk0206a318C *) ((u8 *) this + 0x574 + i)) != 0) {
            Unk020346f0D *p = (Unk020346f0D *) ((u8 *) this + 0x574);
            Unk020346f0D *q = (Unk020346f0D *) ((u8 *) p + i);
            Vec3 v = *func_0206ebb0((Unk0206a318C *) q);
            Unk0206a318C o;
            func_0206e858((Unk0206b4acB *) q);
            Unk0206a318B *z = 0;
            *(Unk0206a318B **) ((u8 *) p + i) = z;
            if (z != 0) {
                *(s32 *) ((u8 *) this + i + 0x578) = z->mUnk_4c;
            } else {
                *(s32 *) ((u8 *) this + i + 0x578) = (s32) z;
            }
            func_020a5d28(data_020f4fb8, 0x201b);
            func_0203ff9c(&o, this, 0x129, &v, 0, 0, 0xffff);
        }
        mUnk_5f0--;
        if (mUnk_5f0 == 0) {
            if (vfunc_4() == 0x8c) {
                mUnk_6f0 = 1;
                func_0202cd68(this, 0x8d);
            }
        }
    }
}

void UnkStruct_020346f0::func_020441fc() {
    UnkStruct_020f44bc_2 *p;

    if (mUnk_639 != 0) {
        return;
    }
    mUnk_63d = 0;
    if (mKind == 2) {
        p = data_020f44bc->mUnk_6f2c;
        if (p != 0 && p->mUnk_19e8 != 0) {
            func_02026ff0(p->mUnk_19e8, this);
        }
    }
    mUnk_718 = 0;
    mUnk_70c = 0;
    mUnk_70a = 0;
}

void UnkStruct_020346f0::func_02044160() {
    if (mUnk_639 != 0) {
        return;
    }
    if (mUnk_63d == 0) {
        return;
    }
    switch (vfunc_4()) {
        case 8:
            if (mState == 0x5f) {
                return;
            }
            mUnk_640 = 0;
            func_0203e94c();
            func_0202cd68(this, 6);
            SetState(0x5f);
            return;
        case 0xdb:
            if (vfunc_76()->y != 0) {
                return;
            }
            mUnk_640 = 0;
            func_0203e94c();
            mUnk_6f0 = func_02044ab4(0x3c) + 0x258;
            mUnk_623 = 1;
    }
}

void UnkStruct_020346f0::func_02044148(s32 b) {
    if (mUnk_639 == 0) {
        mUnk_63f = b;
    }
}

void UnkStruct_020346f0::func_020440e4() {
    mUnk_718++;
    mUnk_71c++;
    if (mUnk_718 > mUnk_720) {
        mUnk_720 = mUnk_718;
    }
    if (func_02044044() >= 100) {
        if (mUnk_718 <= 1) {
            mUnk_728 = 1;
        } else {
            mUnk_728++;
        }
    } else {
        mUnk_728 = 0;
    }
}

int UnkStruct_020346f0::func_020440b8() {
    switch (mState) {
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
            return 0;
    }
    return 1;
}

int UnkStruct_020346f0::func_020440a4() {
    if (mState == 0x65) {
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02044090() {
    if (mState == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_02044070() {
    if ((mUnk_4a8 & 0x10) != 0) {
        return 1;
    }
    return mUnk_66a;
}

s32 UnkStruct_020346f0::func_02044064() {
    return mUnk_66a;
}

s32 UnkStruct_020346f0::func_02044060() {
    return 0;
}

int UnkStruct_020346f0::func_02044044() {
    if ((s32) mUnk_63d >= (s32) mUnk_63e) {
        return 100;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_02044038() {
    return mUnk_4b8->mUnk_1f;
}

void UnkStruct_020346f0::func_02043fbc() {
    Vec3 v;
    Vec3 *p = vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    Unk0206a318C q;
    s32 r1;
    if (IsLargeSize() != 0) {
        r1 = 0xeb;
    } else if (IsSmallSize() != 0) {
        r1 = 0xe9;
    } else {
        r1 = 0xea;
    }
    func_0206f048(&q, func_0206a390((u8 *) data_020f44bc->mUnk_6f2c + 0x19b0, r1, 0, &v, 0, 0, 0xffff, 0, 0, 6));
}

int UnkStruct_020346f0::func_02043f8c() {
    u8 r5;
    if (func_0203fdf4() != 0) {
        return 0;
    }
    r5 = mUnk_63f;
    if (func_02044044() > r5) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043e5c() {
    if ((s32) mUnk_640 > 0) {
        return;
    }
    if ((mUnk_4a8 & 0x10) != 0) {
        return;
    }
    if (mUnk_66a != 0) {
        return;
    }
    if (func_0203d5a4(this) != 0) {
        return;
    }
    switch (mState) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x13:
        case 0x16:
        case 0x18:
        case 0x22:
        case 0x23:
        case 0x25:
        case 0x27:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x34:
        case 0x35:
        case 0x38:
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
            return;
    }
    if (vfunc_4() == 0xdb) {
        if (vfunc_76()->y == 0) {
            return;
        }
    }
    mUnk_640 = 1;
}

int UnkStruct_020346f0::func_02043e38() {
    if (mUnk_5f0 != 0) {
        return 0;
    }
    if (mUnk_632 == 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043da4(Vec3 *b, s32 *c) {
    Vec3 d;
    s32 e;
    s32 f;
    if (mUnk_6a0 != 0) {
        b->x = mUnk_6a4.x;
        b->y = mUnk_6a4.y;
        b->z = mUnk_6a4.z;
        *c = mUnk_6a0;
    } else {
        e = vfunc_76()->x - func_02044934()->x;
        f = vfunc_76()->z - func_02044934()->z;
        func_020b1468(&d, -e, 0, -f);
        func_020b132c(&d);
        b->x = d.x;
        b->y = d.y;
        b->z = d.z;
        *c = 0x1000;
    }
}

int UnkStruct_020346f0::func_02043d84() {
    if (mKind == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_18 << 9;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043d44() {
    s32 r = mKind;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_19 << 9;
    } else if (r == 1) {
        return mUnk_4b8->mUnk_34->mUnk_0e << 9;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mUnk_1e << 9;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043d10() {
    if (mKind == 0) {
        return mUnk_4b8->mUnk_2c->mUnk_1a * 0x47;
    }
    if (mKind == 2) {
        return mUnk_4b8->mUnk_30->mUnk_1f * 0x47;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043cf8() {
    if (mState == 0 || mState == 0x15) {
        return 0;
    }
    return 1;
}

int UnkStruct_020346f0::func_02043cc0() {
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        return 1;
    }
    if (mUnk_665 != 0 && (mUnk_8c & 1) != 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043cb4() {
    mUnk_622 = 1;
}

void UnkStruct_020346f0::func_02043c7c() {
    mUnk_622 = 0;
    s32 b = mUnk_682;
    if (b < 240) {
        mUnk_682 = 240;
    }
    if (mMoveKind == 9) {
        SetAnimation(0);
    }
}

int UnkStruct_020346f0::func_02043c60() {
    if (vfunc_36()) {
        return func_02043c40();
    }
    return 0;
}

int UnkStruct_020346f0::func_02043c40() {
    return mUnk_70a + (mUnk_4b8->mUnk_1a + mUnk_70c);
}

int UnkStruct_020346f0::func_02043c00(Unk02003260A *b) {
    if (mKind == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        func_02040fe0(0);
        mUnk_65c = 1;
        SetState(0x4f);
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043bcc(s32 b) {
    if (mKind == 1) {
        func_020448d8(vfunc_13(), this);
        func_02042e3c(0);
        SetState(0x1f);
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043ba8() {
    if (mKind == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, 0);
    }
}

void UnkStruct_020346f0::func_02043b6c(Unk02003260A *b) {
    if (mKind != 1) {
        mUnk_65b = 0;
        func_02007830((Unk02003260G *) &mUnk_608, b);
        if (mState != 0x1e) {
            SetState(0x1e);
        }
    }
}

void UnkStruct_020346f0::func_02043b2c() {
    if (mUnk_4e8 != 0) {
        SetFacing(0);
        mHeading = func_02044844(GetFacing());
        SetAnimation(0xb);
        func_02042e7c();
        SetState(0x2a);
    }
}

void UnkStruct_020346f0::func_02043af4() {
    if (mState != 10) {
        if (mStandAttack1Desc != 0) {
            SetAnimation(8);
        }
        mUnk_640 = 0;
        SetState(10);
    }
}

void UnkStruct_020346f0::func_02043a78(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    switch (mState) {
        case 3:
        case 4:
            mUnk_669 = 1;
            mUnk_710 = 0;
            SetState(0x16);
            if (func_02040868(this, &e, &c, &d) != 0) {
                mTargetX = e.x;
                mTargetY = e.y;
                mTargetZ = e.z;
            } else {
                mTargetX = b->x;
                mTargetY = b->y;
                mTargetZ = b->z;
            }
            break;
    }
}

void UnkStruct_020346f0::func_02043a2c() {
    if (mUnk_632 != 0) {
        mUnk_632 = 0;
        func_02041d88();
        mUnk_41f = 2;
    }
    func_02042acc();
    func_0203e94c();
    mUnk_2be = 0;
    func_02042e3c(0);
    SetState(0x1f);
}

void UnkStruct_020346f0::func_020439cc() {
    UnkStruct_020346f0 *b;
    for (b = mUnk_48c->mFirst; b != 0; b = b->mUnk_490) {
        if (b != this && (b->mUnk_418 & 0x10) != 0 && b->mKind == 2) {
            if (vfunc_4() == 0x52) {
                func_0202cd68(this, 0x51);
            }
            b->mUnk_66d = 1;
        }
    }
}

int UnkStruct_020346f0::func_0204399c(Unk02003260A *b) {
    func_02007830((Unk02003260G *) &mUnk_608, b);
    mUnk_2be = 0;
    SetAnimation(5);
    SetState(0x4e);
    return 1;
}

int UnkStruct_020346f0::func_020438f4(Unk02003260A *b) {
    if (mState == 0x4c && mStep == 1) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        *(Vec3 *) &mTargetX = func_0205675c(&mUnk_2f8, vfunc_10());
        mUnk_2be = 0;
        if (mUnk_4e4 != 0) {
            SetAnimation(10);
        } else {
            SetAnimation(5);
        }
        ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(0x41);
        mStep = 2;
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_020438e0() {
    func_02043818();
    SetState(21);
}

void UnkStruct_020346f0::func_020438b4(s32 b) {
    mUnk_6f4 = 1;
    mUnk_5f4 = func_0204487c(b);
    func_02043818();
    SetState(21);
}

void UnkStruct_020346f0::func_02043890() {
    func_02043818();
    mUnk_4a8 |= 0x40;
    SetState(0x15);
}

void UnkStruct_020346f0::func_0204386c() {
    func_02043818();
    mUnk_4a8 |= 0x80;
    SetState(0x15);
}

void UnkStruct_020346f0::func_02043818() {
    func_02040fe0(0);
    func_02042e3c(0);
    func_020441fc();
    mUnk_65d = 1;
    mUnk_8c |= 1;
    mUnk_520.mUnk_33 = 1;
    mUnk_2be = 0;
    mUnk_4a8 |= 0x20;
}

static s32 data_020e6968[14] = {0, 1, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

void UnkStruct_020346f0::func_02043764(s32 b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    Vec3 *h;
    mVelocityY = 0;
    h = vfunc_76();
    c = h->x;
    d = h->y;
    e = h->z;
    b = func_0204487c(b);
    if (b >= 0) {
        f = data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        f = -data_020df688[(((-b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    c -= f;
    if (b < 0) {
        b = -b;
    }
    g = e - ((const s16 *) data_020df688)[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    mTargetX = c;
    mTargetY = d;
    mTargetZ = g;
    SetState(0x12);
}

void UnkStruct_020346f0::func_0204371c(s32 b) {
    mUnk_6f4 = 1;
    mUnk_5f4 = func_0204487c(b);
    mVelocityY = 0;
    func_02042e3c(0);
    mUnk_624 = 1;
    func_02043764(b);
}

void UnkStruct_020346f0::func_02043708() {
    mVelocityY = 0;
    SetState(0xf);
}

void UnkStruct_020346f0::func_020436d4(s32 b) {
    mVelocityY = 0;
    func_02042e3c(0);
    mUnk_624 = 1;
    func_02043764(b);
    SetState(0xf);
}

void UnkStruct_020346f0::func_020436b8(Vec3 *b) {
    func_020b144c(&mUnk_6b0, b);
    SetState(0x46);
}

void UnkStruct_020346f0::func_02043650() {
    mUnk_4a8 |= 0x200;
    func_02042e3c(0);
    mUnk_65d = 1;
    mUnk_8c |= 1;
    mUnk_520.mUnk_33 = 1;
    mUnk_418 &= ~0x10;
    mUnk_2be = 0;
    func_02040fe0(0);
    SetState(0x73);
}

void UnkStruct_020346f0::func_020435f8() {
    mUnk_4a8 &= ~0x200;
    func_02042e3c(1);
    mUnk_65d = 0;
    mUnk_8c &= ~1;
    mUnk_520.mUnk_33 = 0;
    mUnk_418 |= 0x10;
    SetState(0);
}

void UnkStruct_020346f0::func_020435ac(Vec3 *b, s32 c) {
    s32 d = b->x;
    s32 e = b->z;
    s32 f = b->y;
    mTargetHeight = f;
    mTargetX = d;
    mTargetY = 0;
    mTargetZ = e;
    mUnk_6f8 = FX_DivS32(GetTargetDistance(), c);
    SetState(0x65);
}

void UnkStruct_020346f0::func_02043574(s32 b) {
    if (b <= 13) {
        SetAnimation(data_020e6968[b]);
        mUnk_65d = 0;
        SetState(0x72);
    } else if (b == 14) {
        SetState(0x5f);
    }
}

void UnkStruct_020346f0::func_02043568() {
    SetState(8);
}

void UnkStruct_020346f0::func_0204354c() {
    if (mState != 0x6a) {
        SetState(0x6a);
    }
}

void UnkStruct_020346f0::func_02043530() {
    if (mState != 0x6b) {
        SetState(0x6b);
    }
}

void UnkStruct_020346f0::func_0204350c(s32 b) {
    if (mState != 0x6d) {
        mUnk_710 = b;
        SetState(0x6d);
    }
}

int UnkStruct_020346f0::func_020434f8() {
    if (mState != 0x6d) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_020434d4(s32 b) {
    if (mState != 0x6e) {
        mUnk_710 = b;
        SetState(0x6e);
    }
}

int UnkStruct_020346f0::func_020434c0() {
    if (mState != 0x6e) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_020434a4() {
    if (mState != 0x6f) {
        SetState(0x6f);
    }
}

int UnkStruct_020346f0::func_02043490() {
    if (mState != 0x6f) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043474() {
    if (mState != 0x70) {
        SetState(0x70);
    }
}

int UnkStruct_020346f0::func_02043460() {
    if (mState != 0x70) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043444() {
    if (mState != 0x71) {
        SetState(0x71);
    }
}

int UnkStruct_020346f0::func_02043430() {
    if (mState != 0x71) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043418() {
    if (mState == 0x4a) {
        mStep = 10;
    }
}

void UnkStruct_020346f0::func_020433fc() {
    if (mState != 0x6c) {
        SetState(0x6c);
    }
}

void UnkStruct_020346f0::func_020433dc() {
    if (mState == 0x6c) {
        SetAnimation(0);
        SetState(2);
    }
}

s32 func_02043364(s32 a) {
    switch (a) {
        case 2:
            return 0;
        case 4:
            return 1;
        case 7:
            return 2;
        case 9:
            return 3;
        case 10:
            return 4;
        case 12:
            return 6;
        case 13:
            return 7;
        case 5:
            return 11;
        case 3:
            return 12;
        case 6:
            return 13;
        case 14:
            return 15;
        case 1:
            return 14;
        case 11:
            return 5;
        case 17:
            return 16;
        case 18:
            return 17;
        default:
            return 18;
    }
}

int UnkStruct_020346f0::func_0204334c() {
    if (func_020432e0() > 100) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_020432e0() {
    s32 b;
    s32 c;
    s32 d;
    UnkStruct_020346f0 *e;
    b = vfunc_33();
    if (func_02043364(b) == 18) {
        return 100;
    }
    c = 0;
    e = mUnk_48c->mFirst;
    while (e != 0) {
        if (e != this && (e->mUnk_418 & 0x10) != 0 && e->mKind == 2) {
            d = e->func_02043270(b);
            if (d > c) {
                c = d;
            }
        }
        e = e->mUnk_490;
    }
    return c;
}

enum Unk02043270A { Unk02043270A_0 };

s32 UnkStruct_020346f0::func_02043270(s32 b) {
    s32 c = 0;
    s32 d = 100;
    s32 e = func_02043364(b);
    Unk02043270A f = (Unk02043270A) mUnk_4b8->mUnk_02;
    Unk02043270A k = (Unk02043270A) (b * 20);
    b = k;
    u8 *g = data_020f398c->mUnk_08;
    u8 h = (g + f)[b];
    if (h == 0) {
        d = 0;
    } else if ((g + b)[18] != 0) {
        d = FX_DivS32(h * d, (g + b)[18]);
    }
    if (e == 6 || e == 7 || e == 12) {
        if (mUnk_623 == 0) {
            c = d;
        }
    } else {
        c = d;
    }
    return c;
}

void UnkStruct_020346f0::func_0204321c(Unk02003260A *b) {
    Vec3 *c;
    if (mState != 0x66) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        Vec3 d;
        c = func_020077c8((Unk02003260G *) &mUnk_608);
        d = *c;
        mTargetHeight = d.y;
        mTargetX = d.x;
        mTargetY = d.y;
        mTargetZ = d.z;
        SetState(0x66);
    }
}

void UnkStruct_020346f0::func_020431d0(Unk02003260A *b, Vec3 *c) {
    if (mState != 0x67) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        mTargetX = c->x;
        mTargetY = c->y;
        mTargetZ = c->z;
        SetState(0x67);
    }
}

void UnkStruct_020346f0::func_020431a4() {
    if (mState != 0x5d) {
        func_02042e3c(0);
        func_02042acc();
        func_0203e94c();
        SetState(0x5d);
    }
}

void UnkStruct_020346f0::func_02043198(u8 b) {
    mIgnoresHomeArea = b;
}

void UnkStruct_020346f0::func_02043124() {
    s32 b;
    if ((mUnk_4a8 & 8) == 0) {
        func_020a5d28(data_020f4fb8, 0x202f);
    }
    SetAnimation(0);
    mUnk_4a8 |= 8;
    func_02005008((Unk02003260A *) this, 1);
    b = (mUnk_4b8->mUnk_38->mUnk_00 * 240) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    SetState(4);
}

void UnkStruct_020346f0::func_020430cc() {
    s32 b;
    SetAnimation(0);
    mUnk_4a8 |= 4;
    func_02004f14((Unk02003260A *) this, 1);
    b = (mUnk_4b8->mUnk_38->mUnk_09 * 300) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    SetState(4);
}

void UnkStruct_020346f0::func_0204307c() {
    s32 b;
    SetAnimation(0);
    mUnk_4a8 |= 2;
    b = (mUnk_4b8->mUnk_38->mUnk_08 * 180) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    func_02041ce8();
    SetState(0x42);
}
