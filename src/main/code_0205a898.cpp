#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_020588e0.h"
#include "main/code_02006e80.h"
#include "main/code_020588cc.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"
#include "main/code_0205e7d4.h"
#include "main/code_0201a654.h"
#include "main/code_02002970.h"
#include "main/code_02003e88.h"
#include "main/code_02002770.h"
#include "main/code_0202d20c.h"
#include "main/code_020346f0.h"
#include "main/code_02050000.h"
#include "main/code_0205f738.h"
#include "main/code_02015cb4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095958.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058918.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020140c8.h"
#include "main/code_02002e90.h"
#include "main/code_02012ef4.h"
#include "main/code_02019288.h"
#include "main/code_0202d20c.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_020438b4.h"
#include "main/code_0204386c.h"
#include "main/code_0205611c.h"
#include "main/code_020d93b4.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_02053f40.h"
#include "main/code_02017a30.h"
#include "main/code_020194b0.h"
#include "main/code_020af688.h"

#pragma thumb on

static const s32 data_020ddb08[8] = {0, -3217, -6434, -9651, 12868, 9651, 6434, 3217};

static const Unk0205ceb0A data_020ddb28[2] = {{0x1ca, 0xfd}, {0, 0}};
static const Unk0205ceb0A data_020ddb38[2] = {{0x474, 0x288}, {0, 0}};
static const Unk0205ceb0A data_020ddb30[2] = {{0x80, 0xa4}, {0, 0}};

static const Unk0205c1fcB data_020ddb4c[1] = {{0, 0, 0, 0, 0}};

static const Unk0205b6a0A data_020ddb5c[5] = {
    {0x4000, 0, {0}, 120, 150, 210, 0},
    {0x4001, 0, {0}, 210, 150, 210, 0},
    {0x4002, 1, {0}, 90, 150, 210, 0},
    {0x4003, 0, {0}, 30, 150, 210, 0},
    {0, 0, {0}, 0, 0, 0, 0},
};

static const Unk0205d34cC data_020ddb98[9] = {
    {0, 120, 120, 30, 60},   {30, 120, 120, 30, 60},  {60, 120, 120, 30, 60},
    {110, 120, 120, 30, 60}, {140, 120, 120, 30, 60}, {170, 120, 120, 30, 60},
    {220, 120, 120, 30, 60}, {250, 120, 120, 30, 60}, {280, 120, 120, 30, 60},
};

enum Unk0205dbd4F { Unk0205dbd4F_0 };

inline MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline MapFgmHandle::~MapFgmHandle() {
    func_020588cc((Unk02058848B *) this);
}

void MapSpecialDragonFire::func_v3(Unk0205dbd4A *a) {
    s32 i;
    MapSpecial::func_v3(a);
    for (i = 0; i < 9; i++) {
        u8 *q = (u8 *) a + i * 2;
        mUnk_8c[i].mUnk_04 = *(u16 *) (q + 0x50);
        mUnk_8c[i].mUnk_00 = *(u16 *) (q + 0x56);
        func_0205d254(i);
    }
}

void MapSpecialDragonFire::func_v2(Unk0205dbd4A *a) {
    s32 i;
    MapSpecial::func_v2(a);
    for (i = 0; i < 9; i++) {
        u8 *p = (u8 *) this + i * 8;
        u8 *q = (u8 *) a + i * 2;
        *(u16 *) (q + 0x50) = *(s32 *) (p + 0x90);
        *(u16 *) (q + 0x56) = *(s32 *) (p + 0x8c);
    }
}

MapSpecialDragonFire::~MapSpecialDragonFire() {
    func_020b20b0(mUnk_88);
}

MapSpecialDragonFire::MapSpecialDragonFire(Unk02040018E *a, Unk0205d34cA *b, s32 c) : MapSpecial(a) {
    Unk020f18b4 *q;
    s32 i;
    s32 t;
    s32 v;
    func_v6(1);
    Unk020f18b4 *const r = data_020f18b4;
    q = r;
    v = q->mUnk_000;
    if (v >= 0x1000) {
        t = v - 0x1000;
        if (t < 0) {
            t = 0;
        }
        v = *(u16 *) (q->mUnk_144 + t * 100 + 0x2a);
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

Vec3 MapSpecialDragonWind::func_v10(Vec3 *a) {
    Vec3 v = mUnk_08->mUnk_19ec;
    Vec3 s;
    Vec3 w;
    Vec3 r;
    Vec3 p;
    Vec3 q;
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
            q.x = mUnk_3c;
            q.y = mUnk_40;
            q.z = mUnk_44;
            func_020b13b4(&q, mUnk_48);
            *(Unk02040480A *) &r = *(Unk02040480A *) &q;
            s.x = r.x;
            s.y = r.y;
            s.z = r.z;
            func_020b13b4(&s, t);
            return s;
        }
    }
    p.x = mUnk_3c;
    p.y = mUnk_40;
    p.z = mUnk_44;
    func_020b13b4(&p, mUnk_48);
    return p;
}

