#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_02006e80.h"
#include "main/code_0207107c.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_02018fcc.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02073eb8.h"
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
#include "main/code_02097f74.h"
#include "main/code_0202c330.h"
#include "main/code_020201f0.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_020295fc.h"
#include "main/code_0202a088.h"
#include "main/code_020b46d8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208de18.h"
#include "main/code_0208e140.h"
#include "main/code_02001af4.h"
#include "code_020c4954.h"
#include "code_020c5034.h"
#include "main/code_0208d6bc.h"
#include "main/code_020202dc.h"
#include "main/code_020201cc.h"
#include "main/code_020201a8.h"
#include "main/code_0202025c.h"
#include "main/code_02020294.h"
#include "main/code_020878ac.h"

#pragma thumb on

static inline s32 func_ov014_020fc080_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov014_020fc080_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void ModeDictionary::func_ov014_020fc080() {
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

void ModeDictionary::func_ov014_020fc294() {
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

void ModeDictionary::func_ov014_020fc398() {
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

void ModeDictionary::func_v119() {}

UnkStruct_0201e8d0B *ModeDictionary::func_v118() {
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

ModeDictionary::~ModeDictionary() {
    s32 i;
    CursorObjBase *p;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2_BG2OFS = 0;
    for (i = 0; i < 6; i++) {
        p = mUnk_9bb8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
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
            ::operator delete(p);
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
}

ModeDictionary::ModeDictionary()
    : mUnk_9ad4(0), mUnk_9ad8(0), mUnk_9adc(0), mUnk_9ae0(0), mUnk_9ae4(0), mUnk_9ae8(0), mUnk_9b10(0), mUnk_9b38(0),
      mUnk_9b60(0), mUnk_9b90(0), mUnk_9b94(0), mUnk_9b98(0), mUnk_9b9c(0), mUnk_9ba0(0), mUnk_9ba4(0), mUnk_9ba8(0),
      mUnk_9bac(0), mUnk_9bb0(0), mUnk_9bb4(0), mUnk_9be8(0), mUnk_9bec(0), mUnk_9bf0(0), mUnk_9bf4(5) {
    s32 i;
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

ModeDictionaryInit::ModeDictionaryInit() {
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
#pragma thumb on

#pragma thumb on
void ModeDictionary::func_ov014_020fbfe0() {
    func_0202b708((Unk0202ba08 *) &mUnk_9b10, mUnk_9b8c, 2, 0, 0);
    reg_G2_BG2OFS = 0;
    func_ov014_020fb494(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_04));
}

void ModeDictionary::func_ov014_020fc03c() {
    func_0202b708((Unk0202ba08 *) &mUnk_9b10, mUnk_9b88, 2, 0, 0);
    if (data_020f18ac->mUnk_0001 == 0) {
        reg_G2_BG2OFS = 212;
    } else {
        reg_G2_BG2OFS = 0;
    }
}
#pragma thumb off
#pragma thumb on

static inline s32 func_ov014_020fbf08_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

#pragma thumb on
void ModeDictionary::func_ov014_020fbf08(u32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_9ae4 == 0) {
        mUnk_9ae4 = func_020b20e8(0x4000);
    }
    func_020b45b8(&f, data_ov014_020fce8c[a]);
    func_020b44a0(&f, mUnk_9ae4, 0);
    DC_FlushRange(mUnk_9ae4, func_020b4554(&f));
    func_020b5148(&u, mUnk_9ae4, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202b6cc *) &mUnk_9b60, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_9b60, &mUnk_92d4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_9b60, 6, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_9b60, p, 6, 0, 0);
    if (func_ov014_020fbf08_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
#pragma thumb on

static inline s32 func_ov014_020fb038_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov014_020fb964_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_ov014_020fb038_inline() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    Unk020fce18 *e;
    Unk020fce18 *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov014_020fce18;
        for (i = 0; i < 1; i++) {
            h = &data_ov014_020fce18[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_ov014_020fb038_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

#pragma thumb on
s32 ModeDictionary::func_ov014_020faf70(s32 a, s32 b) {
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_9be8, a, b) != 0) {
            return 1;
        }
    } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0 || (func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
        return 1;
    }
    return 0;
}

s32 ModeDictionary::func_ov014_020fafd8(s32 a, s32 b) {
    s32 i;
    s32 r;
    r = -1;
    for (i = 0; i < 5; i++) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            if (func_0208fd3c(mUnk_9bb8[(mUnk_9c90 + i) % 6], a, b) != 0) {
                r = i;
            }
        }
    }
    return r;
}

void ModeDictionary::func_ov014_020fb038(s32 a, u16 *b) {
    Unk020f4fd0 *g;
    s32 x;
    s32 t;
    func_02096610(&mUnk_449c, 23, 2, &mUnk_221c[a * 0x170]);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    if ((a & 1) != 0) {
        func_02096608(&mUnk_449c, 1, 4, 3);
    } else {
        func_02096608(&mUnk_449c, 1, 4, 2);
    }
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 0, 2);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, b);
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    if (a != 0) {
        t = (a * 46 + 88) * 32;
        x = t + mUnk_9bb8[0]->mUnk_20->mUnk_00->mUnk_00;
    } else {
        x = mUnk_9bb8[0]->mUnk_20->mUnk_00->mUnk_00 + 0x580;
    }
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_449c.mUnk_04, x, mUnk_449c.mUnk_08);
}

