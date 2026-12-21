#include "main/code_02007bc4.h"
#include "main/code_020140c8.h"
#include "main/code_0200f410.h"
#include "main/code_0201082c.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "main/code_0202d20c.h"
#include "main/code_0200db4c.h"
#include "main/code_02007818.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020029a8.h"
#include "main/code_02002e00.h"
#include "main/code_02017af0.h"
#include "main/code_02017b34.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"
#include "main/code_02013eb4.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_02008878() {
    mUnk_65c = 0;
    func_0200dc84(this);
    func_0200ebf4(this);
    return 1;
}

s32 UnkStruct_02007bc4::func_02008744(Vec3 *param_1) {
    mUnk_65c = 0;
    func_0200dc84(this);
    Vec3 a;
    a.x = param_1->x;
    a.y = param_1->y;
    a.z = param_1->z;
    Vec3 b;
    Vec3 *w = vfunc_130();
    b.x = w->x;
    b.y = w->y;
    b.z = w->z;
    func_020b141c(&a, &b);
    a.y = 0;
    s32 m = VEC_Mag(&a);
    s32 q = (mUnk_62c->mUnk_be << 9) / 3600;
    s64 r = (s64) (m << 1) * q;
    mUnk_664 = FX_Sqrt((s32) (r + 0x800 >> 12));
    mUnk_724 = param_1->x;
    mUnk_728 = param_1->y;
    mUnk_72c = param_1->z;
    mUnk_708 = mUnk_664;
    Unk02003260L *l = mUnk_62c;
    s32 c = (l->mUnk_be << 9) / 3600 * 2;
    s32 d = (l->mUnk_c4 << 9) / 3600;
    if (d >= c) {
        mUnk_70c = c;
    } else {
        mUnk_70c = d;
    }
    mUnk_710 = 0;
    func_02004ed4(this, 1);
    func_0200eb30(this, param_1);
    return 1;
}

s32 UnkStruct_02007bc4::func_02008618(Unk02003260A *param_1) {
    s32 k;
    s32 v = param_1->vfunc_10();
    if (v == 56) {
        k = 1;
    } else if (v == 57) {
        k = 2;
    } else if (v == 90) {
        k = 3;
    } else {
        k = 0;
    }
    func_02007830(&mUnk_754, param_1);
    if (k != 3) {
        Vec3 t = *vfunc_130();
        t.z -= 0x200;
        func_02002af4(data_020f1884, param_1, &t);
        param_1->mUnk_2fc = 1;
        param_1->mUnk_2bf &= ~0x20;
    }
    mUnk_65c = 0;
    func_0200dc84(this);
    s32 q;
    if (mUnk_6a8 > 0) {
        q = 0x25b3;
    } else {
        q = -0x25b3;
    }
    if (k != 3) {
        func_0200f50c(this);
    } else {
        func_0200f3a0(this);
    }
    func_020102f4(this, k, 1);
    func_020140ac(this, q);
    func_02014094(this, q);
    return 1;
}

// non-matching: size, frame: 8 bytes smaller, the entry address folds the 0x24 offset into the add with 0x60dc, not
// kept as the load and store offset
Unk02003260A *UnkStruct_02007bc4::func_02008488() {
    Unk02003260A *a;
    if (func_02007818(&mUnk_754) != 0) {
        a = mUnk_754.mUnk_00;
    } else {
        a = 0;
    }
    if (a) {
        s32 i = func_02017af0(&data_020f18ac->mUnk_60dc[mUnk_558], a);
        if (data_020f18ac->mUnk_60dc[mUnk_558].mUnk_24[i].mUnk_00 == 1) {
            data_020f18ac->mUnk_60dc[mUnk_558].mUnk_24[i].mUnk_34.mUnk_30 = 0;
        }
        a->vfunc_d0();
        a->vfunc_128(vfunc_130());
    } else {
        Unk02040018S q;
        if (mUnk_750 == 1) {
            q.mUnk_00 = 56;
        } else if (mUnk_750 == 2) {
            q.mUnk_00 = 57;
        }
        q.mUnk_04 = 0;
        q.mUnk_08 = 0;
        q.mUnk_0c = *vfunc_130();
        q.mUnk_0c.z += 0x200;
        q.mUnk_18 = 0;
        q.mUnk_24 = 0;
        q.mUnk_26 = -1;
        q.mUnk_28 = 0;
        q.mUnk_2c = 0;
        a = func_020038b0(data_020f1884);
        if (a) {
            a = func_0202d20c(a, &q, mUnk_2f8);
        }
        func_02002e00(data_020f1884, a);
    }
    return a;
}

static inline s32 func_02008364_inline(Unk02017a30B *e) {
    if (e->mUnk_00 == 1) {
        if (e->mUnk_34.mUnk_30 != 0) {
            return 1;
        }
    }
    return 0;
}

