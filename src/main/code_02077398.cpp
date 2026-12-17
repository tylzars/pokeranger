#include "main/code_02077398.h"
#include "main/code_02074ad4.h"
#include "main/code_02006e80.h"
#include "main/code_020701e4.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ab4.h"
#include "main/code_02029e84.h"
#include "main/code_0202a074.h"
#include "main/code_0202a088.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_02019288.h"
#include "main/code_0207018c.h"
#include "main/code_02065b34.h"
#include "main/code_02065c30.h"
#include "main/code_02065d68.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b61c.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_020878ac.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6714.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "main/code_02075fcc.h"

#pragma thumb on

static inline u32 func_02077398_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02077398_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 UnkStruct_02077694::func_v2() {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 a;
    func_0208ea0c(&t->mUnk_3cd8);
    func_0208ea0c(&t->mUnk_3d48);
    t->mUnk_3c34.func_02078718();
    t->mUnk_3c5c.func_02078718();
    t->mUnk_3c94.func_02078718();
    t->mUnk_3cc6 += 1;
    if (t->mUnk_3cc6 >= 15) {
        t->mUnk_3cc6 = 0;
        t->mUnk_3cc7 += 1;
        if (t->mUnk_3cc7 >= 16) {
            t->mUnk_3cc7 = 0;
        }
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bc8, 5, *t->mUnk_3c2c + (t->mUnk_3cc7 << 5), 32);
    }
    func_02076424(this);
    switch (t->mUnk_3dc4) {
        case 0:
            func_02076984(this);
            func_0207675c(this);
            if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]], 12) == 0) {
                mUnk_0033 = 0;
            }
            func_0208cc78((UnkStruct_02074ad4 *) this, 10);
            t->mUnk_3dc4 = 1;
        case 1:
            func_02076adc(this);
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                a = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                t->mUnk_3dbc = a;
                switch (t->mUnk_3dbc) {
                    case 19:
                    case 21:
                    case 23:
                    case 24:
                        data_020f18c8->vfunc_80(0);
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 5, 5, 2, 4, 4);
                        t->mUnk_3dc4 = 2;
                        func_0208cca4(this, 0, 1, 8, 0);
                        t->mUnk_3dc0 = 16;
                        func_02065d68(data_020f458c, 16, 11, 5, 127);
                        func_02065ccc(data_020f458c, 16);
                        break;
                    case 18:
                    case 22:
                        t->mUnk_3dc4 = 2;
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 4, 4, 2, 10, 5);
                        data_020f18c8->vfunc_81(0);
                        break;
                    case 20:
                        break;
                }
                if (func_v18() != 0) {
                    a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    if (a == 34) {
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                    }
                }
                a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (a) {
                    case 14:
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        t->mUnk_3db8 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 2:
            if (func_v5() != 0) {
                if (t->mUnk_3dc0 != 0) {
                    return t->mUnk_3dc0;
                }
            }
            break;
    }
    return 20;
}

// non-matching: size: after the last member destructor call the tail is ldr r0, [pc] (data_020eb7b8) / str r0, [r4, #0]
// / adds r0, r4, #4 / bl / adds r0, r4, #0 / bl func_02020470; here it is adds r0, r4, #0 / bl, one call to the base
// destructor; 12 bytes smaller
UnkStruct_02077694::~UnkStruct_02077694() {
    Unk02077694C *t = (Unk02077694C *) this;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (t->mUnk_3c20 != 0) {
        func_020b20b0(t->mUnk_3c20);
    }
    if (t->mUnk_3c1c != 0) {
        func_020b20b0(t->mUnk_3c1c);
    }
    if (t->mUnk_3c18 != 0) {
        func_020b20b0(t->mUnk_3c18);
    }
    if (t->mUnk_3b68 != 0) {
        func_020b20b0(t->mUnk_3b68);
    }
    if (t->mUnk_3b70 != 0) {
        func_020b20b0(t->mUnk_3b70);
    }
    if (t->mUnk_3b74 != 0) {
        func_020b20b0(t->mUnk_3b74);
    }
    if (t->mUnk_3b6c != 0) {
        func_020b20b0(t->mUnk_3b6c);
    }
    func_020b66c8(data_020f5008, 127, 0, 4);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    t->mUnk_3d48.UnkStruct_0208eebc::~UnkStruct_0208eebc();
    t->mUnk_3cd8.UnkStruct_0208eebc::~UnkStruct_0208eebc();
    t->mUnk_3c94.UnkStruct_020780b4::~UnkStruct_020780b4();
    t->mUnk_3c5c.UnkStruct_02078384::~UnkStruct_02078384();
    t->mUnk_3c34.UnkStruct_02078580::~UnkStruct_02078580();
    t->mUnk_3bf0.Unk0202c330::~Unk0202c330();
    t->mUnk_3bc8.Unk0202c330::~Unk0202c330();
    t->mUnk_3ba0.Unk0202c330::~Unk0202c330();
    t->mUnk_3b78.Unk0202c330::~Unk0202c330();
    t->mUnk_1344.Unk02096248::~Unk02096248();
}