void ModeDictionary::func_ov014_020fb1d8() {
    Unk020f4fd0 *g;
    func_02096610(&mUnk_449c, 4, 2, &mUnk_211c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 2, 3, 0);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 0, 2);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, func_02097f74(data_020f474c, 18, 0xd80002));
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_449c.mUnk_04,
                  mUnk_9be8->mUnk_20->mUnk_00->mUnk_00 + 0x400, mUnk_449c.mUnk_08);
}

void ModeDictionary::func_ov014_020fb344(u16 *a) {
    Unk020f4fd0 *g;
    u32 *q;
    func_02096610(&mUnk_449c, 23, 4, &mUnk_9c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 1, 2, 0);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 2, 3);
    func_020965e8(&mUnk_449c, 0, 3);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, a);
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    q = mUnk_449c.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b38)) + 0x40,
                  mUnk_449c.mUnk_08);
}

void ModeDictionary::func_ov014_020fb494(u16 *a) {
    u16 *v1;
    s32 v2;
    s32 v3;
    s32 n;
    FSFile f;
    FSFile f2;
    Unk020fce18 *e;
    Unk020fce18 *e2;
    Unk020fce18 *h;
    Unk020fce18 *h2;
    s32 m;
    s32 m2;
    s32 s;
    s32 s2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    u32 n1;
    u32 n2;
    const char *u;
    const char *u2;
    Unk02096248B *r;
    Unk02096248B *r2;
    u32 *q;
    u32 *q2;
    v1 = (u16 *) func_020b20e8(40);
    v3 = 0;
    n = 0;
    v2 = 0;
    while (a[v3] != 0 && v2 < 9) {
        v1[n++] = a[v3++];
        if (n == 19 || a[v3] == 10 || a[v3] == 0) {
            v1[n] = 0;
            func_02096610(&mUnk_449c, 25, 2, &mUnk_9c);
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_ov014_020fce18;
                for (m = 0; m < 1; m++) {
                    h = &data_ov014_020fce18[m];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                r = (Unk02096248B *) ::operator new(12);
                if (r != 0) {
                    u8 d = e->mUnk_0d;
                    s = e->mUnk_08;
                    u = e->mUnk_04;
                    r->mUnk_08 = e->mUnk_0c;
                    r->mUnk_09 = d;
                    func_020b46d8(&f, u);
                    n1 = func_020b4554(&f);
                    r->mUnk_00 = (u8 *) func_020b20e8(n1);
                    func_020b44a0(&f, r->mUnk_00, 0);
                    DC_FlushRange(r->mUnk_00, n1);
                    func_020b45b8(&f, (const char *) s);
                    n1 = func_020b4554(&f);
                    r->mUnk_04 = (u8 *) func_020b20e8(n1);
                    func_020b44a0(&f, r->mUnk_04, 0);
                    DC_FlushRange(r->mUnk_04, n1);
                    if (((f.mStat & 0x10) != 0 ? 1 : 0) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = r;
            }
            func_02096468(&mUnk_449c, g->mUnk_00);
            if ((v2 & 1) != 0) {
                func_02096608(&mUnk_449c, 1, 4, 3);
            } else {
                func_02096608(&mUnk_449c, 1, 4, 2);
            }
            mUnk_449c.mUnk_00 &= ~2;
            func_020965f8(&mUnk_449c, 0, 2);
            func_020965e8(&mUnk_449c, 0, 3);
            func_02096524(&mUnk_449c);
            func_020965c8(&mUnk_449c, v1);
            DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
            q = mUnk_449c.mUnk_04;
            func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b10)) + v2 * 0x640,
                          mUnk_449c.mUnk_08);
            n = 0;
            v2++;
            if (a[v3] == 10) {
                v3++;
            }
        }
    }
    v1[0] = 0;
    for (; v2 < 9; v2++) {
        func_02096610(&mUnk_449c, 25, 2, &mUnk_9c);
        g2 = data_020f4fd0;
        if (g2->mUnk_00 == 0) {
            e2 = data_ov014_020fce18;
            for (m2 = 0; m2 < 1; m2++) {
                h2 = &data_ov014_020fce18[m2];
                if (h2->mUnk_00 == 0) {
                    e2 = h2;
                    break;
                }
            }
            r2 = (Unk02096248B *) ::operator new(12);
            if (r2 != 0) {
                u8 d2 = e2->mUnk_0d;
                s2 = e2->mUnk_08;
                u2 = e2->mUnk_04;
                r2->mUnk_08 = e2->mUnk_0c;
                r2->mUnk_09 = d2;
                func_020b46d8(&f2, u2);
                n2 = func_020b4554(&f2);
                r2->mUnk_00 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_00, 0);
                DC_FlushRange(r2->mUnk_00, n2);
                func_020b45b8(&f2, (const char *) s2);
                n2 = func_020b4554(&f2);
                r2->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_04, 0);
                DC_FlushRange(r2->mUnk_04, n2);
                if (((f2.mStat & 0x10) != 0 ? 1 : 0) != 0) {
                    FS_CloseFile(&f2);
                }
            }
            g2->mUnk_00 = r2;
        }
        func_02096468(&mUnk_449c, g2->mUnk_00);
        if ((v2 & 1) != 0) {
            func_02096608(&mUnk_449c, 1, 4, 3);
        } else {
            func_02096608(&mUnk_449c, 1, 4, 2);
        }
        mUnk_449c.mUnk_00 &= ~2;
        func_020965f8(&mUnk_449c, 0, 2);
        func_020965e8(&mUnk_449c, 0, 3);
        func_02096524(&mUnk_449c);
        func_020965c8(&mUnk_449c, v1);
        DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
        q2 = mUnk_449c.mUnk_04;
        func_020c4a8c(q2, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b10)) + v2 * 0x640,
                      mUnk_449c.mUnk_08);
    }
    func_020b20b0(v1);
}

