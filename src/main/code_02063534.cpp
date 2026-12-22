#include "main/code_020aee8c.h"
#include "main/code_02063534.h"
#include "main/code_02063384.h"
#include "main/code_02029640.h"
#include "main/code_020d93b4.h"
#include "main/code_0206fd84.h"
#include "main/code_02062970.h"
#include "main/code_02001afc.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b7ac8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

InfoHpGaugePointObj::InfoHpGaugePointObj(u16 a) : InfoHpGaugeObj(a) {
    mUnk_4c = 0x1000;
    mUnk_50 = 0;
    mUnk_51 = 0;
    mUnk_52 = 0;
}

InfoHpGaugePointObj::InfoHpGaugePointObj(InfoHpGaugePointObj &a) : InfoHpGaugeObj(a) {
    mUnk_4c = a.mUnk_4c;
    mUnk_50 = a.mUnk_50;
    mUnk_51 = a.mUnk_51;
    mUnk_52 = a.mUnk_52;
}

void InfoHpGaugePointObj::vfunc_08() {
    s32 b[4];
    switch (mUnk_51) {
        case 0:
        case 1:
            func_0202a148(this, mUnk_50);
            break;
        case 2:
        case 3:
        case 4:
            mUnk_52 = mUnk_52 - 1;
            if (mUnk_52 == 0) {
                func_02029e7c(this, 0);
                func_02029ee4(this, 1);
                if (mUnk_51 == 4) {
                    mUnk_51 = 5;
                    mUnk_52 = 60;
                } else if (mUnk_51 == 3) {
                    mUnk_51 = 1;
                    func_0202a148(this, mUnk_50);
                } else {
                    mUnk_51 = 0;
                    func_0202a148(this, mUnk_50);
                }
            } else {
                if (mUnk_52 >= 10) {
                    mUnk_4c = mUnk_4c - 0x200;
                    if (mUnk_4c < 0x800) {
                        mUnk_4c = 0x800;
                        func_0202a148(this, 2);
                    }
                } else {
                    mUnk_4c = mUnk_4c + 0x200;
                    if (mUnk_4c > 0x1000) {
                        mUnk_4c = 0x1000;
                    }
                    if (mUnk_51 == 4) {
                        func_0202a148(this, 4);
                    } else {
                        func_0202a148(this, mUnk_50);
                    }
                }
                __clear(b, 16);
                b[0] = mUnk_4c;
                b[3] = mUnk_4c;
                func_02029640(this);
                func_0202967c(this, b);
            }
            break;
        case 5:
            mUnk_52 = mUnk_52 - 1;
            if (mUnk_52 == 0) {
                mUnk_51 = 0;
                func_0202a148(this, mUnk_50);
            }
            break;
    }
}

void func_020639a0(InfoHpGaugePointObj *a, int b, int c) {
    if (a->mUnk_51 == 3) {
        if (func_0202a140(a) != 2) {
            func_0202a148(a, 1);
        }
        if (b != 0) {
            a->mUnk_51 = 4;
        } else {
            a->mUnk_51 = 2;
        }
    }
    if (a->mUnk_51 == 1) {
        if (c == 0) {
            a->mUnk_51 = 0;
        } else {
            a->mUnk_52 = 20;
            if (b != 0) {
                a->mUnk_51 = 4;
            } else {
                a->mUnk_51 = 2;
            }
            a->mUnk_4c = 0x1000;
            func_02029e7c(a, 0x100);
            func_02029ee4(a, 0);
            func_0202a148(a, 4);
        }
    }
    a->mUnk_50 = 1;
}

void func_02063924(InfoHpGaugePointObj *a, int b, int c) {
    u8 s = a->mUnk_51;
    if (s == 2 || s == 4) {
        if (func_0202a140(a) != 2) {
            func_0202a148(a, b);
        }
        a->mUnk_51 = 3;
    } else if (s == 0 || s == 5) {
        if (c == 0) {
            a->mUnk_51 = 1;
        } else {
            a->mUnk_52 = 20;
            a->mUnk_51 = 3;
            a->mUnk_4c = 0x1000;
            func_02029e7c(a, 0x100);
            func_02029ee4(a, 0);
        }
    }
    a->mUnk_50 = b;
}

static inline s32 func_02063534_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(func_020b20e8(a))), HeapExp((u32 *) get(), a) {}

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

inline HSN::HeapExpBuf::~HeapExpBuf() {}

Unk02063384::~Unk02063384() {
    func_02062d9c(this);
    func_020b20b0(mUnk_054);
    func_020b20b0(mUnk_050);
    func_020b20b0(mUnk_04c);
    func_020b20b0(mUnk_048);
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
    func_020b45b8(&f, "menu/boost.dat");
    a->mUnk_054 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_054, 0);
    DC_FlushRange(a->mUnk_054, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_054, func_020b4554(&f));
    a->mUnk_044 = (s32) func_020b4f84(&g, 0);
    if (func_02063534_inline(&f)) {
        FS_CloseFile(&f);
    }
}

inline InfoHpGaugeObj::~InfoHpGaugeObj() {}