void MapSpecialDragonWind::func_v5() {
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        u8 *g = data_020f44bc->mUnk_6f18;
        if (g != 0) {
            Vec3 t;
            s32 m;
            s32 l;
            s32 k;
            const Vec3 &r = func_v10((Vec3 *) &(const Vec3 &) func_02053e88(g));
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

void MapSpecialDragonWind::func_v4() {
    s32 r;
    Unk020519ccC *p;
    MapSpecial::func_v4();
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

void MapSpecialDragonWind::func_v3(Unk0205dbd4A *a) {
    MapSpecial::func_v3(a);
    mUnk_80 = ((u16 *) a)[0x28];
    mUnk_84 = ((u16 *) a)[0x29];
    mUnk_86 = ((u16 *) a)[0x2c];
    mUnk_88 = a->mUnk_54[0].mUnk_00;
}

void MapSpecialDragonWind::func_v2(Unk0205dbd4A *a) {
    MapSpecial::func_v2(a);
    ((u16 *) a)[0x28] = mUnk_80;
    ((u16 *) a)[0x29] = mUnk_84;
    ((u16 *) a)[0x2c] = mUnk_86;
    a->mUnk_54[0].mUnk_00 = mUnk_88;
}

MapSpecialDragonWind::~MapSpecialDragonWind() {}

MapSpecialDragonWind::MapSpecialDragonWind(Unk02040018E *a) : MapSpecial(a) {
    Vec3 v;
    func_020b1468(&v, 0x1000, 0, 0);
    func_v11(&v);
    func_v12(0);
    func_0205d9c4();
}

void MapSpecialDragonWind::func_0205d9c4() {
    mUnk_84 = 0;
    mUnk_80 = 0;
    mUnk_86 = 0;
    mUnk_88 = 0;
}

void MapSpecial::func_0205d9e0() {
    if (mUnk_08 != 0) {
        s32 g = (s32) data_020f44bc->mUnk_6f2c;
        if (g == 0) {
            mUnk_08->vfunc_82();
        }
        if (mUnk_18[0].mUnk_00 != 0) {
            MapFgmHandle *o = &mUnk_18[0].mUnk_04;
            if (o->func_v6() == 0) {
                o->func_v2(mUnk_18[0].mUnk_00);
            }
        }
        if (g == 0) {
            mUnk_08->vfunc_83();
        }
    }
}

void MapSpecial::func_0205da40(s32 a, s32 b) {
    if (a != 0) {
        if (a == mUnk_18[0].mUnk_00) {
            mUnk_18[0].mUnk_00 = 0;
            (&mUnk_18[0].mUnk_04)->func_v4(b);
        }
    } else if (mUnk_18[0].mUnk_00 != 0) {
        mUnk_18[0].mUnk_00 = 0;
        (&mUnk_18[0].mUnk_04)->func_v4(b);
    }
}

void MapSpecial::func_0205da78(s32 a) {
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

void MapSpecial::func_v3(Unk0205dbd4A *a) {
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

void MapSpecial::func_v2(Unk0205dbd4A *a) {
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

void MapSpecial::func_v18(s32 a) {
    Unk0205dbd4F k = (Unk0205dbd4F) mUnk_08->mUnk_08;
    Unk02003260P *p = &data_020f44bc->mUnk_6f38[(s32) k];
    if (p != 0) {
        func_v17(a, (p->mUnk_3c[a].mUnk_00 << 9) / 60);
    }
}

void MapSpecial::func_v4() {
    if (mUnk_14 != 0) {
        mUnk_14->func_0205e140();
    }
    func_0205d9e0();
}

MapSpecial::~MapSpecial() {
    if (mUnk_14 != 0) {
        delete mUnk_14;
    }
}

Unk0205dbd4E::~Unk0205dbd4E() {}

MapSpecial::MapSpecial(Unk02040018E *a)
    : mUnk_04(0), mUnk_05(0), mUnk_06(0), mUnk_08(a), mUnk_0c(7), mUnk_10(7), mUnk_14(0) {
    s32 i;
    Unk02003260P *p;
    Unk0205dbd4F k;
    k = (Unk0205dbd4F) mUnk_08->mUnk_08;
    p = &data_020f44bc->mUnk_6f38[(s32) k];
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
        for (i = 0; i < 4; i++) {
            if (p->mUnk_3c[i].mUnk_04 == 1) {
                mUnk_50[i].mUnk_04 = 2;
            } else if (p->mUnk_3c[i].mUnk_04 == 2) {
                mUnk_50[i].mUnk_04 = 3;
            } else {
                mUnk_50[i].mUnk_04 = 1;
            }
            mUnk_50[i].mUnk_08 = p->mUnk_3c[i].mUnk_05 != 0;
            mUnk_50[i].mUnk_09 = p->mUnk_3c[i].mUnk_06 != 0;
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
            mUnk_14 = new MapSpecialFgmPoint(a, e, i);
        }
    }
    mUnk_18[0].mUnk_00 = 0;
}

Unk0205dbd4E::Unk0205dbd4E() {}

void MapSpecialFgmPoint::func_0205e140() {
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
        if (mUnk_0c[i].mUnk_00 == 0 && mUnk_0c[i].mUnk_04 == 0) {
            v = mUnk_0c[i].mUnk_10;
        } else {
            if (mUnk_0c[i].mUnk_04 == 0) {
                d = mUnk_0c[i].mUnk_00 - v1;
                if (d < 0) {
                    d = -d;
                }
            } else if (mUnk_0c[i].mUnk_00 == 0) {
                d = mUnk_0c[i].mUnk_04 - v2;
                if (d < 0) {
                    d = -d;
                }
            } else {
                w.x = mUnk_0c[i].mUnk_00 - v1;
                w.z = mUnk_0c[i].mUnk_04 - v2;
                d = func_020b126c(&w);
            }
            if (d <= mUnk_0c[i].mUnk_08) {
                v = mUnk_0c[i].mUnk_10;
            } else if (d >= mUnk_0c[i].mUnk_0c) {
                v = mUnk_0c[i].mUnk_11;
            } else {
                s32 q = func_020c1734(d - mUnk_0c[i].mUnk_08, mUnk_0c[i].mUnk_0c - mUnk_0c[i].mUnk_08);
                v = ((mUnk_0c[i].mUnk_10 << 12) + q * (mUnk_0c[i].mUnk_11 - mUnk_0c[i].mUnk_10)) >> 12;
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

void MapSpecialFgmPoint::func_0205e2bc(s32 a) {
    if (a < 0) {
        a = 0;
    } else if (a > 127) {
        a = 127;
    }
    mUnk_12 = a;
}

MapSpecialFgmPoint::~MapSpecialFgmPoint() {
    s32 i;
    for (i = 0; i < mUnk_10; i++) {
        mUnk_08[i].func_v4(0);
    }
    delete[] mUnk_08;
    func_020b20b0(mUnk_0c);
}

MapSpecialFgmPoint::MapSpecialFgmPoint(Unk02040018E *a, Unk0205e2d0B *b, s32 c) {
    s32 i;
    mUnk_04 = a;
    mUnk_10 = c;
    mUnk_12 = 127;
    mUnk_08 = new MapFgmHandle[mUnk_10];
    mUnk_0c = (Unk0205e2d0A *) func_020b20e8(mUnk_10 * 0x30);
    for (i = 0; i < mUnk_10; i++) {
        Unk0205e2d0B *p;
        mUnk_08[i].func_v8(0);
        p = &b[i];
        mUnk_08[i].func_v2(p->mUnk_04);
        Vec3 v = a->mUnk_19ec;
        mUnk_0c[i].mUnk_00 = (p->mUnk_00 << 9) + v.x;
        Vec3 u = a->mUnk_19ec;
        mUnk_0c[i].mUnk_04 = (p->mUnk_02 << 9) + u.z;
        mUnk_0c[i].mUnk_08 = p->mUnk_08 << 9;
        mUnk_0c[i].mUnk_0c = p->mUnk_0a << 9;
        mUnk_0c[i].mUnk_10 = p->mUnk_0c;
        mUnk_0c[i].mUnk_11 = p->mUnk_0e;
        mUnk_0c[i].mUnk_14 = p->mUnk_04;
        mUnk_0c[i].mUnk_18 = *(Unk0201c184 *) &p->mUnk_10.mUnk_00[0];
        mUnk_0c[i].mUnk_24 = *(Unk0201c184 *) &p->mUnk_10.mUnk_00[3];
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

MapSpecial *func_0205e488(Unk02040018E *a, Unk020519ccB *b) {
    MapSpecial *r = 0;
    switch (a->mUnk_08) {
        case 80:
            r = new MapSpecialDragonWind(a);
            break;
        case 106:
            r = new MapSpecialDragonFire(a, func_0205e7d8(), func_0205e7d4());
            break;
        case 71:
            r = new MapSpecialDragonFire(a, func_0205e7e4(), func_0205e7e0());
            break;
        case 29:
        case 74:
        case 262:
            r = new MapSpecialForestSunlight(a);
            break;
        case 136:
            r = new MapSpecialMountain(a);
            break;
        case 263:
            r = new MapSpecialForest2(a);
            break;
        case 158:
        case 162:
            r = new MapSpecialEnemybaseSensor(a);
            break;
        case 45:
            r = new MapSpecialHarbor(a);
            break;
        case 100:
            r = new MapSpecialSouth(a);
            break;
        case 28:
        case 48:
            r = new MapSpecialZero1(a);
            break;
        case 259:
            r = new MapSpecialSeaTide(a);
            break;
        case 204:
            r = new MapSpecialSubmarine(a, 0, 0x3000, 0);
            break;
        default:
            if (func_0205e488_inline(a) == 0) {
                r = new MapSpecial(a);
            }
            break;
    }
    if (r != 0 && b != 0 && b->mUnk_1e48 != 0 && b->mUnk_1e4c == a->mUnk_08) {
        r->func_v3(&b->mUnk_3060);
    }
    return r;
}

inline MapSpecialZero1::~MapSpecialZero1() {}

MapSpecialSouth::~MapSpecialSouth() {}

#pragma thumb on

void MapSpecialDragonFire::func_0205d254(s32 a) {
    s32 n = 0;
    Unk02003260A *z = 0;
    s32 i;
    if (mUnk_8c[a].mUnk_00 == 1) {
        n = 2;
    } else if (mUnk_8c[a].mUnk_00 == 2) {
        n = 3;
    } else if (mUnk_8c[a].mUnk_00 == 3) {
        n = 4;
    } else if (mUnk_8c[a].mUnk_00 == 4) {
        n = 5;
    }
    if (n != 0) {
        for (i = 0; i < mUnk_80; i++) {
            if (a == mUnk_84[i].mUnk_02) {
                if (func_02007818(&mUnk_88[i]) != 0) {
                    Unk02003260G *g = &mUnk_88[i];
                    Unk02003260A *o = func_02007818(g) != 0 ? g->mUnk_00 : z;
                    func_020914f8((Yakumono *) o, 1, n);
                }
            }
        }
    }
}

struct Unk0205d34cZ {
    u8 mUnk_00[0x8c];
    Unk0205dbd4B mUnk_8c;
};

void MapSpecialDragonFire::func_v4() {
    s32 i;
    MapSpecial::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        for (i = 0; i < 9; i++) {
            Unk0205d34cZ *p = (Unk0205d34cZ *) ((u8 *) this + i * 8);
            if (p->mUnk_8c.mUnk_04 > 0) {
                p->mUnk_8c.mUnk_04--;
            } else {
                s32 t = p->mUnk_8c.mUnk_00 + 1;
                if (t == 5) {
                    t = 1;
                }
                p->mUnk_8c.mUnk_00 = t;
                if (p->mUnk_8c.mUnk_00 == 1) {
                    p->mUnk_8c.mUnk_04 = data_020ddb98[i].mUnk_02;
                } else if (p->mUnk_8c.mUnk_00 == 2) {
                    p->mUnk_8c.mUnk_04 = data_020ddb98[i].mUnk_04;
                } else if (p->mUnk_8c.mUnk_00 == 3) {
                    p->mUnk_8c.mUnk_04 = data_020ddb98[i].mUnk_06;
                } else if (p->mUnk_8c.mUnk_00 == 4) {
                    p->mUnk_8c.mUnk_04 = data_020ddb98[i].mUnk_08;
                }
                func_0205d254(i);
            }
        }
    }
}

void MapSpecialDragonFire::func_v5() {}

s32 func_0205d0d4(Vec3 *a, Unk0205d0d4A *b, s32 c, Vec3 *d) {
    s32 r = 0;
    s32 i;
    d->z = 0;
    d->y = d->z;
    d->x = d->y;
    for (i = 0; i < c; i++) {
        Unk0205d0d4A *e = &b[i];
        s32 x0 = e->mUnk_00;
        s32 x4 = e->mUnk_04;
        Vec3 w;
        Vec3 p;
        s32 m;
        w.x = e->mUnk_08;
        w.y = e->mUnk_0c;
        w.z = e->mUnk_10;
        p.x = a->x;
        p.y = a->y;
        p.z = a->z;
        func_020b141c(&w, &p);
        m = VEC_Mag(&w);
        if (m < x0) {
            if (m < x4) {
                r = 0x1000;
            } else {
                r = 0x1000 - func_020c1734(m - x4, x0 - x4);
                if (r > 0x1000) {
                    r = 0x1000;
                } else if (r < 0) {
                    r = 0;
                }
            }
            if (m > 0) {
                s32 q = func_020c1734(m, x0);
                if (q > 0x1000) {
                    q = 0x1000;
                }
                func_020b12fc(&w, q * 24);
                d->x = w.x;
                d->y = w.y;
                d->z = w.z;
            }
            break;
        }
    }
    return r;
}

MapSpecialForestSunlight::MapSpecialForestSunlight(Unk02040018E *a) : MapSpecial(a) {
    const Unk0205ceb0A *t = 0;
    s32 k = mUnk_08->mUnk_08;
    s32 i;
    s32 l;
    s32 j;
    s32 h;
    if (k == 29) {
        t = data_020ddb38;
    } else if (k == 74) {
        t = data_020ddb30;
    } else if (k == 0x106) {
        t = data_020ddb28;
    }
    i = 0;
    mUnk_84 = 0;
    for (;;) {
        if (t[i].mUnk_00 == 0 && t[i].mUnk_02 == 0) {
            break;
        }
        i++;
        mUnk_84++;
    }
    Vec3 v = mUnk_08->mUnk_19ec;
    mUnk_80 = (Unk0205d0d4A *) func_020b20e8(mUnk_84 * 20);
    for (h = 0; h < mUnk_84; h++) {
        mUnk_80[h].mUnk_08 = v.x + (t[h].mUnk_00 << 9);
        mUnk_80[h].mUnk_0c = 0;
        mUnk_80[h].mUnk_10 = v.z + (t[h].mUnk_02 << 9);
        mUnk_80[h].mUnk_00 = 0x18000;
        mUnk_80[h].mUnk_04 = 0x5000;
    }
    for (l = 0; l < mUnk_84 - 1; l++) {
        for (j = l + 1; j < mUnk_84; j++) {
            Vec3 p;
            Vec3 q;
            s32 m;
            s32 *s = &mUnk_80[l].mUnk_08;
            s32 *u;
            p.x = s[0];
            p.y = s[1];
            p.z = s[2];
            u = &mUnk_80[j].mUnk_08;
            q.x = u[0];
            q.y = u[1];
            q.z = u[2];
            func_020b141c(&p, &q);
            m = VEC_Mag(&p) - 0x1000;
            if (m < mUnk_80[l].mUnk_00 + mUnk_80[j].mUnk_00) {
                h = m / 2;
                if (mUnk_80[l].mUnk_00 > h) {
                    mUnk_80[l].mUnk_00 = h;
                }
                if (mUnk_80[j].mUnk_00 > h) {
                    mUnk_80[j].mUnk_00 = h;
                }
            }
        }
    }
    for (i = 0; i < mUnk_84; i++) {
        h = mUnk_80[i].mUnk_00 / 2;
        if (mUnk_80[i].mUnk_04 > h) {
            mUnk_80[i].mUnk_04 = h;
        }
    }
}

MapSpecialForestSunlight::~MapSpecialForestSunlight() {
    func_020b20b0(mUnk_80);
}

void MapSpecialForestSunlight::func_v4() {
    MapSpecial::func_v4();
}

void MapSpecialForestSunlight::func_v5() {
    if (mUnk_06 == 0) {
        void *g = data_020f44bc->mUnk_6f18;
        Unk0205f738 *p = &mUnk_08->mUnk_374;
        if (g != 0 && p != 0) {
            Vec3 b = func_02053e88(g);
            Vec3 o;
            s32 r = func_0205d0d4(&b, mUnk_80, mUnk_84, &o);
            func_0205f804(p, r);
            func_0205f7fc(p, o.x >> 12, -(o.z >> 12));
        }
    }
}

MapSpecialMountain::MapSpecialMountain(Unk02040018E *a) : MapSpecial(a) {
    if (func_0201c21c(data_020f18b8, 0x100064) > 0) {
        func_0205f7e0(&mUnk_08->mUnk_374, 1);
        mUnk_80 = 2;
    } else {
        func_0205f7e0(&mUnk_08->mUnk_374, 0);
        mUnk_80 = 0;
    }
}

MapSpecialMountain::~MapSpecialMountain() {}

void MapSpecialMountain::func_v29(s32 a) {
    if (mUnk_80 == 0) {
        if (a == 0) {
            mUnk_80 = 2;
        } else {
            mUnk_80 = 1;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0205f7e0(&mUnk_08->mUnk_374, 1);
        func_0201c324(data_020f18b8, 0x100064, 1);
    }
}

void MapSpecialMountain::func_v30(s32 a) {
    if (mUnk_80 == 2) {
        if (a == 0) {
            mUnk_80 = 0;
            func_0205f7e0(&mUnk_08->mUnk_374, 0);
        } else {
            mUnk_80 = 3;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0201c324(data_020f18b8, 0x100064, 0);
    }
}

void MapSpecialMountain::func_v4() {
    MapSpecial::func_v4();
    switch (mUnk_80) {
        case 3:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                func_0205f7e0(&mUnk_08->mUnk_374, 0);
                mUnk_80 = 0;
            }
            break;
        case 1:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                mUnk_80 = 2;
            }
            break;
    }
}

void MapSpecialMountain::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        s32 r;
        func_02053e88(data_020f44bc->mUnk_6f18);
        if (mUnk_80 == 0) {
            r = 0;
        } else if (mUnk_80 == 3) {
            r = 0x1000 - ((s32) mUnk_84 << 12) / mUnk_86;
        } else if (mUnk_80 == 1) {
            r = ((s32) mUnk_84 << 12) / mUnk_86;
        } else {
            r = 0x1000;
        }
        func_0205f7d8(&mUnk_08->mUnk_374, (s32) (((s64) r * 0x1000 + 0x800) >> 12));
    }
}

MapSpecialForest2::MapSpecialForest2(Unk02040018E *a) : MapSpecial(a) {
    if (func_0201c21c(data_020f18b8, 0x100073) > 0) {
        func_0205f7bc(&mUnk_08->mUnk_374, 1);
        mUnk_80 = 2;
    } else {
        func_0205f7bc(&mUnk_08->mUnk_374, 0);
        mUnk_80 = 0;
    }
}

MapSpecialForest2::~MapSpecialForest2() {}

void MapSpecialForest2::func_v31(s32 a) {
    if (mUnk_80 == 0) {
        if (a == 0) {
            mUnk_80 = 2;
        } else {
            mUnk_80 = 1;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0205f7bc(&mUnk_08->mUnk_374, 1);
        func_0201c324(data_020f18b8, 0x100073, 1);
    }
}

void MapSpecialForest2::func_v32(s32 a) {
    if (mUnk_80 == 2) {
        if (a == 0) {
            mUnk_80 = 0;
            func_0205f7bc(&mUnk_08->mUnk_374, 0);
        } else {
            mUnk_80 = 3;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0201c324(data_020f18b8, 0x100073, 0);
    }
}

void MapSpecialForest2::func_v4() {
    MapSpecial::func_v4();
    switch (mUnk_80) {
        case 3:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                func_0205f7bc(&mUnk_08->mUnk_374, 0);
                mUnk_80 = 0;
            }
            break;
        case 1:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                mUnk_80 = 2;
            }
            break;
    }
}

void MapSpecialForest2::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        s32 r;
        func_02053e88(data_020f44bc->mUnk_6f18);
        if (mUnk_80 == 0) {
            r = 0;
        } else if (mUnk_80 == 3) {
            r = 0x1000 - ((s32) mUnk_84 << 12) / mUnk_86;
        } else if (mUnk_80 == 1) {
            r = ((s32) mUnk_84 << 12) / mUnk_86;
        } else {
            r = 0x1000;
        }
        func_0205f7b0(&mUnk_08->mUnk_374, (s32) (((s64) r * 0x1000 + 0x800) >> 12));
    }
}

MapSpecialEnemybaseSensor::MapSpecialEnemybaseSensor(Unk02040018E *a) : MapSpecial(a) {
    s32 i;
    mUnk_80 = -1;
    if (func_0201c21c(data_020f18b8, 0x1000f) == 2) {
        mUnk_84 = 1;
    } else {
        mUnk_84 = 0;
    }
    for (i = 0; i < 4; i++) {
        const Unk0205b6a0A *t = &data_020ddb5c[i];
        if (t->mUnk_00 != 0) {
            mUnk_88[i].mUnk_04 = t->mUnk_04;
            if (mUnk_84 == 0 && t->mUnk_02 != 0) {
                mUnk_88[i].mUnk_00 = 2;
            } else {
                mUnk_88[i].mUnk_00 = 0;
            }
            func_0205c70c(i, mUnk_88[i].mUnk_00);
        }
    }
}

void MapSpecialEnemybaseSensor::func_v2(Unk0205dbd4A *a) {
    s32 i;
    MapSpecial::func_v2(a);
    a->mUnk_50 = mUnk_80;
    a->mUnk_52 = mUnk_84;
    for (i = 0; i < 4; i++) {
        a->mUnk_54[i].mUnk_00 = mUnk_88[i].mUnk_00;
        a->mUnk_54[i].mUnk_04 = mUnk_88[i].mUnk_04;
    }
}

void MapSpecialEnemybaseSensor::func_v3(Unk0205dbd4A *a) {
    s32 i;
    MapSpecial::func_v3(a);
    mUnk_80 = a->mUnk_50;
    mUnk_84 = a->mUnk_52;
    for (i = 0; i < 4; i++) {
        mUnk_88[i].mUnk_00 = a->mUnk_54[i].mUnk_00;
        mUnk_88[i].mUnk_04 = a->mUnk_54[i].mUnk_04;
        func_0205c70c(i, mUnk_88[i].mUnk_00);
    }
}

UnkStruct_020346f0 *MapSpecialEnemybaseSensor::func_0205c7c8(UnkStruct_020346f0 *a, s32 b) {
    Unk02059db8E *k = mUnk_08->mUnk_19e4;
    u16 v1 = a->mUnk_478;
    Unk02040018R s;
    Vec3 *p;
    UnkStruct_020346f0 *t;
    s32 *q;
    s.mUnk_00 = b;
    p = a->vfunc_76();
    s.mUnk_04 = p->x;
    s.mUnk_08 = p->y;
    s.mUnk_0c = p->z;
    s.mUnk_10 = mUnk_08->mUnk_08;
    s.mUnk_12 = func_02058cf0(k, (Unk02003260A *) a);
    q = (s32 *) func_02095a88((Unk02095a88 *) data_020f4738, s.mUnk_10, s.mUnk_12);
    if (q != 0 && b != *q) {
        *q = b;
    }
    if (a != 0) {
        a->vfunc_1();
    }
    t = (UnkStruct_020346f0 *) ::new (func_020038b0(data_020f1884)) Yakumono(&s, mUnk_08);
    t->mUnk_478 = v1;
    func_02058c0c(k, (Unk02003260A *) t, s.mUnk_12);
    return t;
}

void MapSpecialEnemybaseSensor::func_0205c70c(s32 a, s32 b) {
    u16 v1;
    s32 t;
    s32 u;
    UnkStruct_020346f0 **v2;
    UnkStruct_020346f0 *v3;
    Unk02059db8E *k;
    UnkStruct_020346f0 *r6;
    UnkStruct_020346f0 *r4;
    k = mUnk_08->mUnk_19e4;
    v2 = &mUnk_08->mUnk_19a0;
    r6 = 0;
    if (mUnk_80 != -1) {
        r6 = (UnkStruct_020346f0 *) func_02058c70(k, mUnk_80);
    }
    v1 = data_020ddb5c[a].mUnk_00;
    r4 = *v2;
    while (r4 != 0) {
        v3 = r4->mUnk_488;
        if (v1 == r4->mUnk_478) {
            if (b == 2 || r4 == r6) {
                t = 80;
                u = 0;
            } else if (b == 0) {
                t = 79;
                u = 0;
            } else if (b == 1) {
                t = 79;
                u = 6;
            }
            if (t != r4->vfunc_4()) {
                r4 = func_0205c7c8(r4, t);
            }
            if (u != 0) {
                func_020914e4((Yakumono *) r4, u);
            }
        }
        r4 = v3;
    }
}

s32 Yakumono::func_020022a4() {
    return mUnk_48c;
}

struct Unk0205b6a0Z {
    u8 mUnk_00[0x88];
    Unk0205dbd4B mUnk_88;
};

void MapSpecialEnemybaseSensor::func_v4() {
    s32 f0;
    s32 f1;
    u16 id;
    UnkStruct_020346f0 *r6;
    Unk02059db8E *k;
    MapSpecial::func_v4();
    r6 = 0;
    k = mUnk_08->mUnk_19e4;
    if (mUnk_80 != -1) {
        r6 = (UnkStruct_020346f0 *) func_02058c70(k, mUnk_80);
    }
    if (r6 != 0) {
        if (func_0201c21c(data_020f18b8, 0x1000f) == 0) {
            if (r6->vfunc_4() == 80) {
                r6 = func_0205c7c8(r6, 79);
            }
        }
    }
    if (mUnk_05 == 0 && mUnk_04 == 0 && mUnk_84 == 0) {
        s32 i;
        s32 z = 0;
        for (i = 0; i < 4; i++) {
            Unk0205b6a0Z *p = (Unk0205b6a0Z *) ((u8 *) this + i * 8);
            if (p->mUnk_88.mUnk_04 > 0) {
                p->mUnk_88.mUnk_04--;
            } else {
                if (p->mUnk_88.mUnk_00 == 0) {
                    const Unk0205b6a0A *t = &data_020ddb5c[i];
                    u16 w = t->mUnk_0a;
                    if (w != 0) {
                        p->mUnk_88.mUnk_00 = 1;
                        p->mUnk_88.mUnk_04 = w;
                    } else {
                        p->mUnk_88.mUnk_00 = 2;
                        p->mUnk_88.mUnk_04 = t->mUnk_06;
                    }
                } else if (p->mUnk_88.mUnk_00 == 1) {
                    p->mUnk_88.mUnk_00 = 2;
                    p->mUnk_88.mUnk_04 = data_020ddb5c[i].mUnk_06;
                } else if (p->mUnk_88.mUnk_00 == 2) {
                    p->mUnk_88.mUnk_00 = z;
                    p->mUnk_88.mUnk_04 = data_020ddb5c[i].mUnk_08;
                }
                func_0205c70c(i, p->mUnk_88.mUnk_00);
            }
        }
        if (func_0201c21c(data_020f18b8, 0x1000f) == 0) {
            f0 = 0;
            f1 = 0;
            Vec3 v = data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4].mUnk_04;
            UnkStruct_020346f0 **lp = &mUnk_08->mUnk_19a0;
            s32 j = f0;
            s32 c = v.z;
            for (; j < 4; j++) {
                Unk0205b6a0Z *q = (Unk0205b6a0Z *) ((u8 *) this + j * 8);
                if (q->mUnk_88.mUnk_00 == 2) {
                    id = data_020ddb5c[j].mUnk_00;
                    UnkStruct_020346f0 *r5 = *lp;
                    while (r5 != 0) {
                        if (id == r5->mUnk_478 && r5->vfunc_4() == 80) {
                            Vec3 *p = r5->vfunc_76();
                            s32 dx = v.x - p->x;
                            s32 d = c - p->z;
                            s32 ok;
                            if (dx < 0) {
                                dx = -dx;
                            }
                            if (dx < 0x2000 && (d < 0 ? -d : d) < 0x2000) {
                                ok = 1;
                            } else {
                                ok = z;
                            }
                            if (ok != 0) {
                                f0 = 1;
                                if (r6 == r5) {
                                    f1 = 1;
                                    break;
                                }
                                mUnk_80 = func_02058cf0(k, (Unk02003260A *) r5);
                                break;
                            }
                        }
                        if (r6 == r5) {
                            Vec3 *p = r5->vfunc_76();
                            s32 dx = v.x - p->x;
                            s32 d = c - p->z;
                            s32 ok;
                            if (dx < 0) {
                                dx = -dx;
                            }
                            if (dx < 0x2000 && (d < 0 ? -d : d) < 0x2000) {
                                ok = 1;
                            } else {
                                ok = 0;
                            }
                            if (ok == 0) {
                                mUnk_80 = -1;
                            }
                        }
                        r5 = r5->mUnk_488;
                    }
                }
                if (f0 != 0) {
                    break;
                }
            }
            if (f0 != 0 && f1 == 0) {
                func_0201c324(data_020f18b8, 0x1000f, 1);
            }
        }
    }
}

s32 MapSpecialSeaTide::func_0205c3f4(Vec3 *a) {
    s32 v1 = 0x7fffffff;
    s32 v2 = -1;
    s32 z = 0;
    s32 i;
    for (i = 0; i < mUnk_84; i++) {
        Vec3 d;
        s32 m;
        func_020b1468(&d, mUnk_80[i].mUnk_00 - a->x, z, mUnk_80[i].mUnk_04 - a->z);
        m = func_020b126c(&d);
        if (m < v1 && m < data_020ddb4c[mUnk_80[i].mUnk_08].mUnk_04) {
            v1 = m;
            v2 = i;
        }
    }
    return v2;
}

Vec3 MapSpecialSeaTide::func_v22(Vec3 *a) {
    s32 i = func_0205c3f4(a);
    Vec3 r;
    if (i == -1) {
        return *a;
    }
    func_020b1468(&r, mUnk_80[i].mUnk_00, 0, mUnk_80[i].mUnk_04);
    return r;
}

MapSpecialSeaTide::MapSpecialSeaTide(Unk02040018E *a) {
    s32 f = data_020f18b8->mUnk_0c[0];
    s32 n = 0;
    enum Unk0205c24cA { Unk0205c24cA_0 } i;
    enum Unk0205c24cA j;
    s32 k;
    for (i = Unk0205c24cA_0; (u32) i < 1; i = (Unk0205c24cA) (i + 1)) {
        const Unk0205c1fcB *e = &data_020ddb4c[i];
        if (e->mUnk_0c == 0 || f == 0) {
            if (e->mUnk_00 != 0 || e->mUnk_02 != 0) {
                n++;
            }
        }
    }
    mUnk_84 = n;
    if (mUnk_84 > 0) {
        mUnk_80 = (Unk0205c1fcA *) func_020b20e8(mUnk_84 * 12);
        k = 0;
        for (j = Unk0205c24cA_0; (u32) j < 1; j = (Unk0205c24cA) (j + 1)) {
            const Unk0205c1fcB *e = &data_020ddb4c[j];
            if (e->mUnk_0c == 0 || f == 0) {
                s32 x = e->mUnk_00;
                if (x != 0 || e->mUnk_02 != 0) {
                    Vec3 v = a->mUnk_19ec;
                    mUnk_80[k].mUnk_00 = (x << 9) + v.x;
                    Vec3 w = a->mUnk_19ec;
                    mUnk_80[k].mUnk_04 = (e->mUnk_02 << 9) + w.z;
                    mUnk_80[k].mUnk_08 = j;
                    k++;
                }
            }
        }
    } else {
        mUnk_80 = 0;
    }
    if (f != 0 && a->mUnk_1a2b != 0) {
        mUnk_88 = func_020b2bd4(&data_020f44bc->mUnk_04, 3);
    } else {
        mUnk_88 = 1;
    }
    func_0205f7e0(&mUnk_08->mUnk_374, 1);
}

MapSpecialSeaTide::~MapSpecialSeaTide() {
    if (mUnk_80 != 0) {
        func_020b20b0(mUnk_80);
    }
}

void MapSpecialSeaTide::func_v4() {
    s32 i;
    MapSpecial::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        s32 n = data_020f18ac->mUnk_56e2;
        i = 0;
        for (; i < n; i++) {
            s32 k = func_0205c3f4((Vec3 *) ((u8 *) (data_020f18ac->mUnk_60dc + i) + 4));
            if (k != -1) {
                enum Unk0205c1fcA { Unk0205c1fcA_0 };
                Unk0205c1fcA t = (Unk0205c1fcA) mUnk_08->mUnk_08;
                data_020f18c8->vfunc_14(i, (s32) t, data_020ddb4c[mUnk_80[k].mUnk_08].mUnk_08, 0x68);
                break;
            }
        }
    }
}

void MapSpecialSeaTide::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        const Vec3 &a = func_02053e88(data_020f44bc->mUnk_6f18);
        Unk02040018E *e = mUnk_08;
        Vec3 u;
        u = a;
        Vec3 b = {0xd8c00, 0, 0x9d200};
        Vec3 w;
        Vec3 c = e->mUnk_19ec;
        w = c;
        Vec3 z;
        s32 m;
        s32 r;
        func_020b141c(&u, &w);
        z = b;
        func_020b141c(&u, &z);
        m = func_020b126c(&u);
        if (m < 0x8000) {
            r = 0x1000;
        } else if (m > 0x40000) {
            r = 0;
        } else {
            r = 0x1000 - func_020c1734(m - 0x8000, 0x38000);
            r = (s32) (((s64) r * 0x1000 + 0x800) >> 12);
            if (r > 0x1000) {
                r = 0x1000;
            } else if (r < 0) {
                r = 0;
            }
        }
        func_0205f7d8(&mUnk_08->mUnk_374, r);
    }
}

UnkStruct_020346f0 *func_0205bfa4(Unk02040018E *a, Vec3 *b) {
    UnkStruct_020346f0 *r = 0;
    UnkStruct_020346f0 *p;
    for (p = a->vfunc_10()->mUnk_00; p != 0; p = p->mUnk_490) {
        if (p->vfunc_4() == 90) {
            r = p;
            break;
        }
    }
    if (r == 0) {
        Unk02040018S s;
        s.mUnk_00 = 90;
        s.mUnk_04 = 0;
        s.mUnk_08 = 0;
        s.mUnk_0c.x = b->x;
        s.mUnk_0c.y = b->y;
        s.mUnk_0c.z = b->z;
        s.mUnk_18 = 0x3244;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = a->mUnk_08;
        s.mUnk_26 = -1;
        s.mUnk_28 = 1;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        r = (UnkStruct_020346f0 *) new (func_020038b0(data_020f1884)) Pokemon(&s, a);
    } else {
        r->vfunc_74(b);
    }
    r->mUnk_2fc = 1;
    r->mUnk_418 |= 0x80000;
    r->mUnk_470 = 0x12e0025;
    func_02002770(data_020f1884, (Unk02002708 *) r, 0x8001);
    return r;
}

MapSpecialLaplace::MapSpecialLaplace(Unk02040018E *a, s32 b) {
    if (func_02016ed4(&(*(Unk020f18ac **) &data_020f18ac)->mUnk_60dc[data_020f18ac->mUnk_56e4]) != 3) {
        Vec3 w = func_0205032c(a, b);
        w.x += 0x6000;
        func_0205bfa4(a, &w);
    }
}

UnkStruct_020346f0 *func_0205bea8(Unk02040018E *a, Vec3 *b) {
    Unk02040018R s;
    UnkStruct_020346f0 *o;
    s.mUnk_00 = 0x59;
    s.mUnk_04 = b->x;
    s.mUnk_08 = b->y;
    s.mUnk_0c = b->z;
    s.mUnk_10 = 0;
    s.mUnk_12 = -1;
    o = (UnkStruct_020346f0 *) new (func_020038b0(data_020f1884)) Yakumono(&s, a);
    o->mUnk_2fc = 1;
    o->mUnk_418 |= 0x80000;
    o->mUnk_418 |= 0x200000;
    o->mUnk_470 = 0x12e002b;
    func_02002770(data_020f1884, (Unk02002708 *) o, 0x8001);
    return o;
}

MapSpecialZero1::MapSpecialZero1(Unk02040018E *a) : MapSpecial(a) {
    mUnk_80.mUnk_00 = 0;
    if (mUnk_08->mUnk_08 == 100) {
        func_v26();
    }
}

static inline BOOL func_0205bd74_inline() {
    return func_0201c21c(data_020f18b8, 0x100002) > 0;
}

Unk02003260A *MapSpecialZero1::func_v26() {
    if (func_02007818(&mUnk_80) != 0) {
        if (func_02007818(&mUnk_80) != 0) {
            return mUnk_80.mUnk_00;
        }
        return 0;
    }
    if (func_0205bd74_inline()) {
        Vec3 w;
        Vec3 v = mUnk_08->mUnk_19ec;
        w.x = v.x;
        w.y = v.y;
        w.z = v.z;
        Unk02003260A *o;
        if (mUnk_08->mUnk_08 == 100) {
            w.x += 0x44000;
            w.z += 0x75000;
        } else if (mUnk_08->mUnk_08 == 48) {
            w.x += 0x1f000;
            w.z += 0x49800;
        } else if (mUnk_08->mUnk_08 == 28) {
            w.x += 0x2e400;
            w.z += 0x12800;
        } else {
            return 0;
        }
        o = (Unk02003260A *) func_0205bea8(mUnk_08, &w);
        func_02007830(&mUnk_80, o);
        return o;
    }
    return 0;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

inline MapSpecialLaplace::~MapSpecialLaplace() {}

static inline Vec3 func_0205a898_inline(Unk02040018E *b, s32 x, s32 z) {
    Vec3 t = b->mUnk_19ec;
    t.x += x << 9;
    t.z += z << 9;
    return t;
}

Unk02003260A *func_0205a898(Unk02059db8 *a, Unk02040018E *b, s32 c) {
    s32 v;
    s32 e;
    s32 f;
    s32 g;
    Unk02003260D s;
    Unk02059db8H *h;
    Unk02059db8B *k;
    Unk02003260A *o;
    if (a->mUnk_00 != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_20) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_2c) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_38) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_44) != 0) {
                v = 1;
            }
        }
    } else if (a->mUnk_04 != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_2c) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_38) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_44) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_50) != 0) {
                v = 1;
            }
        }
    } else {
        v = 0;
    }
    if (func_02007818(&a->mUnk_1c) == 0) {
        if (v != 0) {
            g = 0;
            if (a->mUnk_04 != 0) {
                g = a->mUnk_04->mUnk_12;
            }
            s.mUnk_04 = 2;
            s.mUnk_08 = 0;
            __clear(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_2a = -1;
            s.mUnk_2c = c;
            if (a->mUnk_00 != 0) {
                s.mUnk_28 = a->mUnk_00->mUnk_00;
                h = a->mUnk_00;
                Vec3 u = func_0205a898_inline(b, h->mUnk_08, h->mUnk_0c);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else if (a->mUnk_04 != 0) {
                s.mUnk_28 = a->mUnk_04->mUnk_00;
                k = a->mUnk_04;
                Vec3 u = func_0205a898_inline(b, k->mUnk_0c, k->mUnk_0e);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else {
                s.mUnk_28 = 1;
                s.mUnk_18.z = 0;
                s.mUnk_18.y = 0;
                s.mUnk_18.x = 0;
            }
            f = 0;
            if (a->mUnk_00 != 0) {
                f = a->mUnk_00->mUnk_10;
            } else if (a->mUnk_04 != 0) {
                f = a->mUnk_04->mUnk_10;
            }
            s.mUnk_24 = func_0205b654(f);
            if ((g & 0x80) != 0) {
                s.mUnk_08 = 2;
            }
            o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player((Unk02003260D *) &s, (Unk02003260C *) b);
            if (a->mUnk_04 != 0 && a->mUnk_04->mUnk_08 != 0) {
                o->mUnk_478 = a->mUnk_04->mUnk_08;
            }
            f = func_0201ad40(data_020f18b4, o);
            if (f == 0) {
                if (a->mUnk_00 != 0) {
                    f = a->mUnk_00->mUnk_1c;
                }
                if (a->mUnk_04 != 0) {
                    f = a->mUnk_04->mUnk_28;
                }
            }
            if (f > 0) {
                func_02002770(data_020f1884, (Unk02002708 *) o, f);
            }
            if ((g & 4) != 0) {
                o->mUnk_2fc = 1;
            }
            if ((g & 0x100) != 0) {
                o->mUnk_418 |= 0x200000;
            }
            if ((g & 0x40) != 0) {
                ((UnkStruct_02007bc4 *) o)->func_0200820c(0);
            }
            a->mUnk_16 = o->mUnk_478;
            a->mUnk_18 = f;
            func_02007830(&a->mUnk_1c, o);
            func_02003810(data_020f1884, (s32) o);
            return o;
        }
    } else if (v == 0) {
        if (func_02007818(&a->mUnk_1c) != 0) {
            o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
            if (o->vfunc_34() == -1) {
                o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
                if (o != 0) {
                    o->vfunc_04();
                }
                func_02007830(&a->mUnk_1c, 0);
            }
        }
    }
    return 0;
}

static inline Vec3 func_0205abc8_inline(Unk02040018E *e, s32 c, s32 d) {
    Vec3 t = e->mUnk_19ec;
    t.x += c << 9;
    t.z += d << 9;
    return t;
}

Unk02003260A *func_0205abc8(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f) {
    Unk02040018R s;
    Unk02003260A *o;
    if (func_02019408(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4]], b) == 0) {
        return 0;
    }
    s.mUnk_00 = b;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_04 = u.x;
    s.mUnk_08 = u.y;
    s.mUnk_0c = u.z;
    s.mUnk_10 = e->mUnk_08;
    s.mUnk_12 = f;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) UnkStruct_020b0264(&s, (Unk02003260C *) e, 0);
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205ac88(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    ((UnkStruct_020346f0 *) o)->func_0204371c(func_0205b688(g));
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205ad54(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h) {
    Vec3 u = func_0205abc8_inline(e, c, d);
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    u.y += h << 9;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    if (g == 1) {
        ((UnkStruct_020346f0 *) o)->func_02043890();
    } else if (g == 2) {
        ((UnkStruct_020346f0 *) o)->func_0204386c();
    }
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205ae30(Unk02059db8 *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(f, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = func_0205b654(e);
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = f->mUnk_08;
    s.mUnk_26 = g;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, f);
    if (h == 1) {
        ((UnkStruct_020346f0 *) o)->func_020438e0();
    } else if (h == 2) {
        ((UnkStruct_020346f0 *) o)->func_020438b4(func_0205b688(i));
    }
    n = o->vfunc_1c();
    if (f->mUnk_1a38 != 0) {
        f->mUnk_1a38[n] = f->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205af0c(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, Unk02059db8E *g) {
    Unk02040018R s;
    Unk02003260A *o;
    s32 *q;
    if (b != 0) {
        q = (s32 *) func_02095a88((Unk02095a88 *) data_020f4738, e->mUnk_08, f);
        if (q != 0) {
            if (q[1] == 5) {
                return 0;
            }
            if (((s16 *) q)[4] != -1) {
                func_02058dcc(g, ((s16 *) q)[4]);
            }
        }
        s.mUnk_00 = b;
        Vec3 u = func_0205abc8_inline(e, c, d);
        s.mUnk_04 = u.x;
        s.mUnk_08 = u.y;
        s.mUnk_0c = u.z;
        s.mUnk_10 = e->mUnk_08;
        s.mUnk_12 = f;
        o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Yakumono(&s, e);
        func_02007830(&a->mUnk_1c, o);
        return o;
    }
    return 0;
}

Unk02003260A *func_0205afc8(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Unk02040018E *d, s32 e) {
    Unk02059db8F *p;
    Unk02003260A *o;
    s32 f;
    s32 n;
    if (a->mUnk_12 != 0) {
        n = c->mUnk_0c;
        f = 0;
        if (b->mUnk_08.mUnk_08[n].mUnk_00 != 0 && b->mUnk_08.mUnk_08[n].mUnk_02 == 0) {
            f = 1;
        }
        if (f != 0) {
            if (a->mUnk_0c != 0) {
                if (func_020561bc(&b->mUnk_08, n) != 0) {
                    a->mUnk_12 = func_02056650((Unk02048accD *) data_020f44d0, c->mUnk_0c);
                    if (a->mUnk_12 == 0) {
                        return 0;
                    }
                    a->mUnk_0c = 0;
                } else {
                    return 0;
                }
            }
            p = c->mUnk_10;
            if (p != 0) {
                if (p->mUnk_00 != 0) {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, p->mUnk_00, p->mUnk_02);
                } else if (p->mUnk_01 != 0) {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 1, 0);
                } else if (p->mUnk_05 != 0) {
                    o = func_0205ac88(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, d, e, p->mUnk_02);
                } else {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 0, 0);
                }
            } else {
                o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 0, 0);
            }
            if (o != 0) {
                n = func_0201ad40(data_020f18b4, o);
                if (n > 0) {
                    func_02002770(data_020f1884, (Unk02002708 *) o, n);
                }
                a->mUnk_16 = 0;
                a->mUnk_18 = n;
            }
            return o;
        }
    }
    return 0;
}

