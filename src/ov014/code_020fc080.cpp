#include "ov014/code_020fc080.h"
#include "main/code_02006e80.h"
#include "main/code_0207107c.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_02018fcc.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02074ad4.h"
#include "main/code_0208cca4.h"
#include "main/code_0208e160.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b5504.h"
#include "main/code_020b6714.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "code_020cbe2c.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_020147d4.h"
#include "main/code_0201cf54.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b567c.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"

#pragma thumb on

static inline s32 func_ov014_020fc080_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov014_020fc080_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void UnkStruct_020fc498::func_ov014_020fc080() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_9ad4 == 0) {
        func_020b45b8(&f, data_ov014_020fd234);
        mUnk_9ad4 = func_020b20e8(func_ov014_020fc080_inline2(&f, 1));
        func_020b44a0(&f, mUnk_9ad4, 0);
        DC_FlushRange(mUnk_9ad4, func_020b4554(&f));
        func_020b5148(&u, mUnk_9ad4, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov014_020fd254);
        p->mUnk_04->mUnk_04 = 0x4c0;
        func_0202b6f4((Unk0202b6cc *) &mUnk_9ae8, 0x400);
        func_0202b688((Unk0202ba08 *) &mUnk_9ae8, &mUnk_7ad4);
        func_0202b5c8((Unk0202ba08 *) &mUnk_9ae8, 1, 0x4000, 0x40, 0x400);
        func_0202b708((Unk0202ba08 *) &mUnk_9ae8, p, 1, 0, 0);
        func_ov014_020fb7fc();
    }
    if (mUnk_9ad8 == 0) {
        func_020b45b8(&f, data_ov014_020fd26c);
        mUnk_9ad8 = func_020b20e8(func_ov014_020fc080_inline2(&f, 1));
        func_020b44a0(&f, mUnk_9ad8, 0);
        DC_FlushRange(mUnk_9ad8, func_020b4554(&f));
        func_020b5148(&u, mUnk_9ad8, func_020b4554(&f));
        mUnk_9b88 = (Unk0202ba08B *) func_020b4fb0(&u, data_ov014_020fd28c);
    }
    if (mUnk_9adc == 0) {
        func_020b45b8(&f, data_ov014_020fd2a4);
        mUnk_9adc = func_020b20e8(func_ov014_020fc080_inline2(&f, 1));
        func_020b44a0(&f, mUnk_9adc, 0);
        DC_FlushRange(mUnk_9adc, func_020b4554(&f));
        func_020b5148(&u, mUnk_9adc, func_020b4554(&f));
        mUnk_9b8c = (Unk0202ba08B *) func_020b4fb0(&u, data_ov014_020fd2c4);
        mUnk_9b8c->mUnk_04->mUnk_04 = 0;
    }
    func_0202b6f4((Unk0202b6cc *) &mUnk_9b10, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_9b10, &mUnk_82d4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_9b10, 2, 0x4000, 0x20, 0x400);
    if (func_ov014_020fc080_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fc498::func_ov014_020fc294() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov014_020fd2dc);
    mUnk_9ae0 = func_020b20e8(func_ov014_020fc080_inline2(&f, 1));
    func_020b44a0(&f, mUnk_9ae0, 0);
    DC_FlushRange(mUnk_9ae0, func_020b4554(&f));
    func_020b5148(&u, mUnk_9ae0, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov014_020fd2f4);
    p->mUnk_04->mUnk_04 = 0x40;
    func_0202b6f4((Unk0202b6cc *) &mUnk_9b38, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_9b38, &mUnk_8ad4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_9b38, 5, 0x2000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_9b38, p, 5, 0, 0);
    func_ov014_020fbf08(0u);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1600;
    if (func_ov014_020fc080_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fc498::func_ov014_020fc398() {
    Unk020b4f84 u;
    FSFile f;
    if (mUnk_9c2c == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov014_020fd304);
        if (mUnk_9c28 == 0) {
            mUnk_9c28 = func_020b20e8(func_ov014_020fc080_inline2(&f, 1));
        }
        func_020b44a0(&f, mUnk_9c28, 0);
        DC_FlushRange(mUnk_9c28, func_020b4554(&f));
        func_020b5148(&u, mUnk_9c28, func_020b4554(&f));
        mUnk_9c2c = (Unk020fc498B *) func_020b4fb0(&u, data_ov014_020fd320);
        if (func_ov014_020fc080_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
}

void UnkStruct_020fc498::func_v119() {}

UnkStruct_0201e8d0B *UnkStruct_020fc498::func_v118() {
    u16 a = data_020f1878->mUnk_1c.mUnk_02;
    u16 b = data_020f1878->mUnk_1c.mUnk_04;
    switch (mUnk_9c88) {
        case 0:
            return func_ov014_020fa744(a, b);
        case 1:
            return func_ov014_020fa628();
        case 2:
            return func_ov014_020fa50c();
        case 3:
            return func_ov014_020fa3c0();
        default:
            return 0;
    }
}

UnkStruct_020fc498::~UnkStruct_020fc498() {
    s32 i;
    Unk0208fc40 *p;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2_BG2OFS = 0;
    for (i = 0; i < 6; i++) {
        p = mUnk_9bb8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            mUnk_9bb8[i] = 0;
        }
        if (mUnk_9bd0[i] != 0) {
            if (mUnk_9bd0[i] != 0) {
                ((Unk020f4724C *) mUnk_9bd0[i])->vfunc_1();
            }
            mUnk_9bd0[i] = 0;
        }
    }
    p = mUnk_9be8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            func_020b20cc(p);
        }
    }
    if (mUnk_9bec != 0) {
        if (mUnk_9bec != 0) {
            ((Unk020f4724C *) mUnk_9bec)->vfunc_1();
        }
    }
    if (mUnk_9bf0 != 0) {
        if (mUnk_9bf0 != 0) {
            ((Unk020f4724C *) mUnk_9bf0)->vfunc_1();
        }
    }
    if (mUnk_9b90 != 0) {
        func_020b20b0(mUnk_9b90);
    }
    if (mUnk_9b94 != 0) {
        func_020b20b0(mUnk_9b94);
    }
    if (mUnk_9b98 != 0) {
        func_020b20b0(mUnk_9b98);
    }
    if (mUnk_9b9c != 0) {
        func_020b20b0(mUnk_9b9c);
    }
    if (mUnk_9ba0 != 0) {
        func_020b20b0(mUnk_9ba0);
    }
    if (mUnk_9ad4 != 0) {
        func_020b20b0(mUnk_9ad4);
    }
    if (mUnk_9ad8 != 0) {
        func_020b20b0(mUnk_9ad8);
    }
    if (mUnk_9adc != 0) {
        func_020b20b0(mUnk_9adc);
    }
    if (mUnk_9ae0 != 0) {
        func_020b20b0(mUnk_9ae0);
    }
    if (mUnk_9ae4 != 0) {
        func_020b20b0(mUnk_9ae4);
    }
    if (mUnk_9c28 != 0) {
        func_020b20b0(mUnk_9c28);
    }
    func_020644b8(func_02064494());
    func_020b1074(1, 0);
    func_0208d59c(OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4));
}

