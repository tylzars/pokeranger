#include "main/code_02063c04.h"
#include "main/code_020aee8c.h"
#include "main/code_02001afc.h"
#include "main/code_02002274.h"
#include "main/code_02006e80.h"
#include "main/code_02006f38.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020021e8.h"
#include "main/code_020070c8.h"
#include "main/code_020621c0.h"
#include "main/code_02063534.h"
#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_02064648.h"
#include "main/code_020878ac.h"
#include "main/code_020ad118.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b49e0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b62ac.h"
#include "main/code_02007574.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_01ff8000.h"
#include "code_020cbe2c.h"
#include "registers.h"
#include "main/code_020b44a0.h"
#include "main/code_020b494c.h"

#pragma thumb on

static char data_020e7f44[] = "stand";
static char data_020e81b4[] = "menu/icon_capcount.dat";

static const Unk02063c04B data_020dde0c[39] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0},
    {data_020e81b4, data_020e7f44, 0, 138, 2, -1, 60, 1, 0, 0, {0}, 2},
    {data_020e81b4, data_020e7f44, 0, 138, 1, -1, 60, 1, 0, 0, {0}, 3},
    {data_020e81b4, data_020e7f44, 0, 138, 0, -1, 60, 1, 0, 0, {0}, 4},
    {data_020e81b4, data_020e7f44, 0, 139, 3, -1, 60, 1, 0, 0, {0}, 0},
    {data_020e81b4, data_020e7f44, 0, 137, 4, -1, 120, 1, 0, 0, {0}, 0},
    {"telop/mission_clear.dat", data_020e7f44, 0, 0, 0, -1, 180, 1, 40, 0, {0}, 0},
    {"telop/classup.dat", data_020e7f44, 0, 0, 0, -1, 30, 0, 40, 20, {0}, 0},
    {"menu/icon_round.dat", data_020e7f44, 0, 0, 0, 1, 30, 1, 0, 0, {0}, 9},
    {data_020e81b4, data_020e7f44, 0, 139, 3, -1, 30, 1, 0, 0, {0}, 0},
    {data_020e81b4, data_020e7f44, 0, 137, 4, -1, 60, 1, 0, 0, {0}, 11},
    {"menu/icon_fail.dat", data_020e7f44, 0, 28, 0, -1, 60, 1, 0, 0, {0}, 0},
    {"menu/icon_pass.dat", data_020e7f44, 0, 16, 0, -1, 60, 1, 0, 0, {0}, 0},
    {"menu/icon_levelup.dat", data_020e7f44, 0, 0, 0, -1, 60, 1, 16, 0, {0}, 0},
    {"menu/icon_levelmax.dat", data_020e7f44, 0, 0, 0, -1, 60, 1, 16, 0, {0}, 0},
    {"telop/title10.dat", data_020e7f44, 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m00.dat", "m00", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m01.dat", "m01", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m02.dat", "m02", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m03.dat", "m03", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m04.dat", "m04", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m05.dat", "m05", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m06.dat", "m06", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m07.dat", "m07", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m08.dat", "m08", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m09.dat", "m09", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m10.dat", "m10", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m11.dat", "m11", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex1.dat", "ex1", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex2.dat", "ex2", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex3.dat", "ex3", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp01.dat", "sp01", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp02.dat", "sp02", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp03.dat", "sp03", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp04.dat", "sp04", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp05.dat", "sp05", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp06.dat", "sp06", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp07.dat", "sp07", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp08.dat", "sp08", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
};

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

HSN::HeapExpBuf::~HeapExpBuf() {}

inline Billboard::Billboard() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static inline s32 func_02063c70_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

InfoHpGaugeObj::~InfoHpGaugeObj() {}

void UnkStruct_02063c04::func_02063c64(s32 a) {
    func_02063c70(a, 0);
}