void func_0205b10c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e) {
    b->mUnk_08.mUnk_08[c->mUnk_0c].mUnk_04 = 1;
    a->mUnk_12 = func_02056650((Unk02048accD *) data_020f44d0, c->mUnk_0c);
}

Vec3 func_0205b12c(s32 a) {
    return data_020f18ac->mUnk_60dc[a].mUnk_04;
}

void *func_0205b154(void *a) {
    Unk02059db8 *t = (Unk02059db8 *) a;
    Unk02003260A *o;
    if (func_02007818(&t->mUnk_1c) != 0) {
        o = func_02007818(&t->mUnk_1c) != 0 ? t->mUnk_1c.mUnk_00 : 0;
        if (o != 0) {
            o->vfunc_04();
        }
    }
    return a;
}

Unk02059db8 *func_0205b184(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8B *c, Map *d, s32 e) {
    Unk02003260A *o;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 f;
    a->mUnk_00 = 0;
    a->mUnk_04 = c;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mUnk_0c, c->mUnk_0e) == 0) {
        return a;
    }
    o = 0;
    if (c->mUnk_00 != 0) {
        o = func_0205a898(a, (Unk02040018E *) d, e);
    } else {
        v1 = 0;
        v2 = 0;
        v3 = 0;
        v4 = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_2c) != 0) {
                v4 = 1;
            }
        }
        if (v4 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_38) != 0) {
                v3 = 1;
            }
        }
        if (v3 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_44) != 0) {
                v2 = 1;
            }
        }
        if (v2 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_50) != 0) {
                v1 = 1;
            }
        }
        if (v1 != 0) {
            if (c->mUnk_02 != 0) {
                o = func_0205ae30(a, c->mUnk_02, c->mUnk_0c, c->mUnk_0e, c->mUnk_10, (Unk02040018E *) d, e,
                                  (c->mUnk_12 & 1) != 0 ? 1 : 0, 0);
                if (o != 0) {
                    if ((c->mUnk_12 & 2) != 0) {
                        o->mUnk_418 |= 0x80000;
                    }
                    if ((c->mUnk_12 & 8) != 0) {
                        o->mUnk_418 |= 0x1000000;
                    }
                    if ((c->mUnk_12 & 4) != 0) {
                        o->mUnk_2fc = 1;
                    }
                    if ((c->mUnk_12 & 0x100) != 0) {
                        o->mUnk_418 |= 0x200000;
                    }
                    if ((c->mUnk_12 & 0x10) != 0) {
                        ((UnkStruct_020346f0 *) o)->func_02043198(0);
                    } else if ((c->mUnk_12 & 0x20) != 0) {
                        ((UnkStruct_020346f0 *) o)->func_02043198(1);
                    }
                }
            } else if (c->mUnk_04 != 0) {
                o = func_0205af0c(a, c->mUnk_04, c->mUnk_0c, c->mUnk_0e, (Unk02040018E *) d, e, b);
            } else if (c->mUnk_06 != 0) {
                o = func_0205abc8(a, c->mUnk_06, c->mUnk_0c, c->mUnk_0e, (Unk02040018E *) d, e);
            }
        }
    }
    if (o != 0) {
        if (c->mUnk_08 != 0) {
            o->mUnk_478 = c->mUnk_08;
        }
        f = func_0201ad40(data_020f18b4, o);
        if (f == 0) {
            f = c->mUnk_28;
        }
        if (f > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, f);
        }
        a->mUnk_16 = c->mUnk_08;
        a->mUnk_18 = f;
    }
    return a;
}

