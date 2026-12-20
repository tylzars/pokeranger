#include "main/code_020346f0.h"
#include "main/code_02041584.h"
#include "main/code_02040d7c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_02027124.h"
#include "main/code_020355a4.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_02022808.h"

void UnkStruct_020346f0::func_0203526c(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02035630(this);
            func_020a5d28(data_020f4fb8, 0x201a);
            switch (vfunc_7()) {
                case 28:
                case 29:
                    mUnk_61c = 30;
                    mUnk_61a = 2;
                    break;
                default:
                    mUnk_62c = 4;
                    mUnk_61a = 1;
                    break;
            }
            break;
        case 1:
            p->y = p->y + 0x800;
            if (func_020403d0(this)) {
                mUnk_61a = 10;
            } else {
                mUnk_65d = func_020043d8(this) == 0 ? 1 : 0;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_02041724(this, 6);
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                mUnk_65d = 1;
                mUnk_8c = mUnk_8c | 1;
                mUnk_520.mUnk_33 = 1;
                mUnk_61a = 10;
            }
            break;
        case 10: {
            UnkStruct_020f18c8 *o = data_020f18c8;
            o->vfunc_78(vfunc_13(), this);
            mUnk_65d = 1;
            mUnk_8c = mUnk_8c | 1;
            mUnk_520.mUnk_33 = 1;
            func_02042e3c(this, 0);
            mUnk_418 &= ~0x10;
            func_0203fd6c(this, 115);
            break;
        }
    }
}

// non-matching: regs: the address of the byte and the byte value use swapped registers (r1/r2) at +0x10..+0x20
void UnkStruct_020346f0::func_02035230(Vec3 *p) {
    if ((mUnk_620 & 3) == 0) {
        u8 c = mUnk_41f;
        u8 *q = &mUnk_41f;
        if (c > 1) {
            *q = c - 1;
            func_02090bd4(&mUnk_520, c - 1);
        } else {
            func_0203e924(this);
        }
    }
}

void UnkStruct_020346f0::func_0203515c(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02041724(this, 5);
            func_02040518(this);
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
                    func_020a5d28(data_020f4fb8, 0x2053);
                }
                Vec3 v;
                Vec3 *r = vfunc_76();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = mUnk_688;
                v.z = mUnk_690;
                vfunc_74(&v);
                func_02041724(this, 11);
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                func_02041724(this, 0);
                func_0203fd6c(this, 4);
            }
            break;
    }
}

// non-matching: size: pool constant: the sub of 0x20 loads 0x20 from a pool word; an immediate is used instead, 8 bytes
// smaller
void UnkStruct_020346f0::func_02034f78(Vec3 *p) {
    Vec3 v;
    switch (mUnk_61a) {
        case 0:
            func_02041724(this, 13);
            if (func_020043d8(this)) {
                p->y = p->y + 0x600;
            } else {
                Vec3 *r = func_02044934();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.y = v.y + 0x4000;
                v.x = v.x - 0x20000;
                vfunc_74(&v);
                r = func_02044934();
                mUnk_688 = r->x;
                mUnk_68c = r->y;
                mUnk_690 = r->z;
                mUnk_6c4 = mUnk_68c;
                func_0203a5d0(this);
                mUnk_6bc = func_020414fc(this);
                func_02041624(this, func_02044854(mUnk_6bc));
                mUnk_61a = 1;
            }
            break;
        case 1:
            if (func_0203a618(this, p, 0x600)) {
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_88();
                Vec3 *r = func_02044934();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = v.x + 0x20000;
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                mUnk_6c4 = mUnk_68c + 0x4000;
                func_0203a5d0(this);
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(this, p, 0x600) || !func_020043d8(this)) {
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_91(this);
                mUnk_418 &= ~0x10;
                func_0203fd6c(this, 115);
            } else {
                v.x = vfunc_76()->x;
                v.y = vfunc_76()->y - 0x20;
                v.z = vfunc_76()->z + 1;
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_74(&v);
            }
            break;
    }
}

