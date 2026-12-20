#include "main/code_0205d2e4.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053e88.h"
#include "main/code_020588e0.h"
#include "main/code_02006e80.h"
#include "main/code_0201c184.h"
#include "main/code_020588cc.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_0205bd74.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_0204efa8.h"
#include "main/code_0205e7d4.h"
#include "main/code_0201a654.h"
#include "main/code_02002970.h"
#include "main/code_0205a898.h"
#include "main/code_02003e88.h"

#pragma thumb on

// non-matching: size, call: 0x20 bytes vs 0x38; the base constructor inline in a thumb copy vs a blx at +8 in an arm
// function
inline UnkStruct_02002970::UnkStruct_02002970() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline UnkStruct_02002970::~UnkStruct_02002970() {
    func_020588cc((Unk02058848B *) this);
}

void UnkStruct_0205d34c::func_v3(Unk0205dbd4A *a) {
    s32 i;
    UnkStruct_0205dbd4::func_v3(a);
    for (i = 0; i < 9; i++) {
        u8 *q = (u8 *) a + i * 2;
        mUnk_8c[i].mUnk_04 = *(u16 *) (q + 0x50);
        mUnk_8c[i].mUnk_00 = *(u16 *) (q + 0x56);
        func_0205d254(i);
    }
}

void UnkStruct_0205d34c::func_v2(Unk0205dbd4A *a) {
    s32 i;
    UnkStruct_0205dbd4::func_v2(a);
    for (i = 0; i < 9; i++) {
        u8 *p = (u8 *) this + i * 8;
        u8 *q = (u8 *) a + i * 2;
        *(u16 *) (q + 0x50) = *(s32 *) (p + 0x90);
        *(u16 *) (q + 0x56) = *(s32 *) (p + 0x8c);
    }
}

UnkStruct_0205d34c::~UnkStruct_0205d34c() {
    func_020b20b0(mUnk_88);
}

// non-matching: regs: the pointer loaded from data_020f18b4 is in r0 with the constant 0x1000 and the difference in r1;
// r0 and r1 are swapped for these three values; 8 words differ
UnkStruct_0205d34c::UnkStruct_0205d34c(Unk02040018E *a, Unk0205d34cA *b, s32 c) : UnkStruct_0205dbd4(a) {
    s32 i;
    s32 t;
    func_v6(1);
    s32 v = data_020f18b4->mUnk_000;
    if (v >= 0x1000) {
        t = v - 0x1000;
        if (t < 0) {
            t = 0;
        }
        v = *(u16 *) (data_020f18b4->mUnk_144 + t * 100 + 0x2a);
    }
    if (v < 1) {
        func_v6(0);
    }
    mUnk_80 = c;
    mUnk_84 = b;
    mUnk_88 = (Unk02003260G *) __cxa_vec_new(mUnk_80, 8, 0, (void (*)(void *)) func_02003ca0, 0);
    for (i = 0; i < mUnk_80; i++) {
        func_02007830(&mUnk_88[i], func_02003758(data_020f1884, mUnk_84[i].mUnk_00));
    }
    for (i = 0; i < 9; i++) {
        mUnk_8c[i].mUnk_04 = data_020ddb98[i].mUnk_00;
        mUnk_8c[i].mUnk_00 = 0;
    }
}

