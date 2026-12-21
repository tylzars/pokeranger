#include "main/code_0200f410.h"
#include "main/code_020140c8.h"
#include "main/code_0201233c.h"
#include "main/code_02058918.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_0200a0d8.h"
#include "main/code_02004768.h"

#pragma thumb off

void func_0200f410(UnkStruct_02007bc4 *a) {
    func_0201044c(a);
    a->mUnk_5f0 = 22;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    Unk02003260A *b = a->func_02008488();
    if (b != 0) {
        if (a->mUnk_75c != 0) {
            b->vfunc_70();
        } else {
            func_02017244(&data_020f18ac->mUnk_60dc[a->mUnk_558], b);
        }
    }
    func_02011f04(a, a->vfunc_130());
}

void func_0200f4cc(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 19;
    a->mUnk_60a = 0;
    func_020127d0(a, 12);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f50c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 18;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f54c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 21;
    a->mUnk_60a = 0;
    func_020127d0(a, 15);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    a->mUnk_3d0 = a->mUnk_64c;
}

void func_0200f594(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 20;
    a->mUnk_60a = 0;
    func_020127d0(a, 14);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f5d4(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 51;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02005530(a, 0);
    func_02004ed4(a, 1);
}

void func_0200f628(UnkStruct_02007bc4 *a, Vec3 *b) {
    a->mUnk_5f0 = 50;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_620 = b->x;
    a->mUnk_624 = b->y;
    a->mUnk_628 = b->z;
    a->mUnk_61c = (a->mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(a, func_020c1b28(b->x, b->z));
    }
    func_02005530(a, 0);
    func_02004ed4(a, 1);
    a->mUnk_610 = 0;
    a->mUnk_618 = 60;
    a->mUnk_615 = 1;
    a->mUnk_616 = 1;
}

void func_0200f6fc(UnkStruct_02007bc4 *a, Vec3 *b) {
    a->mUnk_5f0 = 49;
    a->mUnk_60a = 0;
    func_020127d0(a, 5);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_620 = b->x;
    a->mUnk_624 = b->y;
    a->mUnk_628 = b->z;
    a->mUnk_61c = (a->mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(a, func_020c1b28(b->x, b->z));
    }
    func_02005530(a, 0);
    func_02004ed4(a, 1);
    a->mUnk_610 = a->mUnk_62c->mUnk_98;
    s32 c = a->mUnk_62c->mUnk_a2;
    a->mUnk_618 = c;
    if (c > 0) {
        a->mUnk_615 = 1;
    } else {
        a->mUnk_615 = 0;
    }
}

void func_0200f7e0(UnkStruct_02007bc4 *a, Vec3 *b) {
    a->mUnk_5f0 = 48;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_620 = b->x;
    a->mUnk_624 = b->y;
    a->mUnk_628 = b->z;
    a->mUnk_61c = (a->mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(b) > 0) {
        func_020140ac(a, func_020c1b28(b->x, b->z));
    }
    func_02005530(a, 0);
    a->mUnk_610 = a->mUnk_62c->mUnk_8c;
    s32 c = a->mUnk_62c->mUnk_96;
    a->mUnk_618 = c;
    if (c > 0) {
        a->mUnk_615 = 1;
    } else {
        a->mUnk_615 = 0;
    }
}

void func_0200f8b8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 47;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_616 = 1;
}

void func_0200f8f8(UnkStruct_02007bc4 *a, Vec3 *b, s32 c) {
    a->mUnk_5f0 = 23;
    a->mUnk_60a = 0;
    func_020127d0(a, 16);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_620 = b->x;
    a->mUnk_624 = b->y;
    a->mUnk_628 = b->z;
    a->mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(a, func_020c1b28(b->x, b->z));
    }
    a->mUnk_616 = 1;
}

void func_0200f984(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 23;
    a->mUnk_60a = 0;
    func_020127d0(a, 16);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_616 = 1;
    a->mUnk_620 = a->mUnk_624 = a->mUnk_628 = 0;
    a->mUnk_61c = 0;
}

void func_0200f9dc(UnkStruct_02007bc4 *a, Vec3 *b, s32 c) {
    a->mUnk_5f0 = 46;
    a->mUnk_60a = 0;
    func_020127d0(a, 5);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_620 = b->x;
    a->mUnk_624 = b->y;
    a->mUnk_628 = b->z;
    a->mUnk_61c = c;
    if (VEC_Mag(b) > 0) {
        func_020140ac(a, func_020c1b28(b->x, b->z));
    }
    func_02005530(a, 0);
    a->mUnk_616 = 1;
}

void func_0200fa74(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 46;
    a->mUnk_60a = 0;
    func_020127d0(a, 5);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_616 = 1;
    a->mUnk_620 = a->mUnk_624 = a->mUnk_628 = 0;
    a->mUnk_61c = 0;
}

void func_0200facc(UnkStruct_02007bc4 *a, u32 b) {
    a->mUnk_5f0 = 40;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    a->mUnk_730 = b;
}