// non-matching: size: pool constant: the sub of 0x20 loads 0x20 from a pool word; an immediate is used instead, 8 bytes
// smaller
void UnkStruct_020346f0::func_02034de8(Vec3 *p) {
    Vec3 v;
    switch (mUnk_61a) {
        case 0:
            func_02041724(this, 13);
            mUnk_6bc = func_020414fc(this);
            func_02041624(this, func_02044854(mUnk_6bc));
            mUnk_6c4 = mUnk_68c;
            func_0203a5d0(this);
            mUnk_61a = 1;
            break;
        case 1:
            if (func_0203a618(this, p, 0x600)) {
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_89();
                Vec3 *r = func_02044934();
                v.x = r->x;
                v.y = r->y;
                v.z = r->z;
                v.x = v.x + 0x20000;
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                mUnk_6c4 = mUnk_68c + 0x4000;
                func_0203a5d0(this);
                mUnk_61a = 2;
            } else {
                v.x = vfunc_76()->x;
                v.y = vfunc_76()->y - 0x20;
                v.z = vfunc_76()->z + 1;
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_74(&v);
            }
            break;
        case 2:
            if (func_0203a618(this, p, 0x600) || !func_020043d8(this)) {
                (func_02007818(&mUnk_608) ? mUnk_608 : (UnkStruct_020346f0 *) 0)->vfunc_90(this);
                mUnk_418 &= ~0x10;
                func_0203fd6c(this, 115);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034ca0(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_0203a5d0(this);
            mUnk_6d0 = 0;
            mUnk_6d6 = 0;
            mUnk_6d3 = 0;
            mUnk_61a = 1;
        case 1: {
            Vec3 v;
            if (func_02044948(&v)) {
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                Vec3 *q = vfunc_76();
                Vec3 *r = vfunc_76();
                int t;
                if (func_020446f0(q->x - v.x, r->z - v.z) > 0) {
                    t = func_02034ac8();
                } else {
                    int a = vfunc_76()->z - v.z;
                    t = func_0204487c(func_020c1b28(vfunc_76()->x - v.x, a));
                }
                mUnk_6bc = t;
                mUnk_6dc = mUnk_6bc;
                func_0203a618(this, p, func_02041324(this));
                func_020415bc(this);
            } else {
                mUnk_61c = 0x1e0;
                mUnk_61a = 2;
            }
            break;
        }
        case 2:
            mUnk_6bc = func_02034ac8();
            mUnk_6dc = mUnk_6bc;
            func_0203a618(this, p, func_02041324(this));
            func_020415bc(this);
            if (mUnk_61c == 0) {
                func_0203fd6c(this, 2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02034bcc(Vec3 *p) {
    switch (mUnk_61a) {
        case 0: {
            func_0203a5d0(this);
            mUnk_6d0 = 0;
            mUnk_6d6 = 0;
            mUnk_6d3 = 0;
            Vec3 v;
            func_02040720(&v, this);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            mUnk_61c = 0x1e0;
            mUnk_61a = 1;
        }
        case 1:
            if (func_020411d0(this) > func_02034ab0() << 10) {
                mUnk_61c = 0x1e0;
            }
            mUnk_6bc = func_02034ac8();
            mUnk_6dc = mUnk_6bc;
            func_0203a618(this, p, func_02041324(this));
            func_020415bc(this);
            if (mUnk_61c == 0) {
                func_0203fd6c(this, 2);
            }
            break;
        case 2:
            break;
    }
}

int UnkStruct_020346f0::func_02034ac8() {
    s32 a = func_0204487c(func_020414fc(this) + 0x3ebf);
    s32 b = a < 0 ? -a : a;
    s16 s = data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    s32 c;
    if (a >= 0) {
        c = data_020df688[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        c = -data_020df688[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 v;
    func_020b1468(&v, -c, 0, -s);
    func_020b13b4(&v, func_02034ab0() << 9);
    Vec3 w;
    w.x = mUnk_688;
    w.y = mUnk_68c;
    w.z = mUnk_690;
    Vec3 *r = func_020b1434(&w, &v);
    s32 x = r->x;
    s32 y = r->y;
    s32 z = r->z;
    mUnk_688 = x;
    mUnk_68c = y;
    mUnk_690 = z;
    int t = func_020414fc(this);
    Vec3 u;
    u.x = mUnk_688;
    u.y = mUnk_68c;
    u.z = mUnk_690;
    r = func_020b141c(&u, &v);
    s32 x2 = r->x;
    s32 y2 = r->y;
    s32 z2 = r->z;
    mUnk_688 = x2;
    mUnk_68c = y2;
    mUnk_690 = z2;
    return t;
}

int UnkStruct_020346f0::func_02034ab0() {
    return vfunc_7() == 0x70 ? 0x38 : 0;
}

void UnkStruct_020346f0::func_02034a44(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            mUnk_2b6 = 1;
            func_02041724(this, 5);
            mUnk_61e = 3;
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                mUnk_61e = mUnk_61e - 1;
                if (mUnk_61e <= 0) {
                    func_02041724(this, 0);
                    func_0203fd6c(this, 2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020349d4(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02042e7c(this);
            mUnk_2b6 = 1;
            func_02041724(this, 12);
            mUnk_61e = 2;
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                mUnk_61e = mUnk_61e - 1;
                if (mUnk_61e <= 0) {
                    func_02041724(this, 0);
                    func_0203fd6c(this, 2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_020349a8(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            mUnk_2b6 = 1;
            func_02041724(this, 3);
            mUnk_61a = 1;
            break;
        case 1:
            break;
    }
}

void UnkStruct_020346f0::func_020346f0(Vec3 *p) {
    Unk0206a318C q;
    Vec3 m;
    Vec3 w;
    Vec3 o1;
    Vec3 o2;
    Vec3 o3;
    int a = func_02041324(this) * 2;
    switch (mUnk_61a) {
        case 0: {
            mUnk_2b6 = 2;
            func_02040d7c(&o1, this);
            mUnk_688 = o1.x;
            mUnk_68c = o1.y;
            mUnk_690 = o1.z;
            mUnk_653 = 1;
            mUnk_6bc = func_020414fc(this);
            func_020415bc(this);
            func_0203a5d0(this);
            mUnk_61a = 1;
            break;
        }
        case 1:
            func_0203a618(this, p, a);
            if (vfunc_76()->y > 0) {
                func_0203a99c(this, p);
            } else {
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(this, p, a)) {
                mUnk_6bc = -0x1922;
                func_020415bc(this);
                mUnk_61a = 10;
            }
            break;
        case 10: {
            int k;
            mUnk_2b6 = 1;
            func_02040d7c(&o2, this);
            s32 x = o2.x;
            func_020b1468(&m, x, vfunc_76()->y, o2.z);
            vfunc_74(&m);
            switch (mUnk_710) {
                case 0:
                case 1:
                    k = 0x19c;
                    break;
                case 2:
                    k = 0x19d;
                    break;
                case 3:
                    k = 0x19e;
                    break;
                case 4:
                    k = 0x19f;
                    break;
                case 5:
                    k = 0x1a0;
                    break;
                default:
                    k = 0x1a1;
                    break;
            }
            Vec3 *r = vfunc_76();
            w.x = r->x;
            w.y = r->y;
            w.z = r->z;
            func_0203fffc(&q, this, k, &w, 0, 0xffff);
            func_02041724(this, 3);
            mUnk_61a = 11;
            break;
        }
        case 11:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                func_02041724(this, 0);
                mUnk_61a = 20;
            }
            break;
        case 20: {
            mUnk_2b6 = 2;
            func_02040480(&o3, this, 1);
            mUnk_688 = o3.x;
            mUnk_68c = o3.y;
            mUnk_690 = o3.z;
            func_0203a5d0(this);
            mUnk_61a = 21;
            break;
        }
        case 21:
            func_0203a618(this, p, a);
            if (func_02040444(this)) {
                mUnk_61a = 22;
            }
            break;
        case 22:
            p->y = p->y + 0x800;
            func_0203a91c(this, p, a, mUnk_6bc);
            if (func_020403d0(this)) {
                if (mUnk_618 == 109) {
                    data_020f18c8->vfunc_79(0);
                    UnkStruct_020f44bc_2 *b = data_020f44bc->mUnk_6f2c;
                    if (b) {
                        if (b->mUnk_19e8) {
                            func_020273bc(b->mUnk_19e8, 0, 0, 0);
                        }
                    }
                }
                func_0203fd6c(this, 2);
            }
            break;
    }
}