void UnkStruct_02063c04::func_02063c70(s32 a, s32 b) {
    FSFile f;
    Unk02007048B *v;
    char s[0x20];
    Vec3 t;
    if (a == 0) {
        mUnk_5b4 = 0;
        mUnk_5d4 = a;
        mUnk_5ce = 0;
        mUnk_5cc = 0;
        mUnk_5b8 = 0;
        mUnk_5bc = 0;
        mUnk_5d0 = 0;
        mUnk_5cf = 1;
        mUnk_5d1 = 0;
        func_020641a4();
        func_02064184();
    } else if (a < 39) {
        if (mUnk_5d4 == 0 || func_020d580c(data_020dde0c[mUnk_5d4].mUnk_00, data_020dde0c[a].mUnk_00) != 0) {
            func_020641a4();
            func_020b46d8(&f, data_020dde0c[a].mUnk_00);
            mUnk_008 = func_020b4554(&f);
            {
                UnkStruct_020ad118 g;
                mUnk_004 = func_020b20e8(mUnk_008);
                func_020b44a0(&f, mUnk_004, 0);
                DC_FlushRange(mUnk_004, mUnk_008);
                Unk020b4f84 *p = (Unk020b4f84 *) ::operator new(0x3c);
                if (p != 0) {
                    void *q;
                    u32 n;
                    n = mUnk_008;
                    q = mUnk_004;
                    func_020b5124(p);
                    func_020b5148(p, q, n);
                }
                mUnk_000 = p;
            }
            func_02064184();
            if (func_02063c70_inline(&f)) {
                FS_CloseFile(&f);
            }
        }
        func_020d59ac(s, data_020dde0c[a].mUnk_04);
        func_020d5918(s, "ObjDesc");
        v = (Unk02007048B *) func_020b4fb0(mUnk_000, s);
        func_020070c8(&mUnk_00c, v);
        func_020b1468(&t, 0, data_020dde0c[a].mUnk_15 << 9, 0x800);
        mUnk_5c0.x = t.x;
        mUnk_5c0.y = t.y;
        mUnk_5c0.z = t.z;
        mUnk_5c0.y += 0x100;
        func_0200702c(&mUnk_00c, &mUnk_5c0);
        func_020021e8(&mUnk_00c.mUnk_2a0, (u32) mUnk_00c.mUnk_30, data_020dde0c[a].mUnk_10);
        func_01ff8b04(&mUnk_00c);
        s32 r = data_020dde0c[a].mUnk_11;
        if (r != -1) {
            func_020070c8(&mUnk_2bc, v);
            func_0200702c(&mUnk_2bc, &mUnk_5c0);
            func_020021e8(&mUnk_2bc.mUnk_2a0, (u32) mUnk_2bc.mUnk_30, b + r);
            func_01ff8b04(&mUnk_2bc);
            mUnk_5d0 = 1;
        } else {
            mUnk_5d0 = 0;
        }
        mUnk_5b4 = 0;
        if (data_020dde0c[a].mUnk_14 != 0) {
            mUnk_5b0 = 0x2000;
        } else {
            mUnk_5b0 = 0x1000;
        }
        mUnk_5d4 = a;
        mUnk_5ce = b;
        mUnk_5cc = data_020dde0c[a].mUnk_12;
        mUnk_5b8 = (data_020dde0c[a].mUnk_16 << 9) / mUnk_5cc;
        mUnk_5bc = 0;
        mUnk_5cf = 0;
        mUnk_5d1 = 0;
        if (data_020dde0c[a].mUnk_08 != 0) {
            mUnk_5d8.func_v2(data_020dde0c[a].mUnk_08);
        }
    } else {
        func_02063c64(0);
    }
}

void UnkStruct_02063c04::func_02063f3c() {
    if (mUnk_5d4 != 0) {
        s32 d = mUnk_5b4 >> 12;
        if (d != 0) {
            mUnk_56c.func_v0();
            reg_G3_POLYGON_ATTR = (d << 16) | 0x030000c0;
            reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
            mUnk_00c.vfunc_0c();
            if (mUnk_5d0 != 0) {
                mUnk_2bc.vfunc_0c();
            }
        }
    }
}