Unk02059db8 *func_0205b38c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8H *c, Map *d, s32 e) {
    Unk02003260A *o;
    a->mUnk_00 = c;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mUnk_08, c->mUnk_0c) == 0) {
        return a;
    }
    o = func_0205a898(a, (Unk02040018E *) d, e);
    if (o != 0) {
        if (c->mUnk_1c != 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, c->mUnk_1c);
        }
        a->mUnk_16 = 0;
        a->mUnk_18 = c->mUnk_1c;
    }
    return a;
}

Unk02059db8 *func_0205b3ec(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e) {
    Unk02059db8F *p;
    Unk02003260A *o;
    s32 f;
    u16 t;
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (c == 0) {
        return a;
    }
    if (func_0205b5fc(a, d, c->mUnk_00, c->mUnk_02) == 0) {
        return a;
    }
    t = b->mUnk_04;
    if (c->mUnk_09 == 3 && c->mUnk_0a >= c->mUnk_0b) {
        if (c->mUnk_0a > t && c->mUnk_0b <= t) {
            return a;
        }
    } else {
        if ((c->mUnk_09 & 1) != 0 && c->mUnk_0a > t) {
            return a;
        }
        if ((c->mUnk_09 & 2) != 0 && c->mUnk_0b <= t) {
            return a;
        }
    }
    if (c->mUnk_06 == 0) {
        func_0205af0c(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, b);
    } else if (c->mUnk_06 == 1) {
        p = c->mUnk_10;
        if (p != 0) {
            o = 0;
            if (p->mUnk_00 != 0) {
                o = func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, p->mUnk_00,
                                  p->mUnk_02);
            } else if (p->mUnk_01 != 0) {
                o = func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, 2, p->mUnk_02);
            } else if (p->mUnk_04 != 0) {
                o = func_0205ad54(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, p->mUnk_04, p->mUnk_06);
            } else if (p->mUnk_05 != 0) {
                o = func_0205ac88(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, p->mUnk_02);
            }
            if (o != 0) {
                if (p->mUnk_08 == 2) {
                    ((UnkStruct_020346f0 *) o)->func_02043198(0);
                } else if (p->mUnk_08 == 1) {
                    ((UnkStruct_020346f0 *) o)->func_02043198(1);
                }
            }
        } else {
            func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, 0, 0);
        }
    } else if (c->mUnk_06 == 2) {
        func_0205b10c(a, b, c, d, e);
    } else if (c->mUnk_06 == 5) {
        func_0205abc8(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e);
    }
    o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
    if (o != 0) {
        if (c->mUnk_04 != 0) {
            o->mUnk_478 = c->mUnk_04;
        }
        f = func_0201ad40(data_020f18b4, o);
        if (f > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, f);
        }
        a->mUnk_16 = c->mUnk_04;
        a->mUnk_18 = f;
    }
    return a;
}