// non-matching: frame: the three 12-byte locals sit at sp+0x28, sp+0x34, sp+0x40 in the order copy, fall-through value,
// first call value; the order is sp+0x34, sp+0x40, sp+0x28; 13 words differ
Vec3 UnkStruct_0205d950::func_v10(Vec3 *a) {
    Vec3 v = mUnk_08->mUnk_19ec;
    Vec3 s;
    Vec3 w;
    s32 lo = v.x + 0x24400;
    s32 hi = v.x + 0x32000;
    s32 z0 = v.z + 0x19000;
    s32 z1 = v.z + 0x1e000;
    if (a->x > lo && a->x < hi) {
        if (a->z < z0) {
            w.z = 0;
            w.y = 0;
            w.x = 0;
            return w;
        }
        if (a->z < z1) {
            s32 t = func_020c1734(a->z - z0, z1 - z0);
            if (t < 0) {
                t = 0;
            } else if (t > 0x1000) {
                t = 0x1000;
            }
            Vec3 q;
            q.x = mUnk_3c;
            q.y = mUnk_40;
            q.z = mUnk_44;
            func_020b13b4(&q, mUnk_48);
            Vec3 r = q;
            s.x = r.x;
            s.y = r.y;
            s.z = r.z;
            func_020b13b4(&s, t);
            return s;
        }
    }
    Vec3 p;
    p.x = mUnk_3c;
    p.y = mUnk_40;
    p.z = mUnk_44;
    func_020b13b4(&p, mUnk_48);
    return p;
}

// non-matching: size, frame: 0xc bytes larger, frame 0x34 against 0x24; the result of the call at +0x20 is copied word
// by word to a second 12-byte local and the result of the virtual call at slot 10 to a third before the call at +0x56;
// the first two results are passed directly instead
void UnkStruct_0205d950::func_v5() {
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        u8 *g = data_020f44bc->mUnk_6f18;
        if (g != 0) {
            Vec3 t;
            Vec3 r;
            Vec3 b;
            s32 m;
            s32 l;
            s32 k;
            b = func_02053e88(g);
            r = func_v10(&b);
            t.x = r.x;
            t.y = r.y;
            t.z = r.z;
            m = VEC_Mag(&t);
            l = func_v14();
            if (m == 0 || l == 0) {
                k = 0;
            } else if (m >= l) {
                k = 30;
            } else {
                k = func_020c1734(m * 30, l) >> 12;
            }
            mUnk_08->mUnk_4e0 = (k * mUnk_88) >> 12;
        }
    }
}

