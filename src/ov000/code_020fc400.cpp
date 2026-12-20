#include "ov000/code_020fc400.h"
#include "ov000/code_021005d0.h"
#include "ov000/code_0210021c.h"
#include "main/code_020b1064.h"
#include "main/code_02006e80.h"
#include "main/code_0202c370.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_0201f150.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020200cc.h"
#include "main/code_020200e8.h"
#include "main/code_020202dc.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02097160.h"
#include "main/code_02098ad4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b46fc.h"
#include "main/code_020b6714.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "main/code_0209a3a8.h"
#include "ov000/code_020fcc28.h"
#include "ov000/code_020fb98c.h"
#include "ov000/code_020fda54.h"
#include "ov000/code_020fadf4.h"
#include "main/code_020147d4.h"
#include "main/code_0201cf54.h"
#include "main/code_020346f0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_02047c6c.h"
#include "main/code_02007bc4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02063534.h"
#include "main/code_0201ce4c.h"
#include "ov000/code_020ff6f0.h"

void func_ov000_020fcb50(s32 a, s32 b) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    s32 c = (s32) (((s64) b * 31 + 0x800) >> 12);
    s32 *d = &data_ov000_0210178c;
    if (*d >= c) {
        d = &c;
    }
    s16 e = *d;
    if (e != 0) {
        reg_G3_POLYGON_ATTR = (e << 16) | 0x0a0000c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = a ? 0 : 0x7fff;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0xffec;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    }
}

void UnkStruct_020fdb7c::func_ov000_020fca8c() {
    if (mUnk_0e != 0) {
        u32 x = mUnk_08 % 0xc6c;
        if (x < 0x12c) {
            func_ov000_021005d0(mUnk_00, x);
        } else if (x < 0x168) {
            func_ov000_020fcb50(0, 0x1000);
        } else {
            func_ov000_0210021c(mUnk_04, x);
            if (x < 0x5a) {
                func_ov000_020fcb50(1, (s16) (((0x5a - x) << 12) / 0x5a));
            } else if (x >= 0x168 && x < 0x1d6) {
                func_ov000_020fcb50(0, (s16) (((0x1d6 - x) << 12) / 0x5a));
            } else if (x >= 0xc12 && x < 0xc6c) {
                func_ov000_020fcb50(1, (s16) (((x - 0xc12) << 12) / 0x5a));
            }
        }
    } else {
        func_ov000_0210021c(mUnk_04, mUnk_08);
    }
}

void UnkStruct_020fdb7c::func_ov000_020fca84() {
    mUnk_1c = 1;
}

void UnkStruct_020fdb7c::func_ov000_020fca7c(s32 a) {
    mUnk_0f = 1;
    mUnk_18 = a;
}

s32 UnkStruct_020fdb7c::func_ov000_020fca78() {
    return mUnk_14;
}

void UnkStruct_020fdb7c::func_ov000_020fca74(s32 a) {
    mUnk_14 = a;
}

UnkStruct_020fb98c::~UnkStruct_020fb98c() {}

inline UnkStruct_020fc7f8::~UnkStruct_020fc7f8() {}

s32 UnkStruct_021017fc::func_ov000_020fc9e4(s32 a, s32 b) {
    if (mUnk_109 == 0) {
        u8 c = mUnk_52;
        u8 d = mUnk_51;
        if (a > d * 8 && a < (d + mUnk_55) * 8 && b > c * 8 && b < (c + mUnk_56) * 8) {
            return 1;
        }
    }
    return 0;
}

void func_ov000_020fc9cc() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

UnkStruct_020fc7f8::UnkStruct_020fc7f8() {
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, -16);
    func_0201ef40(OFFSET_PTR(Unk0201f034, this, 8));
    func_0201f0b4(OFFSET_PTR(Unk0201f034, this, 8), 3);
    func_0201f074(OFFSET_PTR(Unk0201f034, this, 8), 4);
    func_0201f094(OFFSET_PTR(Unk0201f034, this, 8), 0x70);
    func_0201f054(OFFSET_PTR(Unk0201f034, this, 8), 0x100);
    func_02020114(this, 0x11);
    func_020200cc(this, 0);
    func_020b6674(data_020f5008, 0x27, 1, 4, 1);
    func_020b6714(data_020f5008, 0x55, 0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    func_020b6714(data_020f5008, 0x79, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x108;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    func_020b6714(data_020f5008, 0x7a, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x210;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    func_020b6714(data_020f5008, 0x7b, 0);
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x31c;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    func_020b6714(data_020f5008, 0x7c, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    func_0201ca90(data_020f18bc, 0, 0, 0, 0, 0, 0, 0, 0, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x1c000, 0x1c000,
                  0x20000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov000_020fc9cc);
}

inline UnkStruct_0202b5b0::~UnkStruct_0202b5b0() {}

inline UnkStruct_0202b57c::~UnkStruct_0202b57c() {
    data_020f3988 = 0;
}

UnkStruct_020fc400::UnkStruct_020fc400() {
    func_02098fac(&mUnk_c0);
    OFFSET_PTR(UnkStruct_020fdb7c, this, 0x12c)->func_ov000_020fdb7c();
    UnkStruct_020fc400B *a = OFFSET_PTR(UnkStruct_020fc400B, this, 0x15c);
    a->mUnk_34 = func_020b20e8(0x20000);
    void *b = a->mUnk_34;
    func_020b2760(a, (u32) b, 0x20000);
    *(void **) a = data_020e401c;
    a->mUnk_20 = 4;
    a->mUnk_21 = 0;
    a->mUnk_22 = 1;
    a->mUnk_23 = 0;
    *(void **) a = data_020e3fa8;
    func_020b2624(&a->mUnk_24, (u32 *) b, 0x20000);
    a->mUnk_2c = b;
    a->mUnk_30 = 0x20000;
    *(void **) a = data_020e7e2c;
    mUnk_194 = 0;
    mUnk_198 = -1;
    mUnk_19c = 0;
    func_ov000_020fc298(30, 1);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    func_0201e54c(&data_020f18c8->mUnk_08, 4);
    func_020202dc(this, 60);
    data_ov000_02101ec0 = this;
}

// non-matching: size: the delete of mUnk_194 at +0x56 loads the vtable slot at +4 and calls it (ldr, ldr, blx); here it
// is one direct call; 4 bytes smaller
UnkStruct_020fc400::~UnkStruct_020fc400() {
    func_020b1074(1, 0);
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2S_DB_BLDCNT = 0;
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    if (mUnk_194 != 0) {
        delete mUnk_194;
        mUnk_194 = 0;
    }
    func_020644b8(func_02064494());
    mUnk_15c = data_020e7e2c;
    mUnk_15c = data_020e3fa8;
    mUnk_15c = data_020e401c;
    mUnk_15c = data_020e4094;
    mUnk_16c = data_020e40f8;
    mUnk_15c = data_020e4134;
    OFFSET_PTR(UnkStruct_020fc400B, this, 0x15c)->vfunc_20();
    func_020b20cc(mUnk_190);
    OFFSET_PTR(UnkStruct_020fdb7c, this, 0x12c)->func_ov000_020fdb38();
    func_02098f18(&mUnk_c0);
}