void func_0205b5cc(Unk02059db8 *a, Unk02059db8E *b, Map *c, s32 d) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 0;
    a->mUnk_0e = 0;
    a->mUnk_10 = d;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mUnk_18 = 0;
}

void func_0205b5e4(Unk02059db8 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0d = 0;
    a->mUnk_0e = 0;
    a->mUnk_10 = -1;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mUnk_18 = 0;
}

s32 func_0205b5fc(Unk02059db8 *a, Map *b, s32 c, s32 d) {
    Vec3 u = func_0205abc8_inline((Unk02040018E *) b, c, d);
    if (b->vfunc_13(&u) == 0) {
        a->mUnk_0d = 0;
        return 0;
    }
    return 1;
}

s32 func_0205b654(s32 a) {
    s32 r = a * 0x3244 / 180;
    if (r > 0x3244) {
        r -= 0x6488;
    } else if (r < -0x3244) {
        r += 0x6488;
    }
    return r;
}

s32 func_0205b688(s32 a) {
    if (a < 0 || a > 7) {
        a = 4;
    }
    return data_020ddb08[a];
}

MapSpecialEnemybaseSensor::~MapSpecialEnemybaseSensor() {}

void MapSpecialEnemybaseSensor::func_v5() {}

s32 MapSpecialEnemybaseSensor::func_0205b6d4() {
    if (mUnk_88[0].mUnk_00 == 0) {
        return 1;
    }
    return 0;
}

