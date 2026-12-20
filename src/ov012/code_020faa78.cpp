#include "ov012/code_020faa78.h"
#include "ov013/code_02102000.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_02097160.h"
#include "main/code_02098a3c.h"
#include "main/code_02098ad4.h"
#include "main/code_0202c370.h"
#include "main/code_020346f0.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b494c.h"
#include "code_020c39b8.h"
#include "code_020c2078.h"
#include "code_020cc1b8.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0201cf54.h"
#include "main/code_0202c330.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_0202ad04.h"
#include "main/code_02088c34.h"
#include "main/code_0201f150.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "ov012/code_020fa484.h"
#include "main/code_0201ce4c.h"
#include "main/code_02085d20.h"
#include "ov015/code_02108400.h"

extern "C" char SDK_OVERLAY_OV015_ID[];

#pragma thumb on

inline UnkStruct_0202b5b0::~UnkStruct_0202b5b0() {}

inline UnkStruct_0202b57c::~UnkStruct_0202b57c() {
    data_020f3988 = 0;
}

void func_ov012_020faee4() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

inline UnkStruct_020fad90::~UnkStruct_020fad90() {}

UnkStruct_020fad90::UnkStruct_020fad90() {
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    func_0201ef40(OFFSET_PTR(Unk0201f034, this, 8));
    func_0201f074(OFFSET_PTR(Unk0201f034, this, 8), 4);
    func_0201f114(OFFSET_PTR(Unk0201f034, this, 8), 8);
    func_0201f0f4(OFFSET_PTR(Unk0201f034, this, 8), 0x60);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0xa00;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_0201ca90(data_020f18bc, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000, 0x8000,
                  0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov012_020faee4);
    func_020b1064(1);
    GX_VBlankIntr(1);
    u16 t = reg_OS_IME;
    reg_OS_IME = 1;
}

// non-matching: size: the stores to mUnk_5808 and mUnk_600c and the mUnk_6010 constructor with a fresh movs r1, #0 come
// before the call to func_02098fac, and the func_ov015_02108424 call is passed straight to func_020b20e8 vs the call to
// func_02098fac before those stores, the mUnk_6010 constructor taking r1 left at 0 by them, and movs r1, #1 and muls
// after the func_ov015_02108424 call; 4 bytes smaller
UnkStruct_020faa78::UnkStruct_020faa78() : mUnk_5808(0), mUnk_600c(0), mUnk_6010(0) {
    func_02098fac(&mUnk_579c);
    mUnk_6038 = 0;
    mUnk_603c = 0;
    mUnk_6040 = 0;
    mUnk_6044 = 1;
    mUnk_6046 = 0;
    func_ov012_020fa3a4();
    mUnk_603c = func_020b20e8(func_ov015_02108424());
    mUnk_6040 = func_020b20e8(0xf000);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    data_ov012_020fb380 = this;
}

// non-matching: sched: the call to func_02098f18 comes before the mUnk_6010 destructor call, and the pool words for the
// offsets 0x579c and 0x6010 are in the order 0x579c, 0x6010 vs the call to func_02098f18 after the mUnk_6010
// destructor call, and the pool words in the order 0x6010, 0x579c
UnkStruct_020faa78::~UnkStruct_020faa78() {
    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
        UnkStruct_0209a610 *p = mUnk_5808;
        if (p != 0) {
            p->UnkStruct_0209a610::~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
    if (mUnk_603c != 0) {
        func_020b20b0(mUnk_603c);
    }
    if (mUnk_6040 != 0) {
        func_020b20b0(mUnk_6040);
    }
    if (mUnk_600c != 0) {
        func_020b20b0(mUnk_600c);
    }
    func_020b1074(1, 0);
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    func_02098f18(&mUnk_579c);
}