// non-matching: size: each of the 13 constructor calls on members (placement new) is preceded by cmp r0, #0 / beq;
// the calls follow adds r0, r5, r0 directly; 46 bytes larger
Unk020f4724B *func_02077980(Unk020f4724B *a, s32 *b) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02077694C *t = (Unk02077694C *) a;
    func_02020474(a);
    *(void **) a = data_020eb7b8;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8((s32) b);
    *OFFSET_PTR(Unk02077980B, a, 0x14) = *(Unk02077980B *) b;
    ((UnkStruct_02071058 *) a)->mUnk_0038 = 0;
    ((UnkStruct_02071058 *) a)->mUnk_003c = 0;
    ((UnkStruct_02071058 *) a)->mUnk_0040 = 0;
    *(void **) a = data_020e9608;
    new (&t->mUnk_1344) Unk02096248;
    t->mUnk_3b68 = 0;
    t->mUnk_3b6c = 0;
    t->mUnk_3b70 = 0;
    t->mUnk_3b74 = 0;
    new (&t->mUnk_3b78) Unk0202c330(0);
    new (&t->mUnk_3ba0) Unk0202c330(0);
    new (&t->mUnk_3bc8) Unk0202c330(0);
    new (&t->mUnk_3bf0) Unk0202c330(0);
    t->mUnk_3c18 = 0;
    t->mUnk_3c1c = 0;
    t->mUnk_3c20 = 0;
    t->mUnk_3c24 = 0;
    t->mUnk_3c28 = 0;
    t->mUnk_3c2c = 0;
    t->mUnk_3c30 = 0;
    new (&t->mUnk_3c34) UnkStruct_02078580(80, -27);
    new (&t->mUnk_3c5c) UnkStruct_02078384(0x138, 127);
    new (&t->mUnk_3c94) UnkStruct_020780b4(0x138, 47);
    t->mUnk_3cc4 = 0;
    t->mUnk_3cc6 = 15;
    t->mUnk_3cc7 = 0;
    t->mUnk_3cc8 = 0;
    t->mUnk_3cc9 = 0;
    t->mUnk_3cca = 0;
    t->mUnk_3ccc = 0;
    t->mUnk_3cce = 0;
    t->mUnk_3cd0 = 0;
    t->mUnk_3cd2 = 0;
    t->mUnk_3cd4 = 0;
    t->mUnk_3cd6 = 0;
    new (&t->mUnk_3cd8) UnkStruct_0208eebc(0, 3);
    new (&t->mUnk_3d48) UnkStruct_0208eebc(0, 2);
    t->mUnk_3db8 = -1;
    t->mUnk_3dbc = -1;
    t->mUnk_3dc0 = 0;
    t->mUnk_3dc4 = 0;
    t->mUnk_3dc5 = 0;
    t->mUnk_3c34.func_020784ec();
    t->mUnk_3c5c.func_020782a0();
    t->mUnk_3c94.func_02077f80();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020200cc(a, 22);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 1;
    func_020b45b8(&d, data_020eb010);
    t->mUnk_3b6c = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_3b6c, 0);
    DC_FlushRange(t->mUnk_3b6c, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_3b6c, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb02c);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3ba0, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3ba0, &t->mUnk_1b68);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3ba0, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3ba0, e, 4, 0, 0);
    func_020b45b8(&d, data_020eb040);
    t->mUnk_3b70 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_3b70, 0);
    DC_FlushRange(t->mUnk_3b70, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_3b70, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb05c);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3bc8, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3bc8, &t->mUnk_2368);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3bc8, 5, 0x2400, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3bc8, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb070);
    t->mUnk_3b74 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_3b74, 0);
    DC_FlushRange(t->mUnk_3b74, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_3b74, func_020b4554(&d));
    t->mUnk_3c24 = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb08c);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3bf0, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3bf0, &t->mUnk_3368);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3bf0, 6, 0x1c00, 0x40, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3bf0, t->mUnk_3c24, 6, 0, 0);
    func_020b45b8(&d, data_020e8580);
    t->mUnk_3c20 = func_020b20e8(func_02077398_inline(&d, 1));
    if (b[5] != 0) {
        func_02076dd0(a, b[6], b[5], 0);
        func_0207675c(a);
    } else {
        func_020765e0(a, 0);
        func_02076508(a, 0);
    }
    func_02065b6c((s32) data_020f458c, 16, 2);
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
    return a;
}