s32 MapSpecialEnemybaseSensor::func_0205b6e4() {
    if (mUnk_88[0].mUnk_00 == 1) {
        return 1;
    }
    return 0;
}

s32 MapSpecialEnemybaseSensor::func_0205b6f4() {
    if (mUnk_88[0].mUnk_00 == 2) {
        return 1;
    }
    return 0;
}

void MapSpecial::func_v27(s32 a) {}

MapSpecialHarbor::~MapSpecialHarbor() {}

MapSpecialSubmarine::~MapSpecialSubmarine() {}

void MapSpecial::func_v6(s32 a) {
    mUnk_04 = a;
}

void MapSpecial::func_v7(s32 a) {
    mUnk_05 = a;
}

void MapSpecial::func_v8(s32 a) {
    mUnk_06 = a;
}

void MapSpecial::func_v11(Vec3 *a) {
    mUnk_3c = a->x;
    mUnk_40 = a->y;
    mUnk_44 = a->z;
}

void MapSpecial::func_v12(s32 a) {
    mUnk_48 = a;
}

Vec3 *MapSpecial::func_v13() {
    return (Vec3 *) &mUnk_3c;
}

s32 MapSpecial::func_v14() {
    return mUnk_48;
}

Unk02003260A *MapSpecial::func_v26() {
    return 0;
}

