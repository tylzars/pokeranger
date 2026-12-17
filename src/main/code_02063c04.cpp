#include "main/code_02063c04.h"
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
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02007574.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_01ff8000.h"
#include "code_020cbe2c.h"
#include "registers.h"

#pragma thumb on

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static inline s32 func_02063c70_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02063384 *func_02063c04(Unk02063384 *a) {
    *(void **) a = data_020e7e2c;
    *(void **) a = data_020e3fa8;
    *(void **) a = data_020e401c;
    *(void **) a = data_020e4094;
    a->mUnk_10 = data_020e40f8;
    *(void **) a = data_020e4134;
    a->vfunc_20();
    func_020b20cc(a->mUnk_034);
    func_020b20cc(a);
    return a;
}

Unk02063b84::~Unk02063b84() {}

void UnkStruct_02063c04::func_02063c64(s32 a) {
    func_02063c70(a, 0);
}

// non-matching: size, frame: the second parameter is held in r7 (adds r7, r2, #0 at +0x8) where it is stored to sp+0,
// and the allocation call result is stored to sp+0 where it is held in r7; the 60-byte local sits at sp+76, not sp+72;
// 4 bytes larger
void UnkStruct_02063c04::func_02063c70(s32 a, s32 b) {
    FSFile f;
    Unk02007048B *v;
    Vec3 t;
    u8 s[0x20];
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
    } else if (a >= 39) {
        func_02063c64(0);
    } else {
        if (mUnk_5d4 == 0 || func_020d580c(data_020dde0c[mUnk_5d4].mUnk_00, data_020dde0c[a].mUnk_00) != 0) {
            func_020641a4();
            func_020b46d8(&f, data_020dde0c[a].mUnk_00);
            mUnk_008 = func_020b4554(&f);
            {
                UnkStruct_020ad118 g;
                mUnk_004 = func_020b20e8(mUnk_008);
                func_020b44a0(&f, mUnk_004, 0);
                DC_FlushRange(mUnk_004, mUnk_008);
                Unk020b4f84 *p = (Unk020b4f84 *) func_020b2118(0x3c);
                if (p != 0) {
                    u32 n = mUnk_008;
                    void *q = mUnk_004;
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
        func_020d5918(s, data_020e81fc);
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
            func_020b20cc(mUnk_000);
        }
        mUnk_000 = 0;
    }
}

UnkStruct_02063c04::~UnkStruct_02063c04() {
    func_020641a4();
}

// non-matching: regs: the stores at +0x76 to +0x92 keep zero in r1 and the offset in r0, where zero is in r0 and the
// offset in r1; 8 words differ
UnkStruct_02063c04::UnkStruct_02063c04(s32 a)
    : mUnk_000(0), mUnk_004(0), mUnk_5b0(0x1000), mUnk_5b4(0), mUnk_5b8(0), mUnk_5bc(0), mUnk_5cc(0), mUnk_5ce(0),
      mUnk_5d0(0), mUnk_5d4(0), mUnk_5d8(0) {
    Vec4 l = data_020dddfc;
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
