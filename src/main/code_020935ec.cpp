#include "main/code_020935ec.h"
#include "main/code_02003260.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_02044bd4.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02006e10.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_02017a30.h"
#include "main/code_02019210.h"
#include "main/code_020450c4.h"
#include "main/code_02044af8.h"
#include "main/code_02045748.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020567c4.h"
#include "main/code_0209215c.h"
#include "main/code_020020d4.h"
#include "main/code_01ff8000.h"
#include "main/code_02098a3c.h"
#include "main/code_02048acc.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_0209442c.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_020701e4.h"
#include "main/code_02007bc4.h"
#include "main/code_020b7ac8.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_020a604c.h"

#pragma thumb off

s32 Yakumono::func_02002294() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return 3;
    }
    return func_02002290();
}

s32 Yakumono::func_020022bc() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return mUnk_494->mUnk_04;
    }
    return func_020022a4();
}

s32 Yakumono::func_020022d0() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_04 != 0) {
        return data_020f398c->mUnk_00[mUnk_494->mUnk_04].mUnk_00->mUnk_22;
    }
    return func_020022cc();
}

s32 Yakumono::func_02003d78() {
    if (func_02003e48((Unk02003260A *) this) != 0 && mUnk_494 != 0) {
        switch (mUnk_494->mUnk_1a) {
            case 1:
                if (mUnk_494->mUnk_04 != 0) {
                    return 3;
                }
                return 5;
            case 2:
                return 2;
            case 3:
                return 3;
            case 4:
                return 4;
            case 5:
                return 5;
            case 6:
                return 6;
        }
    }
    return Character::func_02003d78();
}

