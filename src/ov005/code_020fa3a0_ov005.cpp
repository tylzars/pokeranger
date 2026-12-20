#include "ov005/code_020fa3a0_ov005.h"
#include "ov005/code_020fcab0.h"
#include "ov005/code_020fcac8.h"
#include "ov005/code_020fd08c.h"
#include "ov005/code_020fd148.h"
#include "ov005/code_020fd190.h"
#include "ov005/code_020fd468.h"
#include "ov005/code_020fd4a0.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_020b132c.h"
#include "main/code_020b494c.h"
#include "main/code_020201f0.h"
#include "main/code_020202dc.h"
#include "main/code_02001af4.h"
#include "main/code_02007010.h"
#include "main/code_020020d4.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202b678.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02074ad4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e938.h"
#include "main/code_0208eb20.h"
#include "main/code_0209abc0.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_02099c90.h"
#include "main/code_02099cc0.h"
#include "main/code_0209a3a8.h"
#include "main/code_02097e5c.h"
#include "main/code_02097e70.h"
#include "main/code_02097f74.h"
#include "main/code_020194b0.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_0206facc.h"
#include "main/code_020147d4.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020756c4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"

extern u8 data_ov005_020fdd68[];
extern u8 data_ov005_020fdd84[];
extern u8 data_ov005_020fdd94[];
extern u8 data_ov005_020fddac[];
extern u8 data_ov005_020fddbc[];
extern u8 data_ov005_020fddd8[];
extern Unk0209a610B data_ov005_020fd678;
extern Unk0209a610B data_ov005_020fd684;
extern Unk0209a610B data_ov005_020fd6a0;
extern Unk0209a610B data_ov005_020fd6ac;

struct Unk020fd6c4 {
    /* 00 */ const u8 *mUnk_00;
    /* 04 */ const u8 *mUnk_04;
};
extern Unk020fd6c4 data_ov005_020fd6c4[];

#pragma thumb on

static inline s32 func_020fa3a0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fa3a0_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

s32 UnkStruct_020fa3a0::func_v26() {
    if (mUnk_1644 == 0) {
        if (mUnk_1640 != 0) {
            mUnk_1640--;
        } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0 ||
                   (func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
            mUnk_0004.func_v2(33);
            func_v4();
        }
    } else if (func_v5() != 0) {
        return 32;
    }
    return 31;
}

s32 UnkStruct_020fa3a0::func_v5() {
    return func_02020278(this);
}

void UnkStruct_020fa3a0::func_v4() {
    func_02020214(this, 10);
    mUnk_1644 = 1;
}

UnkStruct_020fb264::UnkStruct_020fb264(const Unk020737c8D &a)
    : UnkStruct_02071058(a), mUnk_1044(0), mUnk_1048(0), mUnk_104c(0), mUnk_1074(0), mUnk_109c(0), mUnk_10a0(7),
      mUnk_1128(0), mUnk_112c(600), mUnk_114e(0), mUnk_114f(0) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    func_020b6714(data_020f5008, 87, 0);
    vu16 z = 0;
    MIi_CpuClear16(z, mUnk_112e, 32);
    func_ov005_020fadd4(0);
    Unk0209a3a8 s;
    s.mUnk_00 = 2;
    s.mUnk_04 = 12;
    s.mUnk_08 = 5;
    s.mUnk_0c = 10;
    s.mUnk_10 = 2;
    Unk0209a610B t = data_ov005_020fd678;
    s.mUnk_14 = t;
    Unk0209a610B u = data_ov005_020fd684;
    s.mUnk_20 = u;
    s.mUnk_2c = 0;
    s.mUnk_30 = 0;
    mUnk_109c = ::new (func_020b2118(0x10c)) UnkStruct_0209a610(&s);
    func_02099c90(mUnk_109c, 1, 0);
    UnkStruct_0209a610 *p = mUnk_109c;
    p->mUnk_57 = 1;
    p->mUnk_58 = 0;
    mUnk_109c->mUnk_8e = 0;
    UnkStruct_0209a610 *q = mUnk_109c;
    q->mUnk_f4 = 0;
    q->mUnk_f6 = 0;
    func_02097e5c(mUnk_109c, data_ov005_020fd6ac);
    mUnk_109c->func_v0();
    func_02097ed8(mUnk_109c, 0);
    mUnk_10c8.mUnk_40 = 2;
    mUnk_10c8.mUnk_30 = data_ov005_020fd690.mUnk_00;
    mUnk_10c8.mUnk_34 = data_ov005_020fd690.mUnk_04;
    mUnk_10c8.mUnk_38 = data_ov005_020fd690.mUnk_08;
    mUnk_10c8.mUnk_3c = data_ov005_020fd690.mUnk_0c;
    Vec3 v;
    Vec3 w;
    Vec3 y;
    Vec3 x;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_10c8, &v);
    func_020b1468(&w, 0, 0, 0);
    x.x = w.x;
    x.y = w.y;
    x.z = w.z;
    func_020b144c(&mUnk_10c8.mUnk_10, &x);
    func_020b1468(&y, -0x800, 0x400, 0x400);
    mUnk_1128 = new UnkStruct_020fd230(data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000);
    mUnk_1128->mUnk_84 &= ~1;
    func_0200702c(mUnk_1128, &y);
    mUnk_1128->mUnk_2a0.mUnk_0f &= ~1;
    func_ov005_020fd08c(mUnk_1128, 0);
    func_020202dc(this, 10);
}

