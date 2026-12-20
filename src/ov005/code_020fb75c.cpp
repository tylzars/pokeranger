#include "ov005/code_020fb75c.h"
#include "ov005/code_020fcab0.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020070c8.h"
#include "main/code_020021e8.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"
#include "main/code_02007574.h"
#include "main/code_02006f38.h"
#include "main/code_020b6480.h"
#include "main/code_020b132c.h"
#include "main/code_020b1064.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020b5504.h"
#include "main/code_020b6714.h"
#include "main/code_0201f150.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_0200140c.h"
#include "main/code_020aef18.h"
#include "main/code_0208cca4.h"
#include "main/code_020644a0.h"
#include "main/code_02064494.h"
#include "main/code_0201800c.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_02097f74.h"
#include "main/code_02097160.h"
#include "main/code_020b46d8.h"
#include "main/code_02096594.h"
#include "registers.h"
#include "code_020c4954.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "ov005/code_020fa3a0_ov005.h"
#include "main/code_020194b0.h"
#include "main/code_0201cf54.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b2690.h"
#include "main/code_020b567c.h"
#include "main/code_020147d4.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"

extern UnkStruct_020e89dc data_ov005_020fd780[];
extern u32 data_ov005_020fd8d4[];
extern u8 data_ov005_020fddec[];
extern u8 data_ov005_020fde08[];
extern u8 data_ov005_020fde1c[];
extern u8 data_ov005_020fde38[];
extern u8 data_ov005_020fde4c[];
extern u8 data_ov005_020fde68[];
extern u8 data_ov005_020fde7c[];
extern u8 data_ov005_020fde98[];
extern u8 data_ov005_020fdeac[];
extern u8 data_ov005_020fdec4[];
extern u8 data_ov005_020fdd84[];
extern u8 data_ov005_020fdee0[];

#pragma thumb on

static inline s32 func_020fb75c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fb75c_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov005_020fcab0(UnkStruct_020fcf18 *a) {
    a->mUnk_10->func_ov005_020fc968();
    a->mUnk_14->func_ov005_020fc968();
    a->mUnk_18->func_ov005_020fc968();
}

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

UnkStruct_020fca30::UnkStruct_020fca30(Unk02007048B *b) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 15;
    func_020070c8(this, b);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b0);
    mUnk_84 |= 1;
}

UnkStruct_020fca30::~UnkStruct_020fca30() {}

void UnkStruct_020fca30::func_ov005_020fc9a4() {
    if (mUnk_2b1 > 0) {
        mUnk_2b1--;
        if (mUnk_2b1 == 0) {
            mUnk_84 |= 1;
        }
    }
}

void UnkStruct_020fca30::func_ov005_020fc968() {
    if (mUnk_2b2 != 0) {
        func_020071f8(this, 0, 0, 3, 21, mUnk_2b2, 0);
        func_02007484(this, vfunc_08()[2], 3);
    }
}

void UnkStruct_020fca30::func_ov005_020fc8f0(s8 a, s32 b, s32 c, s32 d, s8 e) {
    Vec3 v;
    mUnk_2b0 = a;
    mUnk_2b1 = e;
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b0);
    if (mUnk_2b1 == 0) {
        mUnk_84 |= 1;
    } else {
        mUnk_84 &= ~1;
    }
    func_020b1468(&v, (b - 128) << 5, (c - 96) << 5, d);
    func_0200702c(this, &v);
}

void func_ov005_020fc8d8() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

UnkStruct_020fc698::UnkStruct_020fc698() {
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 1);
    func_0201f114(&(Unk0201f034 &) *this, 2);
    func_0201f074(&(Unk0201f034 &) *this, 4);
    func_0201f094(&(Unk0201f034 &) *this, 0x10);
    func_0201f0f4(&(Unk0201f034 &) *this, 0x60);
    func_0201f054(&(Unk0201f034 &) *this, 0x100);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    func_020b6714(data_020f5008, 0x55, 1);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 0x10, 0x10);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x110;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x104;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x208;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x310;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ca90(data_020f18bc, 0, 0, 0x4000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0, 0, 0x4000, 0x8000,
                  0x8000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov005_020fc8d8);
}