void MapSpecial::func_v29(s32 a) {}

void MapSpecial::func_v30(s32 a) {}

void MapSpecial::func_v31(s32 a) {}

void MapSpecial::func_v32(s32 a) {}

void MapSpecialSubmarine::func_v5() {
    MapSpecialScroll::func_v5();
}

void MapSpecialSubmarine::func_v4() {
    Vec3 v;
    Unk0206a318C d;
    MapSpecial::func_v4();
    MapSpecialScroll::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        if (mUnk_a4 > 0) {
            mUnk_a4 = mUnk_a4 - 1;
        } else {
            Vec3 *p = mUnk_08->vfunc_15();
            s32 x;
            s32 y;
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            x = func_020b2bb8((Unk020b2bfc *) &data_020f44bc->mUnk_04, 0x100);
            y = func_020b2bb8((Unk020b2bfc *) &data_020f44bc->mUnk_04, 0xc0);
            v.x += x << 9;
            v.z += y << 9;
            func_0206f048(&d, func_0206a390(&mUnk_08->mUnk_19b0, 0x143, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            mUnk_a4 = 30;
        }
    }
}

void MapSpecialSubmarine::func_v3(Unk0205dbd4A *a) {
    MapSpecialScroll::func_v3(a);
    mUnk_9c = *(u8 *) ((u8 *) a + 0x50);
    mUnk_a0 = *(s32 *) ((u8 *) a + 0x54);
    u8 c = mUnk_9c;
    Unk0205f738 *t = &mUnk_08->mUnk_374;
    t->mUnk_48 = c;
    if (c != 0) {
        func_0205fbfc((Unk0205f778D *) ((u8 *) t + 0x408));
    } else {
        func_0205fbf4((Unk0205f778D *) ((u8 *) t + 0x408));
    }
}

void MapSpecialSubmarine::func_v2(Unk0205dbd4A *a) {
    MapSpecialScroll::func_v2(a);
    *(u8 *) ((u8 *) a + 0x50) = mUnk_9c;
    *(s32 *) ((u8 *) a + 0x54) = mUnk_a0;
}

MapSpecialSubmarine::MapSpecialSubmarine(Unk02040018E *a, s32 b, s32 c, u8 d) : MapSpecialScroll(a, b, c) {
    MapBg *p;
    MapBg *q;
    mUnk_9c = d;
    mUnk_a0 = 0x1000;
    mUnk_a4 = 0;
    p = a->mUnk_19dc;
    q = a->mUnk_19e0;
    if (p != 0) {
        p->mUnk_8c = 8;
        p->mUnk_90 = 2;
        p->mUnk_94 = 1;
    }
    if (q != 0) {
        q->mUnk_8c = 8;
        q->mUnk_90 = 2;
        q->mUnk_94 = 1;
    }
    if (d != 0) {
        Unk0205f738 *t = &mUnk_08->mUnk_374;
        t->mUnk_48 = 1;
        func_0205fbfc((Unk0205f778D *) ((u8 *) t + 0x408));
    }
}

void MapSpecialScroll::func_v5() {}

void MapSpecialScroll::func_v4() {
    MapSpecial::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0 && mUnk_80 != 0) {
        mUnk_88 = mUnk_88 + mUnk_84;
        func_0205ee84(mUnk_98, mUnk_88);
        func_0205ba44();
        if ((mUnk_98->mUnk_2c & 1) != 0) {
            mUnk_80 = 0;
        }
    }
}