UnkStruct_020fb264::~UnkStruct_020fb264() {
    if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
        UnkStruct_0209a610 *p = mUnk_109c;
        if (p != 0) {
            p->UnkStruct_0209a610::~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
    if (mUnk_1128 != 0) {
        delete mUnk_1128;
    }
    if (mUnk_1044 != 0) {
        func_020b20b0(mUnk_1044);
    }
    if (mUnk_1048 != 0) {
        func_020b20b0(mUnk_1048);
    }
    func_020b6714(data_020f5008, 87, 2);
}

// non-matching: regs, order: the loop that stores 16 halfwords: the base is r3 and the pointer to the +0x112e member is
// r0, with the store as strh [r1, #2]; here the base is r0 and that pointer r1, with an adds #2 before strh [r0, r2];
// the last strh uses r1 and [r0, #32] where it uses r0 and [r3, #32]; 10 words differ
s32 UnkStruct_020fb264::func_v2() {
    if (mUnk_114f != 0) {
        if (func_v5() != 0) {
            return 33;
        }
        return 32;
    }
    if (mUnk_1128 != 0) {
        switch (mUnk_1128->mUnk_2cc) {
            case 0:
                mUnk_112c--;
                if (mUnk_112c == 0) {
                    mUnk_112c = 600;
                    func_ov005_020fd08c(mUnk_1128, 1);
                }
                break;
            case 1:
                if (func_020020d4(&mUnk_1128->mUnk_2a0, mUnk_1128->mUnk_30) != 0) {
                    func_ov005_020fd08c(mUnk_1128, 0);
                }
                break;
        }
        func_ov005_020fd190(mUnk_1128);
    }
    s32 r = func_ov005_020fcac8(&mUnk_10a0, mUnk_112e);
    switch (mUnk_114e) {
        case 0:
            if (func_02020278(this) != 0) {
                mUnk_10a0.mUnk_23 = 1;
                mUnk_114e = 1;
            }
            break;
        case 1:
            if (r != 0) {
                if (mUnk_112e[0] == 0) {
                    u16 *p;
                    s32 i;
                    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                        p = func_02097f74(data_020f474c, 21, 0xce0011);
                    } else {
                        p = func_02097f74(data_020f474c, 21, 0xce0012);
                    }
                    for (i = 0; p[i] != 0; i++) {
                        mUnk_112e[i] = p[i];
                    }
                    mUnk_10a0.mUnk_21 = 6;
                }
                u16 *q = mUnk_112e;
                Unk020194b0 *e = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                s32 j;
                for (j = 0; j < 16; j++) {
                    *OFFSET_PTR(u16, e, j * 2 + 2) = *q++;
                }
                *OFFSET_PTR(u16, e, 32) = 0;
                func_ov005_020fd08c(mUnk_1128, 2);
                mUnk_10a0.mUnk_23 = 0;
                mUnk_114e = 2;
            }
            if (mUnk_10a0.mUnk_25 != 0) {
                func_ov005_020fadd4(mUnk_10a0.mUnk_22);
                mUnk_112c = 600;
            }
            if (mUnk_10a0.mUnk_24 != 0) {
                mUnk_109c->func_v0();
                if (mUnk_112e[0] != 0) {
                    func_02099e3c(mUnk_109c, (s32) mUnk_112e);
                    func_02097e5c(mUnk_109c, data_ov005_020fd6a0);
                }
                mUnk_112c = 600;
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_1128->mUnk_2a0, mUnk_1128->mUnk_30) != 0) {
                mUnk_1128->mUnk_2a0.mUnk_0f |= 1;
                func_v4();
            }
            break;
        default:
            break;
    }
    return 32;
}