// non-matching: size, frame: 8 bytes smaller, pushes r4-r8 not r4-fp, the entry address folds the 0x24 offset into the
// pool add, not kept as the load offset
s32 UnkStruct_02007bc4::func_02008364(Vec3 *param_1, s32 param_2, s32 param_3) {
    mUnk_75c = param_3;
    func_02007830(&mUnk_754, 0);
    if (mUnk_48c == 1) {
        s32 v1 = data_020f18ac->mUnk_60dc[mUnk_558].mUnk_20;
        s32 i;
        for (i = 0; i < v1; i++) {
            if (func_02008364_inline(&data_020f18ac->mUnk_60dc[mUnk_558].mUnk_24[i])) {
                func_02007830(&mUnk_754, func_02017b74(&data_020f18ac->mUnk_60dc[mUnk_558], i));
                break;
            }
        }
    }
    if (param_2) {
        if (mUnk_750 == 3) {
            func_0200f29c(this, param_1);
        } else {
            func_0200f410(this);
        }
    } else {
        func_02008488();
        func_0201044c(this);
        func_02010114(this);
    }
    return 1;
}

void UnkStruct_02007bc4::func_02008308(s32 param_1) {
    enum Unk02008308A { Unk02008308A_0 };
    Unk02008308A v = (Unk02008308A) mUnk_5f0;
    if (data_020dcd63[v].mUnk_00 != 0) {
        if (param_1) {
            vfunc_3c(10);
        } else {
            vfunc_3c(9);
        }
    }
}

void UnkStruct_02007bc4::func_020082d4() {
    if ((u32) (mUnk_5f0 - 9) > 1) {
        return;
    }
    func_020102b4(this);
    mUnk_2b7 &= ~1;
    func_02010114(this);
}

void UnkStruct_02007bc4::func_02008298(s32 param_1) {
    if (param_1) {
        vfunc_3c(2);
    } else {
        vfunc_3c(1);
    }
}

s32 UnkStruct_02007bc4::func_0200828c() {
    return func_0200e998(this);
}

void UnkStruct_02007bc4::func_0200827c() {
    func_0200fb18(this, 10);
}