inline UnkStruct_020fc698::~UnkStruct_020fc698() {}

inline UnkStruct_0202b5b0::~UnkStruct_0202b5b0() {}

inline UnkStruct_0202b57c::~UnkStruct_0202b57c() {
    data_020f3988 = 0;
}

inline UnkStruct_020636ac::UnkStruct_020636ac(u32 a) : UnkStruct_020aee8cB(a), UnkStruct_02000dd8((u32 *) mUnk_00, a) {}

inline UnkStruct_020636ac::~UnkStruct_020636ac() {}

inline UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

inline UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

UnkStruct_020fbf4c::UnkStruct_020fbf4c()
    : mUnk_158(0x3d000), mUnk_190(0), mUnk_1194(0), mUnk_1198(0), mUnk_119c(0), mUnk_11c4(0) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *x;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    Unk020aef18E l(&mUnk_158);
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov005_020fde4c);
    mUnk_1194 = (u8 *) func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1194, 0);
    DC_FlushRange(mUnk_1194, func_020b4554(&f));
    func_020b5148(&u, mUnk_1194, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fde68);
    func_0202b6f4((Unk0202ba08 *) &mUnk_119c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_119c, mUnk_194);
    func_0202b5c8((Unk0202ba08 *) &mUnk_119c, 5, 0x4000, 0x100, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_119c, x, 5, 0, 0);
    func_020b45b8(&f, data_ov005_020fde7c);
    mUnk_1198 = (u8 *) func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1198, 0);
    DC_FlushRange(mUnk_1198, func_020b4554(&f));
    func_020b5148(&u, mUnk_1198, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fde98);
    func_0202b6f4((Unk0202ba08 *) &mUnk_11c4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_11c4, mUnk_194 + 0x800);
    func_0202b5c8((Unk0202ba08 *) &mUnk_11c4, 7, 0x8000, 0xc0, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_11c4, x, 7, 0, 0);
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
        func_020b45b8(&f, data_ov005_020fdeac);
    } else {
        func_020b45b8(&f, data_ov005_020fdec4);
    }
    mUnk_11ec = (u8 *) func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_11ec, 0);
    DC_FlushRange(mUnk_11ec, func_020b4554(&f));
    func_020b5148(&u, mUnk_11ec, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_11f0 = new Unk020295fc(32);
    func_0202a088(mUnk_11f0, (s32) x, 2, 1);
    func_0202a148(mUnk_11f0, 0);
    func_02029ee4(mUnk_11f0, 1);
    func_02029f10(mUnk_11f0, 204, 115);
    func_02029f1c(mUnk_11f0, 1);
    func_020b45b8(&f, data_ov005_020fdee0);
    mUnk_11f4 = (u8 *) func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_11f4, 0);
    DC_FlushRange(mUnk_11f4, func_020b4554(&f));
    func_020b5148(&u, mUnk_11f4, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_11f8 = new Unk020295fc(32);
    func_0202a088(mUnk_11f8, (s32) x, 1, 1);
    func_0202a148(mUnk_11f8, 0);
    func_02029ee4(mUnk_11f8, 0);
    func_02029f10(mUnk_11f8, 223, 18);
    func_02029f1c(mUnk_11f8, 1);
    func_ov005_020fbdbc(31);
    if (func_020fb75c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020fbf4c::~UnkStruct_020fbf4c() {
    func_020b1074(1, 0);
    if (mUnk_1194 != 0) {
        func_020b20b0(mUnk_1194);
    }
    if (mUnk_1198 != 0) {
        func_020b20b0(mUnk_1198);
    }
    if (mUnk_11ec != 0) {
        func_020b20b0(mUnk_11ec);
    }
    if (mUnk_11f4 != 0) {
        func_020b20b0(mUnk_11f4);
    }
    if (mUnk_11f0 != 0) {
        if (mUnk_11f0 != 0) {
            mUnk_11f0->vfunc_04();
        }
    }
    if (mUnk_11f8 != 0) {
        if (mUnk_11f8 != 0) {
            mUnk_11f8->vfunc_04();
        }
    }
    if (mUnk_190 != 0) {
        delete mUnk_190;
    }
    func_020644b8(func_02064494());
}

UnkStruct_0201e8d0B *UnkStruct_020fbf4c::func_v118() {
    volatile u32 a;
    u32 b;
    u32 c;
    s32 d;
    func_02098b48(&mUnk_ec);
    b = (u32) &mUnk_158;
    a = func_0200140c((u32 *) data_020f1864, &b);
    d = mUnk_190->func_v2();
    c = a;
    func_0200140c((u32 *) data_020f1864, &c);
    if (d != mUnk_190->func_v6()) {
        if (d == 26) {
            func_02018058(data_020f18ac);
            return (UnkStruct_0201e8d0B *) data_020f18f8;
        }
        func_ov005_020fbdbc(d);
    }
    return 0;
}

void UnkStruct_020fbf4c::func_v119() {
    mUnk_190->func_v3();
}

void UnkStruct_020fbf4c::func_ov005_020fbdbc(s32 a) {
    Unk0208ccecB u;
    func_0208ccec(&u);
    if (mUnk_190 != 0) {
        mUnk_190->func_v8((Unk020700dc *) &u);
        delete mUnk_190;
    }
    {
        Unk020aef18E l(&mUnk_158);
        switch (a) {
            case 31:
                mUnk_190 = (UnkStruct_020fbf4cC *) new UnkStruct_020fa3a0(*(Unk020737c8D *) &u);
                break;
            case 32:
                mUnk_190 = (UnkStruct_020fbf4cC *) new UnkStruct_020fb264(*(Unk020737c8D *) &u);
                break;
            case 33:
                mUnk_190 = (UnkStruct_020fbf4cC *) new UnkStruct_020faa88(*(Unk020737c8D *) &u);
                break;
            case 34:
                mUnk_190 = (UnkStruct_020fbf4cC *) new UnkStruct_020fa4b0(*(Unk020737c8D *) &u);
                break;
        }
    }
}

UnkStruct_020fba4c::UnkStruct_020fba4c(const Unk020737c8D &a)
    : UnkStruct_02071058(a), mUnk_15e8(0), mUnk_15ec(0), mUnk_15f0(0), mUnk_1618(0) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *q;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov005_020fddec);
    mUnk_15e8 = func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_15e8, 0);
    DC_FlushRange(mUnk_15e8, func_020b4554(&f));
    func_020b5148(&u, mUnk_15e8, func_020b4554(&f));
    q = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fde08);
    q->mUnk_04->mUnk_04 = 0x20;
    func_0202b6f4((Unk0202ba08 *) &mUnk_15f0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_15f0, mUnk_05e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_15f0, 2, 0x8000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_15f0, q, 2, 0, 0);
    func_020b45b8(&f, data_ov005_020fde1c);
    mUnk_15ec = func_020b20e8(func_020fb75c_inline2(&f, 1));
    func_020b44a0(&f, mUnk_15ec, 0);
    DC_FlushRange(mUnk_15ec, func_020b4554(&f));
    func_020b5148(&u, mUnk_15ec, func_020b4554(&f));
    q = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fde38);
    func_0202b6f4((Unk0202ba08 *) &mUnk_1618, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1618, mUnk_0de8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_1618, 3, 0x8000, 0xc0, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1618, q, 3, 0, 0);
    func_ov005_020fb75c();
    func_020202dc(this, 30);
    func_02020294(this, 30);
    if (func_020fb75c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020fba4c::~UnkStruct_020fba4c() {
    if (mUnk_15e8 != 0) {
        func_020b20b0(mUnk_15e8);
    }
    if (mUnk_15ec != 0) {
        func_020b20b0(mUnk_15ec);
    }
}

s32 UnkStruct_020fba4c::func_v2() {
    return func_v26();
}

void UnkStruct_020fba4c::func_ov005_020fb75c() {
    s32 i = 0;
    s32 a24 = 0;
    s32 a32 = 0;
    s32 a40 = 0;
    s32 a48 = 0;
    s32 a44 = 1;
    s32 a52 = 1;
    s32 a56 = 0;
    s32 a60 = 0;
    s32 a64 = 0;
    u16 m = 1;
    FSFile f;
    FSFile f2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *e2;
    UnkStruct_020e89dc *h2;
    Unk02096248B *r;
    Unk02096248B *r2;
    s32 s;
    s32 s2;
    s32 j;
    s32 n;
    u32 n2;
    const u8 *u;
    u16 *x;
    for (i = 0; i < 8; i++) {
        func_02096610(&mUnk_05c4, 22, 2, mUnk_0044);
        g = data_020f4fd0;
        if (g->mUnk_00 == 0) {
            e = data_ov005_020fd780;
            for (j = a24; j < 1; j++) {
                h = &data_ov005_020fd780[j];
                if (h->mUnk_00 == 0) {
                    e = h;
                    break;
                }
            }
            r = func_020b2118(12);
            if (r != 0) {
                u8 b = e->mUnk_0d;
                s = e->mUnk_08;
                u = e->mUnk_04;
                r->mUnk_08 = e->mUnk_0c;
                r->mUnk_09 = b;
                func_020b46d8(&f, u);
                n = func_020b4554(&f);
                r->mUnk_00 = (u8 *) func_020b20e8(n);
                func_020b44a0(&f, r->mUnk_00, a32);
                DC_FlushRange(r->mUnk_00, n);
                func_020b45b8(&f, (u8 *) s);
                n2 = func_020b4554(&f);
                r->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f, r->mUnk_04, a40);
                DC_FlushRange(r->mUnk_04, n2);
                if ((f.mStat & 0x10) != 0 ? a44 : a48) {
                    FS_CloseFile(&f);
                }
            }
            g->mUnk_00 = r;
        }
        func_02096468(&mUnk_05c4, g->mUnk_00);
        func_02096608(&mUnk_05c4, a52, 2, a56);
        mUnk_05c4.mUnk_00 &= ~2;
        x = func_02097f74(data_020f474c, 21, data_ov005_020fd8d4[i]);
        func_020965f8(&mUnk_05c4, 2, a60);
        func_020965e8(&mUnk_05c4, a64, 3);
        func_02096524(&mUnk_05c4);
        func_020965c8(&mUnk_05c4, x);
        DC_FlushRange(mUnk_05c4.mUnk_04, mUnk_05c4.mUnk_08);
        u32 *w = mUnk_05c4.mUnk_04;
        func_020c4a8c(w, m * 32 + func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_15f0)),
                      mUnk_05c4.mUnk_08);
        m += 44;
    }
    func_02096610(&mUnk_05c4, 9, 2, mUnk_0044);
    g2 = data_020f4fd0;
    if (g2->mUnk_00 == 0) {
        e2 = data_ov005_020fd780;
        for (j = 0; j < 1; j++) {
            h2 = &data_ov005_020fd780[j];
            if (h2->mUnk_00 == 0) {
                e2 = h2;
                break;
            }
        }
        r2 = func_020b2118(12);
        if (r2 != 0) {
            u8 b = e2->mUnk_0d;
            s2 = e2->mUnk_08;
            u = e2->mUnk_04;
            r2->mUnk_08 = e2->mUnk_0c;
            r2->mUnk_09 = b;
            func_020b46d8(&f2, u);
            n = func_020b4554(&f2);
            r2->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f2, r2->mUnk_00, 0);
            DC_FlushRange(r2->mUnk_00, n);
            func_020b45b8(&f2, (u8 *) s2);
            n2 = func_020b4554(&f2);
            r2->mUnk_04 = (u8 *) func_020b20e8(n2);
            func_020b44a0(&f2, r2->mUnk_04, 0);
            DC_FlushRange(r2->mUnk_04, n2);
            if (func_020fb75c_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = r2;
    }
    func_02096468(&mUnk_05c4, g2->mUnk_00);
    func_020965f8(&mUnk_05c4, 2, 0);
    func_020965e8(&mUnk_05c4, 0, 3);
    func_02096524(&mUnk_05c4);
    func_020965c8(&mUnk_05c4, (u16 *) ((u8 *) &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]] + 2));
    DC_FlushRange(mUnk_05c4.mUnk_04, mUnk_05c4.mUnk_08);
    {
        u32 *w = mUnk_05c4.mUnk_04;
        func_020c4a8c(w, m * 32 + func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_15f0)),
                      mUnk_05c4.mUnk_08);
    }
}