UnkStruct_020fc498::UnkStruct_020fc498()
    : mUnk_9ad4(0), mUnk_9ad8(0), mUnk_9adc(0), mUnk_9ae0(0), mUnk_9ae4(0), mUnk_9ae8(0), mUnk_9b10(0), mUnk_9b38(0),
      mUnk_9b60(0), mUnk_9b90(0), mUnk_9b94(0), mUnk_9b98(0), mUnk_9b9c(0), mUnk_9ba0(0), mUnk_9ba4(0), mUnk_9ba8(0),
      mUnk_9bac(0), mUnk_9bb0(0), mUnk_9bb4(0), mUnk_9be8(0), mUnk_9bec(0), mUnk_9bf0(0) {
    s32 i;
    func_0208d5e4(OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4), 5);
    mUnk_9c28 = 0;
    mUnk_9c2c = 0;
    mUnk_9c80 = 0;
    mUnk_9c84 = -1;
    mUnk_9c88 = 0;
    mUnk_9c8a = 0;
    mUnk_9c8c = 0;
    mUnk_9c90 = 0;
    mUnk_9c91 = 0;
    for (i = 0; i < 6; i++) {
        mUnk_9bb8[i] = 0;
        mUnk_9bd0[i] = 0;
    }
    MI_CpuFill8(mUnk_9c30, 0, 0x50);
    for (i = 0; i < 80; i++) {
        if (func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0 ||
            func_020190dc(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0) {
            mUnk_9c30[mUnk_9c80++] = i + 1;
        }
    }
    func_ov014_020fc398();
    func_ov014_020fc294();
    func_ov014_020fc080();
    func_ov014_020fbb28();
    func_ov014_020fb964();
}

UnkStruct_020fcb04::UnkStruct_020fcb04() {
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 3);
    func_0201f074(&(Unk0201f034 &) *this, 4);
    func_0201f114(&(Unk0201f034 &) *this, 8);
    func_0201f094(&(Unk0201f034 &) *this, 0x10);
    func_0201f0f4(&(Unk0201f034 &) *this, 0x60);
    func_0201f054(&(Unk0201f034 &) *this, 0x100);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 8;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x10c;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 1;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x214;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x108;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x20c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x410;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ca90(data_020f18bc, 0x4000, 0x8000, 0x8000, 0xc000, 0xc000, 0x14000, 0x14000, 0x1c000, 0x4000, 0x8000,
                  0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    func_v84(0x281024, 30);
    func_020b1074(1, func_ov014_020fcd8c);
}

void func_ov014_020fcd8c() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}
#pragma thumb off