void UnkStruct_020fb264::func_v3() {
    if (mUnk_10c8.func_v0() != 0) {
        if (mUnk_1128 != 0) {
            func_ov005_020fd148(mUnk_1128);
        }
        func_ov005_020fcab0(&mUnk_10a0);
        mUnk_10c8.func_v1();
    }
}

s32 UnkStruct_020fb264::func_v5() {
    return func_02020278(this);
}

void UnkStruct_020fb264::func_v4() {
    func_02020214(this, 10);
    mUnk_114f = 1;
}

// non-matching: order: the branch after the second call to func_020b4554 is bls.n at +0xcc where it is beq.n; 1 word
// differs
void UnkStruct_020fb264::func_ov005_020fadd4(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    u32 n;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_1044 == 0) {
        func_020b45b8(&f, data_ov005_020fdd94);
        mUnk_1044 = func_020b20e8(func_020fa3a0_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1044, 0);
        DC_FlushRange(mUnk_1044, func_020b4554(&f));
        func_020b5148(&u, mUnk_1044, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fddac);
        func_0202b6f4((Unk0202ba08 *) &mUnk_104c, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_104c, pad_0042);
        func_0202b5c8((Unk0202ba08 *) &mUnk_104c, 2, 0x2c00, 32, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_104c, p, 2, 0, 0);
    }
    if (mUnk_1048 == 0) {
        n = 0;
        if (func_020b45b8(&f, data_ov005_020fd6c4[0].mUnk_00) != 0) {
            if (func_020b4554(&f) > 0) {
                n = func_020b4554(&f);
            }
        }
        mUnk_1048 = func_020b20e8(((n >> 2) + 1) << 2);
    }
    func_020b45b8(&f, data_ov005_020fd6c4[a].mUnk_00);
    func_020b44a0(&f, mUnk_1048, 0);
    DC_FlushRange(mUnk_1048, func_020b4554(&f));
    func_020b5148(&u, mUnk_1048, func_020b4554(&f));
    Unk0202ba08B *q = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fd6c4[a].mUnk_04);
    q->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_1074, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1074, pad_0042 + 0x800);
    func_0202b5c8((Unk0202ba08 *) &mUnk_1074, 3, 0x8000, 128, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1074, q, 3, 0, 0);
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 1) {
        s32 t = (s32) q->mUnk_08->mUnk_00;
        func_020b6674(data_020f5008, 54, t + 32, (*func_0202b678((Unk0202ba08 *) &mUnk_1074))->mUnk_00, 32);
    }
    if (func_020fa3a0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020faa88::UnkStruct_020faa88(const Unk020737c8D &a)
    : UnkStruct_02071058(a), mUnk_1044(0), mUnk_1048(0), mUnk_104c(0), mUnk_1074(0), mUnk_109c(0), mUnk_10a0(0, 2),
      mUnk_1174(0), mUnk_1178(0) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    func_020b6714(data_020f5008, 87, 0);
    func_ov005_020fa6fc();
    mUnk_1110.mUnk_40 = 2;
    mUnk_1110.mUnk_30 = data_ov005_020fd690.mUnk_00;
    mUnk_1110.mUnk_34 = data_ov005_020fd690.mUnk_04;
    mUnk_1110.mUnk_38 = data_ov005_020fd690.mUnk_08;
    mUnk_1110.mUnk_3c = data_ov005_020fd690.mUnk_0c;
    Vec3 v;
    Vec3 w;
    Vec3 y;
    Vec3 x;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_1110, &v);
    func_020b1468(&w, 0, 0, 0);
    x.x = w.x;
    x.y = w.y;
    x.z = w.z;
    func_020b144c(&mUnk_1110.mUnk_10, &x);
    mUnk_1170 = new UnkStruct_020fd4a8(data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000);
    func_020b1468(&y, 0, -0x3e0, 0x400);
    func_0200702c(mUnk_1170, &y);
    func_020202dc(this, 10);
}