void UnkStruct_02063c04::func_02063fbc() {
    if (mUnk_5d4 != 0) {
        func_01ff8b04(&mUnk_00c);
        func_01ff8b04(&mUnk_2bc);
        if (mUnk_5cf == 0) {
            if (mUnk_5cc != 0) {
                mUnk_5cc = mUnk_5cc - 1;
            } else if (data_020dde0c[mUnk_5d4].mUnk_18 != 0) {
                func_02063c70(data_020dde0c[mUnk_5d4].mUnk_18, mUnk_5ce);
            } else {
                mUnk_5cf = 1;
            }
            if (mUnk_5b8 != 0) {
                mUnk_5bc += mUnk_5b8;
            }
            Vec3 v = mUnk_5c0;
            v.y = v.y + mUnk_5bc;
            func_0200702c(&mUnk_00c, &v);
            func_0200702c(&mUnk_2bc, &v);
            if (mUnk_5b4 < 0x1e000) {
                mUnk_5b4 = mUnk_5b4 + 0x1e00;
            }
            if (mUnk_5b4 > 0x1e000) {
                mUnk_5b4 = 0x1e000;
            }
            if (data_020dde0c[mUnk_5d4].mUnk_14 != 0) {
                if (mUnk_5b0 > 0x1000) {
                    mUnk_5b0 = mUnk_5b0 - 0x100;
                }
                if (mUnk_5b0 < 0x1000) {
                    mUnk_5b0 = 0x1000;
                }
            }
            s32 e = mUnk_5b0 << 4;
            mUnk_00c.mUnk_70 = e;
            mUnk_00c.mUnk_74 = e;
            mUnk_00c.mUnk_78 = 0x1000;
            s32 g = mUnk_5b0 << 4;
            mUnk_2bc.mUnk_70 = g;
            mUnk_2bc.mUnk_74 = g;
            mUnk_2bc.mUnk_78 = 0x1000;
            if (mUnk_5d1 == 0 && mUnk_5b4 == 0x1e000 && mUnk_5b0 == 0x1000) {
                if (data_020dde0c[mUnk_5d4].mUnk_0c != 0) {
                    mUnk_5d8.func_v2(data_020dde0c[mUnk_5d4].mUnk_0c);
                }
                mUnk_5d1 = 1;
            }
        }
    }
}

s32 UnkStruct_02063c04::func_02064164() {
    if (mUnk_5d4 == 0 || mUnk_5cf != 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_02063c04::func_02064184() {
    func_020b6468((Unk02007558 *) func_02006fb8((Unk02006fb8 *) &mUnk_00c));
    func_020b6468((Unk02007558 *) func_02006fb8((Unk02006fb8 *) &mUnk_2bc));
}

void UnkStruct_02063c04::func_020641a4() {
    if (mUnk_004 != 0) {
        func_020b20b0(mUnk_004);
        mUnk_004 = 0;
    }
    if (mUnk_000 != 0) {
        if (mUnk_000 != 0) {
            ::operator delete(mUnk_000);
        }
        mUnk_000 = 0;
    }
}

UnkStruct_02063c04::~UnkStruct_02063c04() {
    func_020641a4();
}

UnkStruct_02063c04::UnkStruct_02063c04(s32 a)
    : mUnk_000(0), mUnk_004(0), mUnk_5b0(0x1000), mUnk_5b4(0), mUnk_5b8(0), mUnk_5bc(0), mUnk_5cc(0), mUnk_5ce(0),
      mUnk_5d0(0), mUnk_5d4(0), mUnk_5d8() {
    Vec4 l = {0xc000, -0xc000, -0x10000, 0x10000};
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    Vec3 t4;
    Vec3 u;
    func_020b1468(&t1, 0, 0, 0x1000);
    func_020b1468(&t2, 0, 0, 0);
    l.x += 0x7d0;
    l.y += 0x7d0;
    t2.y += 0x7d0;
    t1.y += 0x7d0;
    mUnk_56c.mUnk_40 = 2;
    mUnk_56c.mUnk_30 = l.x;
    mUnk_56c.mUnk_34 = l.y;
    mUnk_56c.mUnk_38 = l.z;
    mUnk_56c.mUnk_3c = l.wComponent;
    func_020b49e0(&mUnk_56c, &t1);
    u.x = t2.x;
    u.y = t2.y;
    u.z = t2.z;
    func_020b144c(&mUnk_56c.mUnk_10, &u);
    func_020b1468(&t3, 0, 0, 0x800);
    func_0200702c(&mUnk_00c, &t3);
    func_020b1468(&t4, 0, 0, 0x800);
    func_0200702c(&mUnk_2bc, &t4);
    func_02006fb8((Unk02006fb8 *) &mUnk_00c)->mUnk_00 |= 0x20;
    func_02006fb8((Unk02006fb8 *) &mUnk_2bc)->mUnk_00 |= 0x20;
    func_02063c64(a);
}

u8 *func_02064400(Unk02064420 *a, u32 b) {
    Unk02064694 *p = a->mUnk_00;
    func_02064494();
    if (p != 0) {
        return func_02064688(p, b);
    }
    return 0;
}

#pragma thumb off