s32 Yakumono::func_0200240c() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_1a != 0) {
        return 1;
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

BOOL func_020942a0(Yakumono *p) {
    return p->mUnk_4f8 != 0;
}
#pragma thumb on

#pragma thumb off

static inline int func_02093818_inline(Yakumono *a) {
    int r = 0;
    Unk02092d04I *p = a->mUnk_494;
    if (p != 0) {
        if (p->mUnk_36 == 1) {
            r = 1;
        }
    }
    return r;
}

static inline int func_02093e28_inline(Yakumono *a) {
    int r = 0;
    Unk02092d04I *p = *(Unk02092d04I *const *) &a->mUnk_494;
    if (p != 0) {
        if (p->mUnk_1b != 0) {
            r = 1;
        }
    }
    return r;
}

static inline s32 func_02093a2c_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return ((u64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

s32 func_02094288(Yakumono *a, Vec3 *b) {
    return b->z < a->mUnk_4fc;
}

void func_02094104(Yakumono *a) {
    s32 i;
    s32 j;
    s32 z;
    if (a->mUnk_494 != 0 && a->mUnk_494->mUnk_36 != 4 && a->mUnk_494->mUnk_36 == 5) {
        Unk02045748 *p;
        Vec3 v = *a->vfunc_08();
        p = (Unk02045748 *) func_02044af8(0x3a4);
        if (p != 0) {
            p = func_02045748(p, (UnkStruct_020346f0 *) a, 119);
        }
        a->mUnk_4f8 = (Unk02044bd4 *) p;
        if (a->mUnk_4f8->mUnk_00 != 0) {
            a->mUnk_4f8->mUnk_65 |= 1;
        } else {
            a->mUnk_4f8->mUnk_65 &= ~1;
        }
        Vec3 w = v;
        z = v.z;
        i = 5;
        if (i >= 0) {
            z = v.z;
            do {
                for (j = 3; j >= 0; j--) {
                    s32 t = j * 0x1922;
                    s32 s;
                    if (t >= 0) {
                        s = data_020df688[(((t << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        s = -data_020df688[(((-t << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    w.x = v.x + MUL_FIXED12_ROUNDED(s, 0x800);
                    w.z = z - (j + (i << 2)) * 0x1800;
                    func_020450c4(a->mUnk_4f8, &w);
                }

                i--;
            } while (i >= 0);
        }
        a->mUnk_4fc = z - 0xc000;
    }
}

static inline void *func_02093ec8_inline(Yakumono *a) {
    MapMgr *d = data_020f44bc;
    Vec3 *v = a->vfunc_08();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (d->mUnk_6f1c[i] != 0) {
            if (d->mUnk_6f1c[i]->vfunc_34(v) != 0) {
                return d->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

void func_02093ec8(Yakumono *a) {
    Unk020935ecB *r9;
    s32 i;
    s32 k;
    r9 = 0;
    if (a->mUnk_516 != -1) {
        void *s = a->UnkStruct_020e421c::mUnk_00;
        if (s == 0) {
            s = func_02093ec8_inline(a);
        }
        r9 = func_02095104(s, a->mUnk_516);
    }
    for (i = 0; i < 4; i++) {
        a->mUnk_5e4[i].mUnk_00 = 0;
        a->mUnk_5e4[i].mUnk_02 = 0;
        a->mUnk_5e4[i].mUnk_04 = 0;
        a->mUnk_5e4[i].mUnk_08 = 0;
        a->mUnk_5e4[i].mUnk_0b = 0;
        a->mUnk_5e4[i].mUnk_0a = 0;
        if (a->mUnk_494 != 0) {
            Unk02092d04L *l = &a->mUnk_494->mUnk_38[i];
            if (l->mUnk_18 != 0) {
                if (r9 != 0 && r9->mUnk_10 != 0) {
                    Unk020935ecC *c = &r9->mUnk_10[i];
                    if (c->mUnk_04 != 0 && (u32) c->mUnk_00 > 0x2000000) {
                        s32 n = func_020b2bd4(&data_020f44bc->mUnk_04, c->mUnk_06);
                        Unk020935ecD *e = c->mUnk_00;
                        for (k = 0; k < c->mUnk_04; e++, k++) {
                            if (n > e->mUnk_04) {
                                n -= e->mUnk_04;
                            } else {
                                a->mUnk_5e4[i].mUnk_00 = e->mUnk_00;
                                a->mUnk_5e4[i].mUnk_02 = e->mUnk_02;
                                a->mUnk_5e4[i].mUnk_04 = c->mUnk_08 << 9;
                                a->mUnk_5e4[i].mUnk_08 = e->mUnk_06;
                                a->mUnk_5e4[i].mUnk_0b = e->mUnk_09;
                                a->mUnk_5e4[i].mUnk_0a = e->mUnk_08;
                                break;
                            }
                        }
                    }
                } else {
                    s32 t = l->mUnk_24;
                    if (t != 0) {
                        a->mUnk_5e4[i].mUnk_00 = t;
                    }
                }
                if (a->mUnk_5e4[i].mUnk_00 != 0) {
                    Unk020f398cC *f = data_020f398c->mUnk_00[a->mUnk_5e4[i].mUnk_00].mUnk_00;
                    if (a->UnkStruct_020e421c::mUnk_00 != 0) {
                        u16 x = f->mUnk_22;
                        u8 *g = a->UnkStruct_020e421c::mUnk_00->mUnk_1a38;
                        if (g != 0) {
                            g[x] &= 1;
                        }
                    }
                }
            }
        }
    }
    a->mUnk_4f3 = 1;
}

void Yakumono::func_02002430() {
    mUnk_3fc = 0;
    mUnk_400 = 0;
}

void func_02093e28(Yakumono *a) {
    s32 i;
    if (a->mUnk_50c == 1 && a->mUnk_494 != 0 && a->mUnk_490 != 0) {
        if (func_02093e28_inline(a) != 0) {
            for (i = 0; i < 4; i++) {
                Unk02092d04L *l = &a->mUnk_494->mUnk_38[i];
                if (l->mUnk_24 != 0) {
                    func_02091abc(a, l, -1);
                    break;
                }
            }
        }
    }
}

Vec3 Yakumono::func_02002504(s32 a) {
    Vec3 v;
    Unk02092d04I *p;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    p = mUnk_494;
    if (p != 0 && p->mUnk_23 != 0) {
        switch (a) {
            case 0:
                v.x = p->mUnk_2e << 9;
                v.z = -(p->mUnk_34 << 9);
                break;
            case 1:
                v.x = p->mUnk_2e << 9;
                v.z = -(p->mUnk_32 << 9);
                break;
            case 2:
                v.x = p->mUnk_30 << 9;
                v.z = -(p->mUnk_32 << 9);
                break;
            case 3:
                v.x = p->mUnk_30 << 9;
                v.z = -(p->mUnk_34 << 9);
                break;
        }
    }
    return v;
}

s32 func_02093c1c(Yakumono *a) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (a->mUnk_5e4[i].mUnk_04 > 0 && a->mUnk_5e4[i].mUnk_00 != 0) {
            s32 n = data_020f18ac->mUnk_56e2;
            for (j = 0; j < n; j++) {
                Vec3 u;
                Vec3 v;
                Vec3 *c;
                Unk02017a30 *e = &data_020f18ac->mUnk_60dc[j];
                Vec3 *d = &e->mUnk_04;
                u.x = d->x;
                u.y = d->y;
                u.z = d->z;
                c = a->vfunc_08();
                v.x = c->x;
                v.y = c->y;
                v.z = c->z;
                func_020b141c(&u, &v);
                if (VEC_Mag(&u) < a->mUnk_5e4[i].mUnk_04) {
                    Unk02092d04L *l = &a->mUnk_494->mUnk_38[i];
                    func_0209215c((Unk0209215c *) a);
                    func_02091abc(a, l, j);
                    a->mUnk_4f2 = 1;
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

void func_02093a2c(Yakumono *a) {
    s32 i;
    Billboard *p;
    if (func_02093818_inline(a) != 0) {
        a->mUnk_5d0++;
        if (a->mUnk_5d0 > 60) {
            for (i = 0; i < 3; i++) {
                if (a->mUnk_5c4[i] == 0) {
                    break;
                }
            }
            if (i < 3) {
                p = func_02006e10((Unk02006e80 *) data_020f1888, a->mUnk_650[0]);
                a->mUnk_5c4[i] = (s32) p;
                if (p != 0) {
                    s32 d;
                    s32 e;
                    Vec3 f;
                    func_02006fc8(p, 0x7fff);
                    d = a->mUnk_498->mUnk_04;
                    if (d == 100) {
                        e = 0x1000;
                    } else {
                        e = (d << 12) / 100;
                    }
                    func_020b1468(&f, e << 4, e << 4, 0x1000);
                    p->mUnk_70 = f.x;
                    p->mUnk_74 = f.y;
                    p->mUnk_78 = f.z;
                    Vec3 w = *a->vfunc_08();
                    w.x += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x7fff) - 0x3fff;
                    w.z += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x7fff) - 0x3fff;
                    func_0200702c(p, &w);
                    p->mUnk_87 = a->mUnk_87;
                }
            }
            a->mUnk_5d0 = 0;
        }
    }
}

void func_02093818(Yakumono *a) {
    s32 i;
    if (func_02093818_inline(a) != 0 && (a->mUnk_418 & 0x400) != 0) {
        for (i = 0; i < 3; i++) {
            Billboard *p = (Billboard *) a->mUnk_5c4[i];
            if (p != 0) {
                func_01ff8b04(p);
                if (func_020020d4(&p->mUnk_2a0, p->mUnk_30) != 0) {
                    Vec3 v = *a->vfunc_08();
                    v.x += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
                    v.z += func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
                    func_0200702c(p, &v);
                }
            }
        }
        if (func_020020d4(&a->mUnk_2a0, a->mUnk_30) != 0) {
            a->mUnk_5b8 = func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
            a->mUnk_5bc = func_02093a2c_inline(&data_020f44bc->mUnk_04, 0x3fff) - 0x1fff;
        }
    }
}

void func_020937bc(Yakumono *a) {
    s32 i;
    if (func_02093818_inline(a) != 0) {
        for (i = 0; i < 3; i++) {
            if (a->mUnk_5c4[i] != 0) {
                func_01ff838c((Billboard *) a->mUnk_5c4[i]);
            }
        }
    }
}

void func_02093704(Yakumono *a, s32 b) {
    Unk020194b0 *p;
    if (b == -1) {
        return;
    }
    if (a->func_020022cc() == 0) {
        return;
    }
    p = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[b]];
    func_02019210(p, a->func_020022cc());
    if (a->mUnk_490 != 0 && a->mUnk_490->mUnk_00 != 0) {
        func_02019210(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[b]], a->mUnk_490->mUnk_00);
    }
}

void func_020936cc(Yakumono *a, s32 b) {
    if (b < 200) {
        ((UnkStruct_020b7ac8 *) &a->mUnk_4d0)->func_v2(b);
    } else {
        func_020a60ec(&a->mUnk_4f0, b, 1);
    }
}

void func_02093698(Yakumono *a, s32 b) {
    ((UnkStruct_020b7ac8 *) &a->mUnk_4d0)->func_v4(b);
    func_020a60cc(&a->mUnk_4f0, b);
}

enum Unk020935ecA { Unk020935ecA_0 = 10000 };

void func_020935ec(Yakumono *a) {
    Unk02040018F q = func_020567c4(&a->UnkStruct_020e421c::mUnk_00, a->vfunc_08());
    s32 x = q.mUnk_00 - 128;
    s32 y;
    if (x < 0) {
        x = -x;
    }
    y = q.mUnk_04 - 96;
    if (y < 0) {
        y = -y;
    }
    if (x <= y) {
        x = y;
    }
    if (x < 80) {
        x = 127;
    } else if (x > 200) {
        x = 0;
    } else {
        Unk020935ecA t = Unk020935ecA_0;
        x = (x - 200) * 127 * t / -1200000;
    }
    ((UnkStruct_020b7ac8 *) &a->mUnk_4d0)->func_v8(x);
}
#pragma thumb on