void ModeDictionary::func_ov014_020fb7fc() {
    Unk020f4fd0 *g;
    u32 *q;
    func_02096610(&mUnk_449c, 15, 3, &mUnk_9c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 1, 3, 2);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 2, 6);
    func_020965e8(&mUnk_449c, 0, 3);
    func_02096524(&mUnk_449c);
    func_02096594(&mUnk_449c, func_02097f74(data_020f474c, 18, 0xd80001));
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    q = mUnk_449c.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9ae8)) + 0x4c0,
                  mUnk_449c.mUnk_08);
}

void ModeDictionary::func_ov014_020fb964() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_9b9c == 0) {
        func_020b45b8(&f, data_ov014_020fd17c);
        mUnk_9b9c = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b9c, 0);
        DC_FlushRange(mUnk_9b9c, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b9c, func_020b4554(&f));
        mUnk_9bb0 = func_020b4f84(&u, 0);
    }
    if (mUnk_9bec == 0) {
        mUnk_9bec = new Obj(32);
        func_0202a088(mUnk_9bec, (s32) mUnk_9bb0, 1, 1);
        func_02029f10(mUnk_9bec, 0x80, 0x60);
        func_0202a148(mUnk_9bec, 0);
        func_02029ee4(mUnk_9bec, 0);
        func_02029f5c(mUnk_9bec, 1);
    }
    if (mUnk_9ba0 == 0) {
        func_020b45b8(&f, data_ov014_020fd19c);
        mUnk_9ba0 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9ba0, 0);
        DC_FlushRange(mUnk_9ba0, func_020b4554(&f));
        func_020b5148(&u, mUnk_9ba0, func_020b4554(&f));
        mUnk_9bb4 = func_020b4fb0(&u, data_ov014_020fd1b4);
    }
    if (mUnk_9bf0 == 0) {
        mUnk_9bf0 = new Obj(96);
        func_0202a088(mUnk_9bf0, (s32) mUnk_9bb4, 1, 1);
        func_02029f10(mUnk_9bf0, 0x80, 0x60);
        func_0202a148(mUnk_9bf0, 0);
        func_02029ee4(mUnk_9bf0, 0);
        func_02029f5c(mUnk_9bf0, 1);
    }
    if (func_ov014_020fb038_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeDictionary::func_ov014_020fbb28() {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 a;
    s32 b;
    CursorObjBase *p;
    Obj *q;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (data_020f18ac->mUnk_0001 == 0) {
        a = 142;
        b = 22;
    } else {
        a = 115;
        b = 22;
    }
    if (mUnk_9b90 == 0) {
        func_020b45b8(&f, data_ov014_020fd1c4);
        mUnk_9b90 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b90, 0);
        DC_FlushRange(mUnk_9b90, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b90, func_020b4554(&f));
        mUnk_9ba4 = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9bb8[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_9bb8[0] = p;
        func_0208e074(mUnk_9bb8[0], (s32) mUnk_9ba4, 0, 0, 2, 1, 0);
        func_0208e140(mUnk_9bb8[0], a, 49);
        func_0208e160(mUnk_9bb8[0], 0);
        func_0208e114(mUnk_9bb8[0], 3, 1);
        func_0208fdb4(mUnk_9bb8[0], 1, -100, -16, 100, 16);
        mUnk_9bb8[0]->mUnk_69 = 1;
    }
    for (i = 1; i < 6; i++) {
        if (mUnk_9bb8[i] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_9bb8[0]);
                p->mUnk_80 = 0;
            }
            mUnk_9bb8[i] = p;
            func_0208e140(mUnk_9bb8[i], a, i * 30 + 49);
            func_0208e160(mUnk_9bb8[i], i);
            func_0208e114(mUnk_9bb8[i], 3, 1);
            func_0208fdb4(mUnk_9bb8[i], 1, -100, -16, 100, 16);
            mUnk_9bb8[i]->mUnk_69 = 1;
        }
    }
    if (mUnk_9b94 == 0) {
        func_020b45b8(&f, data_ov014_020fd1f4);
        mUnk_9b94 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b94, 0);
        DC_FlushRange(mUnk_9b94, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b94, func_020b4554(&f));
        mUnk_9ba8 = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9bd0[0] == 0) {
        mUnk_9bd0[0] = new Obj(0);
        func_0202a088(mUnk_9bd0[0], (s32) mUnk_9ba8, 1, 1);
        func_02029f10(mUnk_9bd0[0], b, 49);
        func_0202a148(mUnk_9bd0[0], 0);
        func_02029ee4(mUnk_9bd0[0], 2);
        func_02029f5c(mUnk_9bd0[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (mUnk_9bd0[i] == 0) {
            mUnk_9bd0[i] = new Obj(*mUnk_9bd0[0]);
            func_02029f10(mUnk_9bd0[i], b, i * 30 + 49);
        }
    }
    if (mUnk_9b98 == 0) {
        func_020b45b8(&f, data_ov014_020fd214);
        mUnk_9b98 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b98, 0);
        DC_FlushRange(mUnk_9b98, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b98, func_020b4554(&f));
        mUnk_9bac = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9be8 == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_9be8 = p;
        func_0208e074(mUnk_9be8, (s32) mUnk_9bac, 0, 2, 2, 1, 1);
        func_0208e140(mUnk_9be8, 215, 20);
        func_0208e160(mUnk_9be8, 0);
        func_0208e114(mUnk_9be8, 0, 1);
        func_0208fdb4(mUnk_9be8, 1, -40, -10, 40, 10);
        mUnk_9be8->mUnk_69 = 1;
    }
    func_ov014_020fb1d8();
    mUnk_9bf4.func_v0();
    if (func_ov014_020fb038_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
#pragma thumb on

#pragma thumb on

UnkStruct_0201e8d0B *ModeDictionary::func_ov014_020fa744(s32 a, s32 b) {
    s32 i;
    s32 m;
    s32 n;
    s32 t;
    u8 v5;
    u8 v6;
    switch (mUnk_9c8a) {
        case 0:
            m = mUnk_9c90 % 6;
            for (i = 0; i < 6; i++) {
                n = (m + i) % 6;
                func_ov014_020fb038(n, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                func_0208e020(mUnk_9bb8[n], 0);
                func_0208e140(mUnk_9bb8[n], func_02029ef4(mUnk_9bb8[0]), i * 30 + 49);
                func_02029f5c(mUnk_9bd0[n], func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                          mUnk_9c30[mUnk_9c90 + i]) == 0
                                                ? 1
                                                : 0);
            }
            if (mUnk_9c80 > 6) {
                func_0208dc04(&mUnk_9bf4, mUnk_9c80 - 6, mUnk_9c90);
            } else {
                func_0208dc04(&mUnk_9bf4, 0, 0);
            }
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c->mUnk_06));
            func_ov014_020fc03c();
            func_ov014_020fbf08(mUnk_9c2c->mUnk_01);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            func_0208dc20(&mUnk_9bf4, a, b);
            if (mUnk_9c91 == 1) {
                for (i = 0; i < 6; i++) {
                    if (mUnk_9bb8[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_9bb8[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mUnk_9c91 = 0;
                }
            }
            if (mUnk_9c91 == 0) {
                v5 = mUnk_9bf4.mUnk_15;
                v6 = mUnk_9c90;
                if (v5 != v6) {
                    n = (v6 + 5) % 6;
                    if (v6 < v5) {
                        if (v5 - v6 > 1) {
                            mUnk_9c90 = v5 - 1;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                func_ov014_020fb038(
                                    m, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                                func_0208e020(mUnk_9bb8[m], 0);
                                func_0208e140(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[0]), i * 30 + 49);
                                func_0208e468(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[i]), (i - 1) * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_9bd0[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_9c30[mUnk_9c90 + i]) == 0
                                                  ? 1
                                                  : 0);
                            }
                        } else {
                            func_ov014_020fb038(n,
                                                func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[v6 + 5]].mUnk_02));
                            func_02029f5c(mUnk_9bd0[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_9c30[mUnk_9c90 + 5]) == 0);
                            t = func_02029ef4(mUnk_9bb8[0]);
                            func_0208e140(mUnk_9bb8[n], (s16) t, 199);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                t = func_02029ef4(mUnk_9bb8[i]);
                                func_0208e468(mUnk_9bb8[m], t, (i - 1) * 30 + 49, 0, 10);
                                func_0208e020(mUnk_9bb8[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_9bd0[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_9c30[mUnk_9c90 + i]) == 0
                                                      ? 1
                                                      : 0);
                                }
                            }
                        }
                        mUnk_9c90++;
                    } else {
                        if (v6 - v5 > 1) {
                            mUnk_9c90 = v5;
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                func_ov014_020fb038(
                                    m, func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[mUnk_9c90 + i]].mUnk_02));
                                func_0208e020(mUnk_9bb8[m], 0);
                                func_0208e140(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[0]), (i - 1) * 30 + 49);
                                func_0208e468(mUnk_9bb8[m], func_02029ef4(mUnk_9bb8[i]), i * 30 + 49, 0, 10);
                                func_02029f5c(mUnk_9bd0[m],
                                              func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                            mUnk_9c30[mUnk_9c90 + i]) == 0
                                                  ? 1
                                                  : 0);
                            }
                        } else {
                            func_ov014_020fb038(n,
                                                func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c30[v6 - 1]].mUnk_02));
                            t = func_02029ef4(mUnk_9bb8[0]);
                            func_0208e140(mUnk_9bb8[n], (s16) t, 19);
                            func_02029f5c(mUnk_9bd0[n],
                                          func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                        mUnk_9c30[mUnk_9c90 - 1]) == 0
                                              ? 1
                                              : 0);
                            for (i = 0; i < 6; i++) {
                                m = (mUnk_9c90 + i) % 6;
                                t = func_02029ef4(mUnk_9bb8[i]);
                                func_0208e468(mUnk_9bb8[m], t, ((i + 1) % 6) * 30 + 49, 0, 10);
                                func_0208e020(mUnk_9bb8[m], 0);
                                if (n != m) {
                                    func_02029f5c(mUnk_9bd0[m],
                                                  func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0],
                                                                mUnk_9c30[mUnk_9c90 + i]) == 0
                                                      ? 1
                                                      : 0);
                                }
                            }
                            mUnk_9c90--;
                        }
                    }
                    mUnk_9c91 = 1;
                    if (mUnk_9bf4.mUnk_18 != 0) {
                        OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(37);
                    }
                } else {
                    mUnk_9c84 = func_ov014_020fafd8(a, b);
                }
            }
            if (mUnk_9c84 != -1) {
                func_0208df44(mUnk_9bb8[(mUnk_9c90 + mUnk_9c84) % 6], 0, 0, 1, 0, 0);
                mUnk_9c8c = mUnk_9c30[mUnk_9c90 + mUnk_9c84];
                func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], mUnk_9c8c);
                OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(29);
                mUnk_9c8a = 3;
            } else {
                if (func_ov014_020faf70(a, b) != 0) {
                    func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(Unk020737c8C, this, 0x8c)->vfunc_2(32);
                    mUnk_9c8a = 5;
                }
            }
            break;
        case 3:
            if (mUnk_9bb8[(mUnk_9c90 + mUnk_9c84) % 6]->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 4;
            }
            break;
        case 4:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    for (i = 0; i < 6; i++) {
                        func_0208e020(mUnk_9bb8[i], 1);
                        func_02029f5c(mUnk_9bd0[i], 1);
                    }
                    mUnk_9bf4.func_v1(1);
                    func_ov014_020fa3a0(mUnk_9c2c[mUnk_9c8c].mUnk_00);
                }
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                func_v85(30);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    return data_020f18f8;
                }
            }
            break;
    }
    for (i = 0; i < 6; i++) {
        t = func_02029eec(mUnk_9bb8[i]);
        func_02029f10(mUnk_9bd0[i], func_02029ef4(mUnk_9bd0[i]), t);
    }
    return 0;
}

#pragma thumb on
void ModeDictionary::func_ov014_020fa3a0(signed char a) {
    mUnk_9c88 = a;
    mUnk_9c8a = 0;
    mUnk_9c84 = -1;
}

UnkStruct_0201e8d0B *ModeDictionary::func_ov014_020fa3c0() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            func_02029f5c(mUnk_9bec, 0);
            func_02029f5c(mUnk_9bf0, 0);
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_02029f5c(mUnk_9bec, 1);
                    func_02029f5c(mUnk_9bf0, 1);
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeDictionary::func_ov014_020fa50c() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeDictionary::func_ov014_020fa628() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
#pragma thumb on
