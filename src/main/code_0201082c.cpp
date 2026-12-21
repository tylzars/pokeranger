#include "main/code_0201082c.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"

#pragma thumb off

void UnkStruct_02007bc4::vfunc_14c(Unk0206549c *b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f = b->mUnk_48;
    if (mUnk_615 != 0) {
        return;
    }
    if (mUnk_617 != 0) {
        return;
    }
    if (mUnk_61a != 0) {
        return;
    }
    e = d = c = 0;
    if (f & 0x100000) {
        c = 1;
    }
    if (f & 0x400000) {
        func_02010ba4(this);
        func_02004f14(this, 1);
        d = 1;
    }
    if (f & 0x80) {
        func_02010b18(this);
        func_02005008(this, 1);
        d = 1;
    }
    if (f & 0x80000) {
        e = 1;
    }
    Vec3 v;
    Vec3 w;
    Vec3 *p = vfunc_130();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    w.x = b->mUnk_00;
    w.y = b->mUnk_04;
    w.z = b->mUnk_08;
    func_020b141c(&v, &w);
    if (c != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, (mUnk_62c->mUnk_a8 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_aa << 9) / 60;
        if (mUnk_750 != 0) {
            func_0200f8f8(this, &v, (mUnk_62c->mUnk_ac << 9) / 3600);
        } else {
            func_0200f9dc(this, &v, (mUnk_62c->mUnk_ac << 9) / 3600);
        }
        func_02004ed4(this, 1);
        mUnk_610 = mUnk_62c->mUnk_a4;
        s32 g = mUnk_62c->mUnk_ae;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (d != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, (mUnk_62c->mUnk_b4 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_b6 << 9) / 60;
        if (mUnk_750 != 0) {
            func_0200f8f8(this, &v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        } else {
            func_0200f9dc(this, &v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        }
        mUnk_610 = mUnk_62c->mUnk_b0;
        s32 g = mUnk_62c->mUnk_ba;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (e != 0) {
        if (func_020b1228(&v) == 0) {
            func_020b12fc(&v, 0x199);
        }
        v.y = 0x300;
        func_0200f628(this, &v);
    }
}

void func_02010b18(UnkStruct_02007bc4 *a) {
    u16 b = func_020b2bd4(&data_020f44bc->mUnk_04, 1200) + 1200;
    if (a->mUnk_5fc < b) {
        a->mUnk_5fc = b;
    }
}

void func_02010b58(UnkStruct_02007bc4 *a) {
    a->mUnk_6e4 = func_020b2bd4(&data_020f44bc->mUnk_04, 360) + 120;
    a->mUnk_6e6 = func_020b2bd4(&data_020f44bc->mUnk_04, 3);
}

void func_02010ba4(UnkStruct_02007bc4 *a) {
    u16 b = func_020b2bd4(&data_020f44bc->mUnk_04, 360) + 600;
    if (a->mUnk_5fa < b) {
        a->mUnk_5fa = b;
    }
    func_02010b58(a);
}

void func_02010bec(UnkStruct_02007bc4 *a, Unk02003260E b) {
    u16 c = a->mUnk_5fe;
    a->mUnk_5f4 = b.mUnk_00;
    a->mUnk_5f6 = b.mUnk_02;
    a->mUnk_5f8 = b.mUnk_04;
    a->mUnk_5fa = b.mUnk_06;
    a->mUnk_5fc = b.mUnk_08;
    a->mUnk_5fe = b.mUnk_0a;
    if ((c & 1) == 0 && (a->mUnk_5fe & 1) != 0) {
        a->func_0200820c(0);
    }
}

s32 func_02010c5c(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c) {
    s32 i = 1;
    s32 j = 1;
    s32 k = 1;
    while (i < 32) {
        s32 c = func_02010cdc(a, b, i, j);
        s32 d = func_02010cdc(a, b, -i, k);
        if (c != 0) {
            return 0x1000;
        }
        if (d != 0) {
            return -0x1000;
        }
        i += 4;
    }
    return 0;
}

s32 func_02010cdc(UnkStruct_02007bc4 *a, Vec3 *b, s32 c, s32 d) {
    Vec3 v;
    v.x = b->x + (c << 9);
    v.y = b->y;
    v.z = b->z + (d << 9);
    return func_020587c8(&a->mUnk_2fc, &v);
}

s32 func_02010d18(UnkStruct_02007bc4 *a) {
    if (a->mUnk_2f8 != 0 && a->mUnk_2f8->mUnk_08 == 61 && a->mUnk_600 != 0 &&
        (a->mUnk_5f0 == 1 || ((u32) (a->mUnk_5f0 - 3) <= 3)) && func_020117bc(a) != 0) {
        func_0200ee28(a);
        return 1;
    }
    return 0;
}

s32 func_02010d84(UnkStruct_02007bc4 *a) {
    if (a->mUnk_600 != 0 && a->mUnk_5f0 != 7 && a->mUnk_5f0 != 34 && a->mUnk_5f0 != 35 && a->mUnk_5f0 != 30 &&
        a->mUnk_5f0 != 31) {
        if (a->mUnk_604 & 4) {
            return 0;
        }
        if (func_02011004(a) == 0) {
            if (a->mUnk_60d != 0) {
                func_020117f4(a);
                func_0200ff9c(a);
                return 1;
            }
            Vec3 v;
            Vec3 w;
            Vec3 *p = a->vfunc_130();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            Vec3 *q = (Vec3 *) &a->mUnk_390;
            w.x = q->x;
            w.y = q->y;
            w.z = q->z;
            func_020b141c(&v, &w);
            v.y = 0;
            if (a->mUnk_48c == 1 && (a->mUnk_604 & 0x80)) {
                if (v.z > 0) {
                    data_020f18c8->vfunc_115(a->mUnk_558);
                    func_0200fcf8(a);
                } else {
                    if (data_020f18c8->vfunc_66() != 0) {
                        return 0;
                    }
                    data_020f18c8->vfunc_115(a->mUnk_558);
                    func_0200fd50(a);
                }
                return 1;
            }
            if (v.z > 0) {
                func_020117f4(a);
                func_0200fda4(a);
            } else {
                func_020117f4(a);
                func_0200ff9c(a);
                s32 r = func_020583fc(&a->mUnk_2fc, a->vfunc_130());
                a->mUnk_508.vfunc_2(func_02010fdc(r));
            }
            return 1;
        }
    }
    return 0;
}

s32 func_02010f7c(Unk02003260A *a) {
    if (a->mUnk_64 == 0) {
        return 0;
    }
    return a->mUnk_64->vfunc_66();
}

s32 func_02010fa8() {
    return 0;
}

void func_02010fb0(Unk02003260A *a, s32 b) {
    if (a->mUnk_64 != 0) {
        a->mUnk_64->vfunc_115(b);
    }
}

void func_02010fd8() {}

s32 func_02010fdc(s32 a) {
    if (a & 1) {
        return 24;
    }
    if (a & 2) {
        return 64;
    }
    if (a & 0x200) {
        return 26;
    }
    return 0;
}

s32 func_02011004(Unk02003260A *a) {
    return (a->mUnk_604 & 0x90) == 0;
}

s32 func_02011018(UnkStruct_02007bc4 *a) {
    Vec3 v = *a->vfunc_130();
    v.z -= 0x4000;
    if ((func_02058524(&a->mUnk_2fc, &v) & 0x90) == 0) {
        if (func_020587c8(&a->mUnk_2fc, &v) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_02011080(UnkStruct_02007bc4 *a) {
    if (a->mUnk_48c != 1) {
        return 0;
    }
    if (a->mUnk_60c != 0) {
        return 0;
    }
    if (a->mUnk_600 != 0 && a->mUnk_5f0 != 40 && (a->mUnk_604 & 0x40) && func_0201194c(a) != 0) {
        func_0200fb60(a);
        return 1;
    }
    return 0;
}

s32 func_020110f0(UnkStruct_02007bc4 *a) {
    if (a->mUnk_600 != 0 && a->mUnk_5f0 != 40 && (a->mUnk_604 & 0x20)) {
        s32 b = 0x3244 - a->vfunc_138();
        if (b > 0x3244) {
            b -= ((b + 0x3244) / 0x6488) * 0x6488;
        } else if (b < -0x3244) {
            s32 c;
            if (b < 0) {
                c = -b;
            } else {
                c = b;
            }
            b += ((c + 0x3244) / 0x6488) * 0x6488;
        }
        if (b < 0) {
            b = -b;
        }
        if (b < 210 && func_020051fc(a) < -682 && func_02011fb8(a) != 0) {
            a->vfunc_134(0x3244);
            func_0200fc48(a);
            return 1;
        }
    }
    return 0;
}