void UnkStruct_020780b4::func_v4() {
    if (mUnk_2c == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 74) {
        mUnk_2c = -1;
    }
    mUnk_2c = mUnk_2c + 1;
}

void UnkStruct_020780b4::func_v3() {
    func_02029f10(mUnk_20, -64, -200);
}

void UnkStruct_020780b4::func_v2() {
    func_02029f10(mUnk_20, 200, 47);
    mUnk_2c = 0;
}

void UnkStruct_020780b4::func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            return;
        case 5:
        case 6:
        case 10:
            func_0202a148(mUnk_20, 4);
            break;
        case 2:
        case 3:
        case 4:
        case 12:
            func_0202a148(mUnk_20, 0);
            break;
        case 1:
        case 7:
        case 9:
        case 13:
            func_0202a148(mUnk_20, 1);
            break;
    }
    func_020786ec(a, b, c, e);
}

void UnkStruct_020780b4::func_02077f80() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc(data_020eb0a0);
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, data_020eb0b8);
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20 = new Unk020295fc(0x60);
        func_0202a088(mUnk_20, e, 3, 1);
        func_02029ee4(mUnk_20, 0);
        func_02029f10(mUnk_20, -64, -200);
        func_02029f5c(mUnk_20, 0);
        func_02029f1c(mUnk_20, 1);
    }
    if (mUnk_24 == 0) {
        func_020b45b8(&d, data_020eb0d0);
        mUnk_24 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_24, 0);
        DC_FlushRange(mUnk_24, func_020b4554(&d));
        func_020b5148(&c, mUnk_24, func_020b4554(&d));
        mUnk_28 = (void **) func_020b4f84(&c, 0);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

UnkStruct_020780b4::~UnkStruct_020780b4() {
    Unk020295fc *p = mUnk_20;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
    if (mUnk_24 != 0) {
        func_020b20b0(mUnk_24);
    }
}

UnkStruct_020780b4::UnkStruct_020780b4(s16 a, s16 b) : UnkStruct_0207890c(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = 0;
    mUnk_2c = 0;
}

void UnkStruct_02078384::func_02078150(u32 a) {
    mUnk_34 = a;
}

// non-matching: size: one adds r4, #125 follows the first call to func_0202a148 and r4 is the second operand of every
// later call to func_02029f10; here the 5 calls each use adds r2, r4, #0 / adds r2, #125; 8 bytes larger
void UnkStruct_02078384::func_02078154() {
    s32 b;
    s32 a;
    a = mUnk_16;
    b = mUnk_18;
    func_0202a148(mUnk_20[0], mUnk_34 / 600 % 10);
    b = b + 125;
    func_02029f10(mUnk_20[0], a + 166, b);
    func_0202a148(mUnk_20[1], mUnk_34 / 60 % 10);
    func_02029f10(mUnk_20[1], a + 182, b);
    func_0202a148(mUnk_20[2], 10);
    func_02029f10(mUnk_20[2], a + 197, b);
    func_0202a148(mUnk_20[3], mUnk_34 % 60 * 100 / 600 + 11);
    func_02029f10(mUnk_20[3], a + 205, b);
    func_0202a148(mUnk_20[4], mUnk_34 % 60 * 100 / 60 % 10 + 11);
    func_02029f10(mUnk_20[4], a + 219, b);
}

void UnkStruct_02078384::func_v4() {
    func_02078154();
}

void UnkStruct_02078384::func_v3() {
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 1);
    }
}

void UnkStruct_02078384::func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 17:
        case 18:
            return;
        default:
            func_020786ec(a, b, c, e);
            break;
    }
}

void UnkStruct_02078384::func_v2() {
    func_02078154();
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 0);
    }
}

void UnkStruct_02078384::func_020782a0() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc(data_020eb0f0);
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, data_020eb108);
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20[0] = new Unk020295fc(0x20);
        func_0202a088(mUnk_20[0], e, 1, 1);
        func_02029ee4(mUnk_20[0], 0);
        func_02029f5c(mUnk_20[0], 1);
        for (s32 i = 1; i < 5; i++) {
            mUnk_20[i] = new Unk020295fc(*mUnk_20[0]);
        }
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