void func_0200fb18(UnkStruct_02007bc4 *a, u32 b) {
    a->mUnk_5f0 = 40;
    a->mUnk_60a = 0;
    func_020127d0(a, 11);
    func_0201014c(a);
    a->mUnk_600 = 1;
    a->mUnk_730 = b;
}

void func_0200fb60(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 45;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02010514(&a->mUnk_508);
}

void func_0200fba8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 44;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
}

void func_0200fbd8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 43;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
}

void func_0200fc10(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 42;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
}

void func_0200fc48(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 41;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
}

void func_0200fc80(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 39;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 0;
}

void func_0200fcb8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 38;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200fcf8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 31;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    func_020140ac(a, 0x3244);
    func_02005530(a, 0);
}

void func_0200fd50(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 30;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    func_020140ac(a, 0);
    func_02005530(a, 0);
}

void func_0200fda4(UnkStruct_02007bc4 *a) {
    Vec3 v;
    Vec3 w;
    a->mUnk_5f0 = 35;
    a->mUnk_60a = 0;
    func_020127d0(a, 10);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    v = *a->vfunc_130();
    func_020b144c((Vec3 *) &a->mUnk_738, &v);
    a->mUnk_740 = a->mUnk_740 + 0x4000;
    w = *a->vfunc_130();
    func_020b144c((Vec3 *) &a->mUnk_744, &w);
    func_020b141c((Vec3 *) &a->mUnk_744, (Vec3 *) &a->mUnk_738);
}

// non-matching: frame, order: the three Vec3 locals at [sp, #12], [sp, #24] and [sp, #0] are at [sp, #0], [sp, #12]
// and [sp, #24]
void func_0200fe80(UnkStruct_02007bc4 *a) {
    Vec3 w;
    Vec3 x;
    a->mUnk_5f0 = 34;
    a->mUnk_60a = 0;
    func_020127d0(a, 9);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    w = *a->vfunc_130();
    func_020b144c((Vec3 *) &a->mUnk_738, &w);
    a->mUnk_740 = a->mUnk_740 - 0x4000;
    x = *a->vfunc_130();
    func_020b144c((Vec3 *) &a->mUnk_744, &x);
    func_020b141c((Vec3 *) &a->mUnk_744, (Vec3 *) &a->mUnk_738);
    Vec3 v = *a->vfunc_130();
    v.z = v.z - 0x3000;
    a->mUnk_384 = v.x;
    a->mUnk_388 = v.y;
    a->mUnk_38c = v.z;
}

void func_0200ff9c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 7;
    a->mUnk_60a = 0;
    func_020127d0(a, 8);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_0200ffd8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 6;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    a->mUnk_3d0 = a->mUnk_64c;
}

void func_0201001c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 5;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
    a->mUnk_3d0 = a->mUnk_64c;
}

