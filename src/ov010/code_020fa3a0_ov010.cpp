#include "ov010/code_020fa3a0_ov010.h"
#include "main/code_02001184.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_020201f0.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b46fc.h"
#include "main/code_020b6508.h"
#include "code_020c1f28.h"
#include "vram_bank_display_setup.h"
#include "code_020c4468.h"
#include "code_020c4954.h"
#include "code_020d3510.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020a2fb4.h"

struct Unk020fa54cA {
    const char *mUnk_00[3];
};

static inline const char *func_020fa54c_inline(Unk020fa54cA g, s32 j) {
    return g.mUnk_00[j];
}

static inline s32 func_ov010_020fa54c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

struct Unk020fa7b4 {
    const char *mUnk_00[4];
};

struct Unk020fa7c4 {
    void (*mUnk_00[4])(const void *, u32, u32);
};

struct Unk020fa7f4 {
    void (*mUnk_00[2][2])(void);
};

static const Unk020fa54cA data_ov010_020fa7a8 = {{"c", "p", "s"}};
static const Unk020fa7c4 data_ov010_020fa7c4 = {{func_020c4bc4, func_020c4c2c, func_020c4af4, func_020c4b5c}};
static const Unk020fa7c4 data_ov010_020fa7d4 = {
    {GXS_LoadBGExtPltt, GX_LoadBGExtPltt, GXS_LoadBGExtPltt, GX_LoadBGExtPltt}};
static const Unk020fa7c4 data_ov010_020fa7e4 = {{func_020c4f04, func_020c4f6c, func_020c4e34, func_020c4e9c}};
static const Unk020fa7f4 data_ov010_020fa7f4 = {
    {{func_020c460c, func_020c454c}, {GX_BeginLoadBGExtPltt, GX_EndLoadBGExtPltt}}};
static const Unk020fa7b4 data_ov010_020fa7b4 = {{"pokemonco", "nintendo", "creatures", "hallab"}};

#pragma thumb on

ModeCopyright::ModeCopyright() {
    u32 i;
    u32 j;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 z5 = 0;
    u32 n;
    void *p;
    mUnk_34 = 0;
    VBlankIntrWait();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= 0xfffeffff;
    VBlankIntrWait();
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(&(ModeBank &) *this, 1);
    func_0201f0d4(&(ModeBank &) *this, 16);
    func_0201f074(&(ModeBank &) *this, 4);
    func_0201f034(&(ModeBank &) *this, 128);
    GX_SetGraphicsMode(1, 0, 0);
    reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x84;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x194;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x84;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x194;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    VBlankIntrWait();
    i = 0;
    Unk020fa7b4 a = data_ov010_020fa7b4;
    Unk020fa7c4 b = data_ov010_020fa7c4;
    Unk020fa7c4 c = data_ov010_020fa7d4;
    Unk020fa7c4 d = data_ov010_020fa7e4;
    Unk020fa7f4 e = data_ov010_020fa7f4;
    char buf[0x40];
    FSFile f;
    for (; i < 4; i++) {
        for (j = z5; j < 3; j++) {
            Unk020fa54cA g = data_ov010_020fa7a8;
            sprintf(buf, "/title/%s_%s.dat", a.mUnk_00[i], func_020fa54c_inline(g, j));
            func_020b46d8(&f, (const char *) buf);
            n = ((func_020b4554(&f) >> 2) + 1) << 2;
            p = func_020b20e8(n);
            func_020b44a0(&f, p, z1);
            DC_FlushRange(p, n);
            switch (j) {
                case 0:
                    b.mUnk_00[i](p, z2, n);
                    break;
                case 1:
                    e.mUnk_00[i & 1][0]();
                    c.mUnk_00[i](p, (i >> 1) << 13, n);
                    e.mUnk_00[i & 1][1]();
                    break;
                case 2:
                    d.mUnk_00[i](p, z3, n);
                    break;
            }
            func_020b20b0(p);
            if (func_ov010_020fa54c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
    }
}

ModeCopyright::~ModeCopyright() {
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 33);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
}

UnkStruct_0201e8d0B *ModeCopyright::func_v118() {
    u32 r = mUnk_34 % 120;
    u32 n;
    mUnk_34 = mUnk_34 + 1;
    n = mUnk_34;
    if (n >= 240) {
        func_020202dc(this, 0);
        func_020201f0(this, 0);
        return data_020f18fc;
    }
    if (n % 120 < 40 && (r == 0 || r > 80)) {
        func_020202dc(this, 40);
        func_02020294(this, 40);
    } else if (n % 120 >= 80 && r < 80) {
        if ((n / 120) & 1) {
            func_02020214(this, 40);
            func_020201f0(this, 40);
        } else {
            func_020201cc(this, 40);
            func_020201a8(this, 40);
        }
    }
    return 0;
}

void ModeCopyright::func_v119() {
    if (mUnk_34 > 1) {
        GX_DispOn();
        reg_GXS_DB_DISPCNT |= 0x10000;
    }
    if ((mUnk_34 / 120) & 1) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x200;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x200;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    }
}