s32 UnkStruct_02007bc4::func_02008238() {
    if (mUnk_48c == 1) {
        return 1;
    }
    if (mUnk_48c == 2) {
        if (vfunc_18c() == 0xff) {
            return 1;
        }
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_0200820c(s32 param_1) {
    if (param_1 == 0) {
        param_1 = 0x2000;
    }
    func_0200e9dc(this);
    mUnk_6e8 = param_1;
    return 1;
}

void UnkStruct_02007bc4::func_02008194() {
    enum Unk02008194A { Unk02008194A_0 };
    Unk02008194A v = (Unk02008194A) mUnk_5f0;
    if (v == 30) {
        func_020117f4(this);
        func_0200ff9c(this);
        mUnk_508.vfunc_2(func_02010fdc(func_020583fc(&mUnk_2fc, vfunc_130())));
    } else if (v == 31) {
        func_020117f4(this);
        func_0200fda4(this);
    }
}

s32 UnkStruct_02007bc4::func_0200818c() {
    return 0;
}

s32 UnkStruct_02007bc4::func_02008160(s32 a, s32 b, s32 c) {
    if (mUnk_64) {
        return mUnk_64->vfunc_51(a, b, c);
    }
    return 0;
}

s32 UnkStruct_02007bc4::func_02008158() {
    return 0;
}

s32 UnkStruct_02007bc4::func_0200812c(s32 a, s32 b, s32 c) {
    if (mUnk_64) {
        return mUnk_64->vfunc_52(a, b, c);
    }
    return 0;
}

enum Unk02007bc4A { Unk02007bc4A_0 };

void UnkStruct_02012c6c::func_v2(UnkStruct_02064f60 *b) {
    UnkStruct_02007bc4 *self = (UnkStruct_02007bc4 *) this;
    UnkStruct_B *param_1 = (UnkStruct_B *) b;
    u8 t = param_1->mUnk_04;
    s32 a;
    Vec3 v;
    Vec3 c3;
    Vec3 c;
    Vec3 d;
    Vec3 d3;
    if (self->mUnk_48c == 1) {
        if (self->mUnk_615 != 0) {
            return;
        }
        if (self->mUnk_617 != 0) {
            return;
        }
        if (self->mUnk_61a != 0) {
            return;
        }
        if (t == 2) {
            if (param_1->vfunc_3() != 0) {
                return;
            }
        }
        if (t != 32) {
            return;
        }
        if (param_1->vfunc_3() == 0) {
            return;
        }
        if (self->mUnk_2f8 == 0) {
            return;
        }
        Unk0205f51cC *k = self->mUnk_2f8->mUnk_1a68;
        s32 f;
        if (k) {
            f = k->mUnk_10 != 0;
        } else {
            f = 0;
        }
        if (f) {
            return;
        }
        u8 v1 = param_1->mUnk_06;
        UnkStruct_02007bc4 *v2 = param_1->mUnk_34;
        if (v1 == 1) {
            Unk02007bc4A i = (Unk02007bc4A) self->mUnk_5f0;
            if (data_020dcd5f[i].mUnk_00 == 0) {
                return;
            }
            if (self->mUnk_418 & 0x80000) {
                return;
            }
            if (v2->mUnk_418 & 0x80000) {
                return;
            }
            Unk02017a30 *y = &data_020f18ac->mUnk_60dc[self->mUnk_558];
            data_020f18c8->vfunc_51(self->mUnk_558, &y->mUnk_10, v2);
            self->mUnk_61a = 60;
        } else if (v1 == 2) {
            Unk02007bc4A i1 = (Unk02007bc4A) self->mUnk_5f0;
            if (data_020dcd60[i1].mUnk_00 == 0) {
                return;
            }
            v.z = 0;
            v.y = 0;
            v.x = 0;
            if (v2) {
                v2->vfunc_98(&v, &a);
                a = (s32) (((s64) a * ((self->mUnk_62c->mUnk_a6 << 12) / 100) + 0x800) >> 12);
            } else {
                Vec3 *w = self->vfunc_140();
                c.x = w->x;
                c.y = w->y;
                c.z = w->z;
                func_020b144c(&v, &c);
                Vec3 *u = param_1->vfunc_4();
                d.x = u->x;
                d.y = u->y;
                d.z = u->z;
                func_020b141c(&v, &d);
                v.y = 0;
                a = (self->mUnk_62c->mUnk_a8 << 12) / 100;
            }
            if (func_020b1228(&v) == 0) {
                func_020b12fc(&v, a);
                v.y = (self->mUnk_62c->mUnk_aa << 9) / 60;
                if (self->mUnk_750 != 0) {
                    func_0200f8f8(self, &v, (self->mUnk_62c->mUnk_ac << 9) / 3600);
                } else {
                    func_0200f9dc(self, &v, (self->mUnk_62c->mUnk_ac << 9) / 3600);
                }
            } else {
                if (self->mUnk_750 != 0) {
                    func_0200f984(self);
                } else {
                    func_0200fa74(self);
                }
            }
            func_02004ed4(self, 1);
            self->mUnk_610 = self->mUnk_62c->mUnk_a4;
            s32 x = self->mUnk_62c->mUnk_ae;
            self->mUnk_618 = x;
            if (x > 0) {
                self->mUnk_615 = 1;
            } else {
                self->mUnk_615 = 0;
            }
        } else if (v1 == 3) {
            Unk02007bc4A i2 = (Unk02007bc4A) self->mUnk_5f0;
            if (data_020dcd61[i2].mUnk_00 == 0) {
                return;
            }
            if (v2 == 0) {
                return;
            }
            Vec3 *w = self->vfunc_140();
            c3.x = w->x;
            c3.y = w->y;
            c3.z = w->z;
            Vec3 *u = param_1->vfunc_4();
            d3.x = u->x;
            d3.y = u->y;
            d3.z = u->z;
            func_020b1434(&c3, &d3);
            func_020b13b4(&c3, 0x800);
            data_020f18c8->vfunc_52(self->mUnk_558, &c3, v2);
            self->mUnk_61a = 3;
        } else if (v1 == 4) {
            Unk02007bc4A i3 = (Unk02007bc4A) self->mUnk_5f0;
            if (data_020dcd62[i3].mUnk_00 == 0) {
                return;
            }
            if (v2 == 0) {
                return;
            }
            if (v2->vfunc_170(self) != 0) {
                self->vfunc_174();
            }
        }
    } else if (self->mUnk_48c == 2) {
        if ((self->mUnk_418 & 0x80000) == 0) {
            return;
        }
        if (self->mUnk_615 != 0) {
            return;
        }
        if (self->mUnk_617 != 0) {
            return;
        }
        if (self->mUnk_61a != 0) {
            return;
        }
        if (t != 32) {
            return;
        }
        if (param_1->vfunc_3() == 0) {
            return;
        }
        u8 v1 = param_1->mUnk_06;
        UnkStruct_02007bc4 *v2 = param_1->mUnk_34;
        if (v1 != 1) {
            if (v1 != 2) {
                return;
            }
        }
        {
            Unk02007bc4A i4 = (Unk02007bc4A) self->mUnk_5f0;
            if (data_020dcd5f[i4].mUnk_00 != 0) {
                UnkStruct_020f18c8 *g = data_020f18c8;
                g->vfunc_51(self->mUnk_558, self->vfunc_130(), v2);
            }
        }
    }
}
