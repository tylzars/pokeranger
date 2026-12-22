#include "main/code_02063534.h"
#include "main/code_02062970.h"
#include "main/code_02001afc.h"
#include "main/code_02006e80.h"
#include "main/code_02062d9c.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b7ac8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02063534_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_02063534(Unk02063384 *a) {
    FSFile f;
    Unk020b4f84 g;
    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, "menu/base.dat");
    a->mUnk_048 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_048, 0);
    DC_FlushRange(a->mUnk_048, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_048, func_020b4554(&f));
    a->mUnk_038 = (s32) func_020b4f84(&g, 0);
    func_020b45b8(&f, "menu/disk.dat");
    a->mUnk_04c = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_04c, 0);
    DC_FlushRange(a->mUnk_04c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_04c, func_020b4554(&f));
    a->mUnk_03c = (s32) func_020b4f84(&g, 0);
    func_020b45b8(&f, "menu/point.dat");
    a->mUnk_050 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_050, 0);
    DC_FlushRange(a->mUnk_050, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_050, func_020b4554(&f));
    a->mUnk_040 = (s32) func_020b4f84(&g, 0);
    ((Unk02063534B *) a->mUnk_040)->mUnk_0c->mUnk_04 = 0x60;
    func_020b45b8(&f, data_020e7df8);
    a->mUnk_054 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_054, 0);
    DC_FlushRange(a->mUnk_054, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_054, func_020b4554(&f));
    a->mUnk_044 = (s32) func_020b4f84(&g, 0);
    if (func_02063534_inline(&f)) {
        FS_CloseFile(&f);
    }
}

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

inline UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

inline UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

inline UnkStruct_020636ac::UnkStruct_020636ac(u32 a) : UnkStruct_020aee8cB(a), UnkStruct_02000dd8((u32 *) mUnk_00, a) {}

Unk02063384::~Unk02063384() {
    func_02062d9c(this);
    func_020b20b0(mUnk_054);
    func_020b20b0(mUnk_050);
    func_020b20b0(mUnk_04c);
    func_020b20b0(mUnk_048);
}

Unk02063384::Unk02063384()
    : mUnk_000(0xf00), mUnk_038(0), mUnk_03c(0), mUnk_040(0), mUnk_044(0), mUnk_048(0), mUnk_04c(0), mUnk_050(0),
      mUnk_054(0), mUnk_058(0), mUnk_05c(0), mUnk_070(0), mUnk_100(0), mUnk_102(-1), mUnk_104(0), mUnk_106(0),
      mUnk_108(0), mUnk_109(0), mUnk_10a(0), mUnk_10b(0), mUnk_10c(0), mUnk_10d(-1), mUnk_10e(0), mUnk_110(0),
      mUnk_118(0), mUnk_11a(0), mUnk_11c(0), mUnk_11e(0), mUnk_120(0), mUnk_124(0), mUnk_128(0), mUnk_12c(0),
      mUnk_130(0), mUnk_144(0), mUnk_148(0), mUnk_149(8), mUnk_14a(0), mUnk_14b(0), mUnk_14c(0), mUnk_14d(0),
      mUnk_14e(1), mUnk_14f(0) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_060[i] = 0;
        mUnk_068[i] = 0;
    }
    for (i = 0; i < 15; i++) {
        mUnk_074[i] = 0;
        mUnk_0b0[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mUnk_0ec[i] = 0;
        mUnk_112[i] = 0;
    }
}

inline UnkStruct_020636ac::~UnkStruct_020636ac() {}

#pragma thumb off