void MapSpecialScroll::func_0205ba44() {
    Vec3 a = mUnk_08->mUnk_19ec;
    Vec3 b = *func_0205ee28(mUnk_98);
    Vec3 c;
    Vec3 e;
    Unk02017a30 *p;
    a.x += b.x;
    a.z += b.y;
    mUnk_8c = a.x;
    mUnk_90 = a.y;
    mUnk_94 = a.z;
    p = &data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4];
    Vec3 *q = &p->mUnk_04;
    c.x = p->mUnk_04.x;
    c.y = q->y;
    c.z = q->z;
    Vec3 d = mUnk_08->mUnk_19ec;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    func_020b141c(&c, &e);
    func_0205ef9c(mUnk_98, &c);
}

void MapSpecialScroll::func_0205bafc(s32 a) {
    Unk0205ed84 *p = mUnk_98;
    p->mUnk_10 = a;
    p->mUnk_04 = p->mUnk_00->mUnk_00[p->mUnk_10];
    p->mUnk_08 = p->mUnk_04->mUnk_00;
    p->mUnk_2c = 0;
    p->mUnk_38.x = p->mUnk_08->mUnk_04;
    p->mUnk_38.y = p->mUnk_08->mUnk_08;
    p->mUnk_38.z = 0;
}

void MapSpecialScroll::func_v28(s32 a) {
    mUnk_84 = mUnk_84 - (a << 11);
    if (mUnk_84 < 0x1000) {
        mUnk_84 = 0x1000;
    }
}

void MapSpecialScroll::func_v27(s32 a) {
    mUnk_84 = mUnk_84 + (a << 11);
    if (mUnk_84 > 0x3000) {
        mUnk_84 = 0x3000;
    }
}

s32 MapSpecialScroll::func_v9(ZSortCamera *a, s32 b) {
    if (mUnk_80 != 0) {
        func_0205ee84(mUnk_98, mUnk_88);
        func_0205ba44();
        a->func_02053aa0((s32) &mUnk_8c, b);
        return 1;
    }
    return 0;
}

void MapSpecialScroll::func_v3(Unk0205dbd4A *a) {
    MapSpecial::func_v3(a);
    mUnk_80 = *(u8 *) ((u8 *) a + 0x50);
    mUnk_84 = *(s32 *) ((u8 *) a + 0x54);
    mUnk_88 = *(s32 *) ((u8 *) a + 0x58);
    mUnk_8c = *(s32 *) ((u8 *) a + 0x5c);
    mUnk_90 = *(s32 *) ((u8 *) a + 0x60);
    mUnk_94 = *(s32 *) ((u8 *) a + 0x64);
}

void MapSpecialScroll::func_v2(Unk0205dbd4A *a) {
    MapSpecial::func_v2(a);
    *(u8 *) ((u8 *) a + 0x50) = mUnk_80;
    *(s32 *) ((u8 *) a + 0x54) = mUnk_84;
    *(s32 *) ((u8 *) a + 0x58) = mUnk_88;
    *(s32 *) ((u8 *) a + 0x5c) = mUnk_8c;
    *(s32 *) ((u8 *) a + 0x60) = mUnk_90;
    *(s32 *) ((u8 *) a + 0x64) = mUnk_94;
}

MapSpecialScroll::~MapSpecialScroll() {
    ::operator delete(mUnk_98);
}

MapSpecialScroll::MapSpecialScroll(Unk02040018E *a, s32 b, s32 c) : MapSpecial(a) {
    Unk02096248B *p;
    mUnk_80 = 0;
    p = (Unk02096248B *) ::operator new(0x44);
    if (p != 0) {
        p = (Unk02096248B *) func_0205efb0((Unk0205ed84 *) p, (Map *) a);
    }
    mUnk_98 = (Unk0205ed84 *) p;
    func_0205bafc(b);
    func_0205ba44();
    mUnk_84 = c;
    mUnk_80 = 1;
    mUnk_88 = 0;
}

MapSpecialSouth::MapSpecialSouth(Unk02040018E *a) : MapSpecialZero1(a), MapSpecialLaplace(a, 1) {}

void MapSpecialHarbor::func_v4() {
    MapSpecial::func_v4();
}

MapSpecialHarbor::MapSpecialHarbor(Unk02040018E *a) : MapSpecial(a), MapSpecialLaplace(a, 5) {}