UnkStruct_02078384::~UnkStruct_02078384() {
    for (s32 i = 0; i < 5; i++) {
        Unk020295fc *p = mUnk_20[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

UnkStruct_02078384::UnkStruct_02078384(s16 a, s16 b) : UnkStruct_0207890c(a, b) {
    mUnk_1c = 0;
    mUnk_34 = 0;
}

void UnkStruct_02078580::func_v3() {}

void UnkStruct_02078580::func_v2() {
    mUnk_24 = 0;
}

void UnkStruct_02078580::func_v4() {
    if (mUnk_24 == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 74) {
        mUnk_24 = -1;
    }
    mUnk_24 = mUnk_24 + 1;
}

void UnkStruct_02078580::func_020784ec() {
    Unk020b4f84 c;
    FSFile d;
    func_020785fc(data_020eb120);
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, data_020eb138);
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = (void **) func_020b4f84(&c, 0);
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

UnkStruct_02078580::~UnkStruct_02078580() {
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

UnkStruct_02078580::UnkStruct_02078580(s16 a, s16 b) : UnkStruct_0207890c(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
}

void UnkStruct_0207890c::func_020785e4(s32 a, s32 b, s32 c) {
    mUnk_0c = a;
    if (b != -1) {
        mUnk_12 = b;
    }
    if (c != -1) {
        mUnk_14 = c;
    }
}

void UnkStruct_0207890c::func_020785fc(const u8 *a) {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_08 == 0) {
        func_020b45b8(&d, a);
        mUnk_08 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_08, 0);
        DC_FlushRange(mUnk_08, func_020b4554(&d));
        func_020b5148(&c, mUnk_08, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_04 = new Unk020295fc(0x1020);
        func_0202a088(mUnk_04, e, 2, 1);
        func_02029ee4(mUnk_04, 0);
        func_02029f10(mUnk_04, mUnk_0e, mUnk_10);
        func_02029f1c(mUnk_04, 1);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void UnkStruct_0207890c::func_020786c4(s32 a, s32 b) {
    mUnk_0c = 4;
    func_02029e84(mUnk_04);
    func_0202a148(mUnk_04, 2);
    func_v2();
    mUnk_0e = a;
    mUnk_10 = b;
}

void UnkStruct_0207890c::func_020786ec(s32 a, s32 b, s32 c, u8 d) {
    if (d != 0) {
        func_020785e4(1, a, b);
        mUnk_1a = c;
    } else {
        func_020786c4(a, b);
    }
}

void UnkStruct_0207890c::func_02078718() {
    Unk020295fc *p = mUnk_04;
    if (p != 0) {
        switch (mUnk_0c) {
            case 1:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    mUnk_0c = 2;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 2:
                if (mUnk_0e > mUnk_12) {
                    mUnk_0e = mUnk_0e - 16;
                    if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                } else if (mUnk_0e < mUnk_12) {
                    mUnk_0e = mUnk_0e + 16;
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                }
                if (mUnk_10 > mUnk_14) {
                    mUnk_10 = mUnk_10 - 16;
                    if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                } else if (mUnk_10 < mUnk_14) {
                    mUnk_10 = mUnk_10 + 16;
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                }
                if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                    mUnk_1a = mUnk_1a - 1;
                    if (mUnk_1a == 0) {
                        mUnk_0c = 3;
                        func_02029e84(mUnk_04);
                        func_0202a148(mUnk_04, 1);
                    }
                }
                break;
            case 3:
                if (func_0202a074(p) != 0) {
                    func_020786c4(mUnk_0e, mUnk_10);
                }
                break;
            case 4:
                func_v4();
                break;
            case 5:
                mUnk_0c = 6;
                func_02029e84(mUnk_04);
                func_0202a148(mUnk_04, 3);
                func_v3();
                break;
            case 6:
                if (func_0202a074(p) != 0) {
                    mUnk_0c = 7;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 7:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_0e - 16;
                        if (mUnk_0e < mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    } else if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_0e + 16;
                        if (mUnk_0e > mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    }
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_10 - 16;
                        if (mUnk_10 < mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    } else if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_10 + 16;
                        if (mUnk_10 > mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    }
                    if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                        mUnk_0c = 0;
                    }
                }
                break;
        }
        func_02029f10(mUnk_04, mUnk_0e + mUnk_16, mUnk_10 + mUnk_18);
    }
}