UnkStruct_020faa88::~UnkStruct_020faa88() {
    if (mUnk_1044 != 0) {
        func_020b20b0(mUnk_1044);
    }
    if (mUnk_1048 != 0) {
        func_020b20b0(mUnk_1048);
    }
    if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
        UnkStruct_0209a610 *p = mUnk_109c;
        if (p != 0) {
            p->UnkStruct_0209a610::~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
    if (mUnk_1170 != 0) {
        delete mUnk_1170;
    }
    func_020b6714(data_020f5008, 87, 2);
}

s32 UnkStruct_020faa88::func_v2() {
    func_ov005_020fd4a0(mUnk_1170);
    func_0208ea0c(&mUnk_10a0);
    switch (mUnk_1178) {
        case 0:
            if (func_02020278(this) != 0) {
                mUnk_109c = func_0209ac38(6, 0xce0003, 0, 0, 0, 0);
                func_02099b40(mUnk_109c, 2);
                UnkStruct_0209a610 *q = mUnk_109c;
                q->mUnk_f4 = 0;
                q->mUnk_f6 = 0;
                mUnk_1178 = 1;
            }
            break;
        case 1:
            if (func_0209ac08(6) == 0) {
                func_0208ee58(&mUnk_10a0, 28, 128, 96, 30, 0);
                mUnk_1178 = 2;
            }
            break;
        case 2: {
            s32 r = func_ov005_020fa66c(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_0004.func_v2(33);
                    mUnk_1178 = 3;
                    func_0208e938(&mUnk_10a0, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_1174 = 34;
                    break;
                case 15:
                    mUnk_0004.func_v2(32);
                    mUnk_1178 = 3;
                    func_0208e938(&mUnk_10a0, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_1174 = 32;
                    break;
            }
            break;
        }
        case 3:
            if (func_0208e8e8(&mUnk_10a0) == 0) {
                func_0209abe0(6);
                func_v4();
            }
            break;
        case 4:
            if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
                UnkStruct_0209a610 *p = mUnk_109c;
                if (p != 0) {
                    p->UnkStruct_0209a610::~UnkStruct_0209a610();
                    func_020b20cc(p);
                }
            }
            if (func_v5() != 0) {
                return mUnk_1174;
            }
            break;
    }
    return 33;
}

void UnkStruct_020faa88::func_v3() {
    if (mUnk_1110.func_v0() != 0) {
        if (mUnk_1170 != 0) {
            func_ov005_020fd468(mUnk_1170);
        }
        mUnk_1110.func_v1();
    }
}

s32 UnkStruct_020faa88::func_v5() {
    return func_02020278(this);
}

void UnkStruct_020faa88::func_v4() {
    func_02020214(this, 10);
    mUnk_1178 = 4;
}

void UnkStruct_020faa88::func_ov005_020fa6fc() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_1044 == 0) {
        func_020b45b8(&f, data_ov005_020fdd94);
        mUnk_1044 = func_020b20e8(func_020fa3a0_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1044, 0);
        DC_FlushRange(mUnk_1044, func_020b4554(&f));
        func_020b5148(&u, mUnk_1044, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fddac);
        func_0202b6f4((Unk0202ba08 *) &mUnk_104c, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_104c, pad_0042);
        func_0202b5c8((Unk0202ba08 *) &mUnk_104c, 2, 0x2c00, 32, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_104c, p, 2, 0, 0);
    }
    if (mUnk_1048 == 0) {
        func_020b45b8(&f, data_ov005_020fddbc);
        mUnk_1048 = func_020b20e8(func_020fa3a0_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1048, 0);
        DC_FlushRange(mUnk_1048, func_020b4554(&f));
        func_020b5148(&u, mUnk_1048, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fddd8);
        func_0202b6f4((Unk0202ba08 *) &mUnk_1074, 0x400);
        func_0202b688((Unk0202ba08 *) &mUnk_1074, pad_0042 + 0x800);
        func_0202b5c8((Unk0202ba08 *) &mUnk_1074, 3, 0x8000, 128, 0x400);
        func_0202b708((Unk0202ba08 *) &mUnk_1074, p, 3, 0, 0);
    }
    if (func_020fa3a0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_020faa88::func_ov005_020fa66c(s32 a, s32 b) {
    if (func_0208e8bc(&mUnk_10a0) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_0208ea70(&mUnk_10a0, a, b);
            if (r != -1) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && mUnk_10a0.mUnk_6c == 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                return 14;
            }
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                return 15;
            }
        }
    }
    return -1;
}