void UnkStruct_0205d950::func_v4() {
    s32 r;
    Unk020519ccC *p;
    UnkStruct_0205dbd4::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        r = 0;
        p = (Unk020519ccC *) &mUnk_08->mUnk_374;
        mUnk_86 = mUnk_86 + 1;
        switch (mUnk_80) {
            case 0:
                mUnk_88 = 0;
                if (mUnk_86 == 60) {
                    mUnk_80 = 2;
                    mUnk_86 = 0;
                    r = 1;
                }
                break;
            case 2:
                if (mUnk_86 == 300) {
                    mUnk_80 = 3;
                    mUnk_86 = 0;
                    mUnk_88 = 0x1000;
                } else {
                    mUnk_88 = (mUnk_86 << 12) / 300;
                }
                r = 1;
                break;
            case 3:
                mUnk_88 = 0x1000;
                if (mUnk_86 >= 180) {
                    mUnk_80 = 4;
                    mUnk_86 = 0;
                }
                r = 1;
                break;
            case 4:
                if (mUnk_86 >= 300) {
                    mUnk_80 = 1;
                    mUnk_86 = 0;
                    mUnk_88 = 0;
                } else {
                    mUnk_88 = 0x1000 - (mUnk_86 << 12) / 300;
                    r = 1;
                }
                break;
            case 1:
                if (mUnk_86 >= 60) {
                    s32 t = mUnk_84;
                    mUnk_84++;
                    if (mUnk_84 == 4) {
                        mUnk_84 = 0;
                    }
                    switch (t) {
                        case 0: {
                            Vec3 v;
                            func_020b1468(&v, 0, 0, 0x1000);
                            if (mUnk_08->mUnk_1ae0 != 0) {
                                mUnk_08->mUnk_1ae0->func_v11(&v);
                            }
                            break;
                        }
                        case 1: {
                            Vec3 v;
                            func_020b1468(&v, -0x1000, 0, 0);
                            if (mUnk_08->mUnk_1ae0 != 0) {
                                mUnk_08->mUnk_1ae0->func_v11(&v);
                            }
                            break;
                        }
                        case 2: {
                            Vec3 v;
                            func_020b1468(&v, 0, 0, -0x1000);
                            if (mUnk_08->mUnk_1ae0 != 0) {
                                mUnk_08->mUnk_1ae0->func_v11(&v);
                            }
                            break;
                        }
                    }
                    mUnk_80 = 2;
                    mUnk_86 = 0;
                    mUnk_88 = 0;
                    r = 1;
                }
                break;
        }
        if (mUnk_88 > 0) {
            s32 k = (s32) (((s64) mUnk_88 * 0x133 + 0x800) >> 12);
            if (mUnk_08->mUnk_1ae0 != 0) {
                mUnk_08->mUnk_1ae0->func_v12(k);
            }
        } else {
            if (mUnk_08->mUnk_1ae0 != 0) {
                mUnk_08->mUnk_1ae0->func_v12(0);
            }
        }
        if (r != 0) {
            s32 x;
            s32 t;
            if (p->mUnk_0046 == 0) {
                func_0205f6f8(p, 1, 0);
            }
            x = func_v13()->x;
            t = func_020c1b28(func_v13()->z, x);
            p->mUnk_014c.mUnk_0c = t;
            p->mUnk_014c.mUnk_10 = t >= 0 ? data_020df688[(((t << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                          : -data_020df688[(((-t << 16) / 0x6488 & 0xffff) >> 4) * 2];
            if (t < 0) {
                t = -t;
            }
            p->mUnk_014c.mUnk_14 = data_020df688[(((t << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        } else {
            if (p->mUnk_0046 != 0) {
                func_0205f6f8(p, 0, 0);
            }
        }
    }
}

void UnkStruct_0205d950::func_v3(Unk0205dbd4A *a) {
    UnkStruct_0205dbd4::func_v3(a);
    mUnk_80 = ((u16 *) a)[0x28];
    mUnk_84 = ((u16 *) a)[0x29];
    mUnk_86 = ((u16 *) a)[0x2c];
    mUnk_88 = a->mUnk_54[0].mUnk_00;
}

void UnkStruct_0205d950::func_v2(Unk0205dbd4A *a) {
    UnkStruct_0205dbd4::func_v2(a);
    ((u16 *) a)[0x28] = mUnk_80;
    ((u16 *) a)[0x29] = mUnk_84;
    ((u16 *) a)[0x2c] = mUnk_86;
    a->mUnk_54[0].mUnk_00 = mUnk_88;
}

UnkStruct_0205d950::~UnkStruct_0205d950() {}

UnkStruct_0205d950::UnkStruct_0205d950(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    Vec3 v;
    func_020b1468(&v, 0x1000, 0, 0);
    func_v11(&v);
    func_v12(0);
    func_0205d9c4();
}

void UnkStruct_0205d950::func_0205d9c4() {
    mUnk_84 = 0;
    mUnk_80 = 0;
    mUnk_86 = 0;
    mUnk_88 = 0;
}

void UnkStruct_0205dbd4::func_0205d9e0() {
    if (mUnk_08 != 0) {
        s32 g = (s32) data_020f44bc->mUnk_6f2c;
        if (g == 0) {
            mUnk_08->vfunc_82();
        }
        if (mUnk_18[0].mUnk_00 != 0) {
            UnkStruct_02002970 *o = (UnkStruct_02002970 *) mUnk_18[0].mUnk_04;
            if (o->func_v6() == 0) {
                o->func_v2(mUnk_18[0].mUnk_00);
            }
        }
        if (g == 0) {
            mUnk_08->vfunc_83();
        }
    }
}

void UnkStruct_0205dbd4::func_0205da40(s32 a, s32 b) {
    if (a != 0) {
        if (a == mUnk_18[0].mUnk_00) {
            mUnk_18[0].mUnk_00 = 0;
            ((UnkStruct_02002970 *) mUnk_18[0].mUnk_04)->func_v4(b);
        }
    } else if (mUnk_18[0].mUnk_00 != 0) {
        mUnk_18[0].mUnk_00 = 0;
        ((UnkStruct_02002970 *) mUnk_18[0].mUnk_04)->func_v4(b);
    }
}

void UnkStruct_0205dbd4::func_0205da78(s32 a) {
    s32 i;
    s32 j;
    for (i = 0; i < 1; i++) {
        if (a == mUnk_18[i].mUnk_00) {
            return;
        }
    }
    for (j = 0; j < 1; j++) {
        u8 *p = (u8 *) this + j * 0x24;
        if (*(s32 *) (p + 0x18) == 0) {
            *(s32 *) (p + 0x18) = a;
            func_0205d9e0();
            return;
        }
    }
}

void UnkStruct_0205dbd4::func_v3(Unk0205dbd4A *a) {
    s32 i;
    mUnk_04 = a->mUnk_01;
    mUnk_06 = a->mUnk_02;
    mUnk_10 = a->mUnk_08;
    mUnk_0c = mUnk_10;
    mUnk_3c = a->mUnk_0c;
    mUnk_40 = a->mUnk_10;
    mUnk_44 = a->mUnk_14;
    mUnk_48 = a->mUnk_18;
    mUnk_4c = a->mUnk_1c;
    for (i = 0; i < 4; i++) {
        mUnk_50[i].mUnk_00 = a->mUnk_20[i].mUnk_00;
        mUnk_50[i].mUnk_04 = a->mUnk_20[i].mUnk_04;
        mUnk_50[i].mUnk_08 = a->mUnk_20[i].mUnk_08;
        mUnk_50[i].mUnk_09 = a->mUnk_20[i].mUnk_09;
    }
    mUnk_18[0].mUnk_00 = a->mUnk_04;
}

void UnkStruct_0205dbd4::func_v2(Unk0205dbd4A *a) {
    s32 i;
    a->mUnk_00 = mUnk_05;
    a->mUnk_01 = mUnk_04;
    a->mUnk_02 = mUnk_06;
    a->mUnk_08 = mUnk_10;
    a->mUnk_0c = mUnk_3c;
    a->mUnk_10 = mUnk_40;
    a->mUnk_14 = mUnk_44;
    a->mUnk_18 = mUnk_48;
    a->mUnk_1c = mUnk_4c;
    for (i = 0; i < 4; i++) {
        a->mUnk_20[i].mUnk_00 = mUnk_50[i].mUnk_00;
        a->mUnk_20[i].mUnk_04 = mUnk_50[i].mUnk_04;
        a->mUnk_20[i].mUnk_08 = mUnk_50[i].mUnk_08;
        a->mUnk_20[i].mUnk_09 = mUnk_50[i].mUnk_09;
    }
    a->mUnk_04 = mUnk_18[0].mUnk_00;
}

// non-matching: pool, regs, order: the load of the word at +8 of the pointer at +8 comes after the loads of
// data_020f44bc and its member at +0x6f38, and the multiply by 0x5c has the loaded word in r1 and the constant in r0;
// the word is loaded first and r0 is multiplied by r1; 5 words differ
void UnkStruct_0205dbd4::func_v18(s32 a) {
    Unk02003260P *p = &data_020f44bc->mUnk_6f38[mUnk_08->mUnk_08];
    if (p != 0) {
        func_v17(a, (p->mUnk_3c[a].mUnk_00 << 9) / 60);
    }
}

void UnkStruct_0205dbd4::func_v4() {
    if (mUnk_14 != 0) {
        mUnk_14->func_0205e140();
    }
    func_0205d9e0();
}

UnkStruct_0205dbd4::~UnkStruct_0205dbd4() {
    if (mUnk_14 != 0) {
        delete mUnk_14;
    }
    func_020daa10((u8 *) mUnk_18, 1, 0x24, (void (*)(void *)) func_0205dc08);
}

Unk0205dbd4E *func_0205dc08(Unk0205dbd4E *a) {
    ((UnkStruct_02002970 *) a->mUnk_04)->UnkStruct_02002970::~UnkStruct_02002970();
    return a;
}

// non-matching: size: 4 bytes larger; the word at +8 of the pointer at +8 is loaded after the loads of data_020f44bc
// and its member at +0x6f38, with the multiply writing r1; the three-way stores at +0x54 hold their value in r2 and
// compute the element address after it, where r1 would be computed first
UnkStruct_0205dbd4::UnkStruct_0205dbd4(Unk02040018E *a) {
    s32 i;
    Unk02003260P *p;
    mUnk_04 = 0;
    mUnk_05 = 0;
    mUnk_06 = 0;
    mUnk_08 = a;
    mUnk_0c = 7;
    mUnk_10 = 7;
    mUnk_14 = 0;
    func_020dab14((u8 *) mUnk_18, 1, 0x24, (void (*)(void *)) func_0205ded4, (void (*)(void *)) func_0205dc08);
    p = &data_020f44bc->mUnk_6f38[mUnk_08->mUnk_08];
    mUnk_3c = mUnk_40 = mUnk_44 = 0;
    mUnk_48 = 0;
    mUnk_4c = 2;
    if (p != 0) {
        s32 t = p->mUnk_30 * 71;
        s32 c;
        s32 s;
        Vec3 v;
        if (t < 0) {
            t += 0x6488;
        } else if (t > 0x6488) {
            t -= 0x6488;
        }
        c = data_020df688[((((t < 0 ? -t : t) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        if (t >= 0) {
            s = data_020df688[(((t << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            s = -data_020df688[(((-t << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        func_020b1468(&v, -s, 0, -c);
        func_v11(&v);
        func_v12((p->mUnk_34 << 9) / 60);
    }
    if (p != 0) {
        s32 d0 = 0;
        s32 d1 = 0;
        for (i = 0; i < 4; i++) {
            if (p->mUnk_3c[i].mUnk_04 == 1) {
                mUnk_50[i].mUnk_04 = 2;
            } else if (p->mUnk_3c[i].mUnk_04 == 2) {
                mUnk_50[i].mUnk_04 = 3;
            } else {
                mUnk_50[i].mUnk_04 = 1;
            }
            mUnk_50[i].mUnk_08 = p->mUnk_3c[i].mUnk_05 != 0 ? 1 : d0;
            mUnk_50[i].mUnk_09 = p->mUnk_3c[i].mUnk_06 != 0 ? 1 : d1;
            func_v18(i);
        }
    } else {
        for (i = 0; i < 4; i++) {
            mUnk_50[i].mUnk_04 = 2;
            mUnk_50[i].mUnk_08 = 0;
            mUnk_50[i].mUnk_09 = 0;
            func_v17(i, 0);
        }
    }
    Unk02048accN *q = data_020f44bc->mUnk_73bc;
    if (q != 0) {
        Unk0205e2d0B e[4];
        for (i = 0; q->mUnk_00 != 0; q++) {
            if (q->mUnk_00 == mUnk_08->mUnk_08) {
                e[i].mUnk_00 = q->mUnk_04;
                e[i].mUnk_02 = q->mUnk_06;
                e[i].mUnk_04 = q->mUnk_08;
                e[i].mUnk_08 = q->mUnk_0c;
                e[i].mUnk_0a = q->mUnk_0e;
                e[i].mUnk_0c = q->mUnk_10;
                e[i].mUnk_0e = q->mUnk_12;
                e[i].mUnk_10 = q->mUnk_14;
                i++;
                if (i == 4) {
                    break;
                }
            }
        }
        if (i > 0) {
            mUnk_14 = new UnkStruct_0205e2d0(a, e, i);
        }
    }
    mUnk_18[0].mUnk_00 = 0;
}

// non-matching: size: 4 bytes larger; a compare of r4 with zero and a branch over the call at +0xc is emitted before
// the call
Unk0205dbd4E *func_0205ded4(Unk0205dbd4E *a, s32 b) {
    new (&a->mUnk_04) UnkStruct_02002970();
    return a;
}

// non-matching: size: 0x18 bytes smaller; this is in r4 and the loop counter in r6 where r5 and r4 are used; the
// distance is in r0 for the first two branches where r2 is used; the pointer at +0xc is reloaded and added to the
// offset for each compare, where the distance stays in r2 and the element address is recomputed with a multiply by 0x30
// before the last call
void UnkStruct_0205e2d0::func_0205e140() {
    s32 i;
    s32 f = func_0201c21c(data_020f18b8, 0x100078) > 0 ? 1 : 0;
    s32 v1 = mUnk_04->vfunc_15()->x;
    s32 v2 = mUnk_04->vfunc_15()->z;
    Vec3 w;
    s32 t;
    w.z = 0;
    w.y = 0;
    w.x = 0;
    w.y = 0;
    t = 0;
    for (i = 0; i < mUnk_10; i++) {
        s32 v;
        s32 d;
        Unk0205e2d0A *e;
        if (f != 0) {
            mUnk_08[i].func_v4(t);
            continue;
        }
        if (func_0201c184(data_020f18b8, &mUnk_0c[i].mUnk_18) == 0) {
            continue;
        }
        if (func_0201c184(data_020f18b8, &mUnk_0c[i].mUnk_24) == 0) {
            continue;
        }
        if (mUnk_08[i].func_v6() == 0) {
            mUnk_08[i].func_v2(mUnk_0c[i].mUnk_14);
        }
        e = &mUnk_0c[i];
        if (e->mUnk_00 == 0 && e->mUnk_04 == 0) {
            v = e->mUnk_10;
        } else {
            if (e->mUnk_04 == 0) {
                d = e->mUnk_00 - v1;
                if (d < 0) {
                    d = -d;
                }
            } else if (e->mUnk_00 == 0) {
                d = e->mUnk_04 - v2;
                if (d < 0) {
                    d = -d;
                }
            } else {
                w.x = e->mUnk_00 - v1;
                w.z = mUnk_0c[i].mUnk_04 - v2;
                d = func_020b126c(&w);
            }
            e = &mUnk_0c[i];
            if (d <= e->mUnk_08) {
                v = e->mUnk_10;
            } else if (d >= e->mUnk_0c) {
                v = e->mUnk_11;
            } else {
                s32 q = func_020c1734(d - e->mUnk_08, e->mUnk_0c - e->mUnk_08);
                v = ((e->mUnk_10 << 12) + q * (e->mUnk_11 - e->mUnk_10)) >> 12;
            }
        }
        if (mUnk_12 != 127) {
            v = ((v * mUnk_12) << 12) / 127 >> 12;
        }
        if (v != func_02058914(&mUnk_08[i])) {
            mUnk_08[i].func_v8(v);
        }
    }
}

void UnkStruct_0205e2d0::func_0205e2bc(s32 a) {
    if (a < 0) {
        a = 0;
    } else if (a > 127) {
        a = 127;
    }
    mUnk_12 = a;
}

UnkStruct_0205e2d0::~UnkStruct_0205e2d0() {
    s32 i;
    for (i = 0; i < mUnk_10; i++) {
        mUnk_08[i].func_v4(0);
    }
    delete[] mUnk_08;
    func_020b20b0(mUnk_0c);
}

// non-matching: size, frame: 0xc bytes smaller, frame 0x14 against 0x2c; the parameters are not spilled to sp+4 and
// sp+8 and the word at +0x19ec of the first parameter is not copied through a pointer; the 12-byte stores at +0x18 and
// +0x24 use r0 = element + 0x18 with offsets +4 and +8 elsewhere
UnkStruct_0205e2d0::UnkStruct_0205e2d0(Unk02040018E *a, Unk0205e2d0B *b, s32 c) {
    s32 i;
    mUnk_04 = a;
    mUnk_10 = c;
    mUnk_12 = 127;
    mUnk_08 = new UnkStruct_02002970[mUnk_10];
    mUnk_0c = (Unk0205e2d0A *) func_020b20e8(mUnk_10 * 0x30);
    for (i = 0; i < mUnk_10; i++) {
        Unk0205e2d0B *p;
        Vec3 v;
        Vec3 u;
        mUnk_08[i].func_v8(0);
        p = &b[i];
        mUnk_08[i].func_v2(p->mUnk_04);
        v = a->mUnk_19ec;
        mUnk_0c[i].mUnk_00 = (p->mUnk_00 << 9) + v.x;
        u = a->mUnk_19ec;
        mUnk_0c[i].mUnk_04 = (p->mUnk_02 << 9) + u.z;
        mUnk_0c[i].mUnk_08 = p->mUnk_08 << 9;
        mUnk_0c[i].mUnk_0c = p->mUnk_0a << 9;
        mUnk_0c[i].mUnk_10 = p->mUnk_0c;
        mUnk_0c[i].mUnk_11 = p->mUnk_0e;
        mUnk_0c[i].mUnk_14 = p->mUnk_04;
        mUnk_0c[i].mUnk_18.mUnk_00 = p->mUnk_10.mUnk_00.x;
        mUnk_0c[i].mUnk_18.mUnk_04 = p->mUnk_10.mUnk_00.y;
        mUnk_0c[i].mUnk_18.mUnk_08 = p->mUnk_10.mUnk_00.z;
        mUnk_0c[i].mUnk_24.mUnk_00 = p->mUnk_10.mUnk_0c.x;
        mUnk_0c[i].mUnk_24.mUnk_04 = p->mUnk_10.mUnk_0c.y;
        mUnk_0c[i].mUnk_24.mUnk_08 = p->mUnk_10.mUnk_0c.z;
    }
}

static inline s32 func_0205e488_inline(Unk02040018E *a) {
    if (a->mUnk_1a68 != 0) {
        if (a->mUnk_1a68->mUnk_0d != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

UnkStruct_0205dbd4 *func_0205e488(Unk02040018E *a, Unk020519ccB *b) {
    UnkStruct_0205dbd4 *r = 0;
    switch (a->mUnk_08) {
        case 80:
            r = new UnkStruct_0205d950(a);
            break;
        case 106:
            r = new UnkStruct_0205d34c(a, func_0205e7d8(), func_0205e7d4());
            break;
        case 71:
            r = new UnkStruct_0205d34c(a, func_0205e7e4(), func_0205e7e0());
            break;
        case 29:
        case 74:
        case 262:
            r = new UnkStruct_0205ceb0(a);
            break;
        case 136:
            r = new UnkStruct_0205cdb0(a);
            break;
        case 263:
            r = new UnkStruct_0205cb68(a);
            break;
        case 158:
        case 162:
            r = new UnkStruct_0205b6a0(a);
            break;
        case 45:
            r = new UnkStruct_0205b738(a);
            break;
        case 100:
            r = new UnkStruct_0205bd04(a);
            break;
        case 28:
        case 48:
            r = new UnkStruct_0205b704(a);
            break;
        case 259:
            r = new UnkStruct_0205c1fc(a);
            break;
        case 204:
            r = new UnkStruct_0205b798(a, 0, 0x3000, 0);
            break;
        default:
            if (func_0205e488_inline(a) == 0) {
                r = new UnkStruct_0205dbd4(a);
            }
            break;
    }
    if (r != 0 && b != 0 && b->mUnk_1e48 != 0 && b->mUnk_1e4c == a->mUnk_08) {
        r->func_v3(&b->mUnk_3060);
    }
    return r;
}

inline UnkStruct_0205bf34::~UnkStruct_0205bf34() {}

inline UnkStruct_0205b704::~UnkStruct_0205b704() {}

UnkStruct_0205bd04::~UnkStruct_0205bd04() {}