void func_02010060(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 4;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_0201009c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 3;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_020100d8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 2;
    a->mUnk_60a = 0;
    func_020127d0(a, 20);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_02010114(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 1;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_0201014c(UnkStruct_02007bc4 *a) {
    a->mUnk_600 = 0;
    a->mUnk_616 = 0;
    a->mUnk_670 = a->mUnk_674 = a->mUnk_678 = 0;
    a->mUnk_702 = 0;
    a->mUnk_41f = 30;
    a->mUnk_3d0 = a->mUnk_640;
}

void func_02010184(UnkStruct_02007bc4 *a) {
    Vec3 v;
    if (a->mUnk_6e0 != 0) {
        func_020102b4(a);
    }
    if (a->mUnk_5c0 != 0) {
        a->mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
        if (a->mUnk_6e0 != 0) {
            func_02005450((Unk02005450 *) a->mUnk_6e0, (Unk02005450B **) &a->mUnk_574, 31, 1);
            func_020b1468(&v, 0x10000, 0x10000, 0x1000);
            Unk02007048 *q = (Unk02007048 *) a->mUnk_6e0;
            q->mUnk_70 = v.x;
            q->mUnk_74 = v.y;
            q->mUnk_78 = v.z;
            func_020071f8((Unk020071f8 *) a->mUnk_6e0, 0, 0, 3, 21, 30, 0);
            Unk02006dbc *p = a->mUnk_6e0;
            func_020079b0(&a->mUnk_6b8);
            a->mUnk_6b8.mUnk_00 = (s32) p;
            a->mUnk_6b8.mUnk_04 = &a->mUnk_574;
            if (a->mUnk_6b8.mUnk_00 != 0) {
                Unk02007048B *r = *(Unk02007048B **) (a->mUnk_6b8.mUnk_04 + 0x4c);
                if (r != 0) {
                    func_020070c8((Unk02007048 *) a->mUnk_6b8.mUnk_00, r);
                    a->mUnk_6b8.mUnk_0a = 19;
                    a->mUnk_6b8.mUnk_10 = -1;
                    a->mUnk_6b8.mUnk_0e = 0;
                    a->mUnk_6b8.mUnk_18 = 0;
                    func_02007960((Unk02007960 *) &a->mUnk_6b8);
                }
            }
        }
    }
}

void func_020102b4(UnkStruct_02007bc4 *a) {
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
        a->mUnk_6e0 = 0;
    }
    func_020079b0(&a->mUnk_6b8);
}

void func_020102f4(UnkStruct_02007bc4 *a, s32 b, s32 c) {
    Vec3 v;
    if (c != 0) {
        if (a->mUnk_750 != 0) {
            func_0201044c(a);
        }
        if (b != 0) {
            a->mUnk_6e0 = (Unk02006dbc *) func_02006e80((Unk02006e80 *) data_020f1888);
            if (a->mUnk_6e0 != 0) {
                Unk0200f410 *e = &data_020dc748[b];
                const void *d = e->mUnk_04;
                if (a->mUnk_760 == 0) {
                    a->mUnk_760 = new (&a->mUnk_764) Unk0206450cB;
                }
                func_02005420(a->mUnk_760, (Unk02007048 *) a->mUnk_6e0, d, (Unk020054e0B *) data_020dc784, 31,
                              (Unk02005450B **) ((u8 *) a + 0x76c), 1);
                func_020b1468(&v, 0x10000, 0x10000, 0x1000);
                Unk02007048 *q = (Unk02007048 *) a->mUnk_6e0;
                q->mUnk_70 = v.x;
                q->mUnk_74 = v.y;
                q->mUnk_78 = v.z;
                func_020071f8((Unk020071f8 *) a->mUnk_6e0, 0, 0, 3, 21, 30, 0);
                Unk02006dbc *p = a->mUnk_6e0;
                func_020079b0(&a->mUnk_6b8);
                a->mUnk_6b8.mUnk_00 = (s32) p;
                a->mUnk_6b8.mUnk_04 = (u8 *) a + 0x76c;
            }
        }
    }
    a->mUnk_750 = b;
    a->mUnk_8c |= 4;
    func_02013948(a);
}

void func_0201044c(UnkStruct_02007bc4 *a) {
    if (a->mUnk_750 != 0) {
        if (a->mUnk_760 != 0) {
            func_02064440(a->mUnk_760);
            a->mUnk_760 = 0;
        }
        if (a->mUnk_6e0 != 0) {
            func_02006dbc(data_020f1888, a->mUnk_6e0);
            a->mUnk_6e0 = 0;
        }
        func_020079b0(&a->mUnk_6b8);
        if (a->mUnk_550->mUnk_05 != 0) {
            a->mUnk_8c |= 4;
        } else {
            a->mUnk_8c &= ~4;
        }
    }
    a->mUnk_750 = 0;
    func_02013948(a);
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

void func_02010554(UnkStruct_02007bc4 *a) {}

s32 func_02010558(UnkStruct_02007bc4 *a) {
    return a->mUnk_558;
}

void UnkStruct_02012c6c::vfunc_14() {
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

s32 func_020105f4(UnkStruct_02007bc4 *a, s32 b) {
    Unk02059db8E *d;
    s32 e;
    s32 f;
    if (a->mUnk_48c == 2) {
        if (func_0200405c((UnkStruct_0200568c *) a) == 0) {
            return 0;
        }
    }
    if (((UnkStruct_0200568c *) a)->UnkStruct_0200568c::func_02003e88(b) != 0) {
        return 1;
    }
    if (a->mUnk_48c != 1 && a->mUnk_48c == 2) {
        if (a->mUnk_560 != -1) {
            d = a->mUnk_2f8->mUnk_19e4;
            if (d != 0) {
                e = func_02058a94(d, a->mUnk_560);
                f = func_02058af4(d, a->mUnk_560);
                if (e != 0) {
                    data_020f18c8->vfunc_112(b, e, a, 0);
                    return 1;
                }
                if (f != 0) {
                    data_020f18c8->vfunc_30(b, f, a);
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 UnkStruct_02012c6c::func_v70(s32 b, s32 c) {
    UnkStruct_0200568c::func_v70(b, c);
    return 1;
}

void func_02010718(UnkStruct_02007bc4 *a, s32 b) {
    func_02012c44(a);
    if (b == 3 || b == 4 || b == 1) {
        s32 c = a->mUnk_62c->mUnk_96;
        a->mUnk_618 = c;
        if (c > 0) {
            a->mUnk_615 = 1;
        } else {
            a->mUnk_615 = 0;
        }
        func_02012c44(a);
    } else if (b == 2) {
        s32 c = a->mUnk_62c->mUnk_a2;
        a->mUnk_618 = c;
        if (c > 0) {
            a->mUnk_615 = 1;
        } else {
            a->mUnk_615 = 0;
        }
        func_02012c44(a);
    }
}

void func_020107b0(UnkStruct_02007bc4 *a) {
    a->mUnk_61a = 60;
}

Vec3 func_020107c0(UnkStruct_02007bc4 *a) {
    Vec3 v;
    Vec3 w;
    func_020b1468(&v, a->mUnk_550->mUnk_0c << 9, a->mUnk_550->mUnk_0d << 9, 0);
    w.x = a->mUnk_670;
    w.y = a->mUnk_674;
    w.z = a->mUnk_678;
    func_020b1434(&v, &w);
    return v;
}

void func_02010828() {}