UnkStruct_020fa4b0::UnkStruct_020fa4b0(const Unk020737c8D &a) : UnkStruct_020fba4c(a) {
    Unk020b4f84 u;
    FSFile f;
    s32 x;
    mUnk_1658 = 120;
    mUnk_165c = 0;
    mUnk_1660 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov005_020fdd68);
    mUnk_1640 = func_020b20e8(func_020fa3a0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1640, 0);
    DC_FlushRange(mUnk_1640, func_020b4554(&f));
    func_020b5148(&u, mUnk_1640, func_020b4554(&f));
    x = (s32) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_1644 = new Unk020295fc(64);
    func_0202a088(mUnk_1644, x, 1, 1);
    func_0202a148(mUnk_1644, 0);
    func_02029ee4(mUnk_1644, 3);
    func_02029f10(mUnk_1644, 210, 148);
    func_02029f5c(mUnk_1644, 1);
    func_020202dc(this, 10);
    if (func_020fa3a0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020fa4b0::~UnkStruct_020fa4b0() {
    if (mUnk_1640 != 0) {
        func_020b20b0(mUnk_1640);
    }
    if (mUnk_1644 != 0) {
        if (mUnk_1644 != 0) {
            mUnk_1644->vfunc_04();
        }
    }
}

s32 UnkStruct_020fa4b0::func_v26() {
    if (mUnk_1660 == 0) {
        switch (mUnk_165c) {
            case 0:
                mUnk_1658--;
                if (mUnk_1658 == 0) {
                    mUnk_165c = 1;
                    mUnk_1658 = 120;
                    func_02029f5c(mUnk_1644, 0);
                    mUnk_1648.func_v2(107);
                }
                break;
            case 1:
                mUnk_1658--;
                if (mUnk_1658 == 0) {
                    func_v4();
                }
                break;
        }
    } else if (func_v5() != 0) {
        return 26;
    }
    return 34;
}

s32 UnkStruct_020fa4b0::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_020fa4b0::func_v4() {
    func_02020214(this, 30);
    func_020201f0(this, 30);
    mUnk_1660 = 1;
}

s32 UnkStruct_020fa4b0::func_v6() {
    return 34;
}

void UnkStruct_020fba4c::func_v3() {}

s32 UnkStruct_020faa88::func_v6() {
    return 33;
}

s32 UnkStruct_020fb264::func_v6() {
    return 32;
}

s32 UnkStruct_020fa3a0::func_v6() {
    return 31;
}

inline UnkStruct_020fa3a0::~UnkStruct_020fa3a0() {}
