#include "main/code_020aee8c.h"
#include "main/code_020621d8.h"
#include "main/code_02029640.h"
#include "main/code_020d93b4.h"
#include "main/code_0206fd84.h"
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
#include "main/code_02029ee4.h"
#include "main/code_0200140c.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"
#include "main/code_02029e68.h"
#include "main/code_0202a140.h"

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
    InitFile(&f);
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

enum Unk02063384A { Unk02063384A_0 };

void func_02063384(Unk02063384 *a) {
    Unk02063384A y6;
    Unk02063384A y5;
    Unk02063384A y4;
    Unk02063384A w4;
    Unk02063384A y3;
    Unk02063384A w3;
    Unk02063384A x2;
    s32 y2;
    Unk02063384A x5;
    s32 x = a->mUnk_11c + a->mUnk_120;
    s32 y = a->mUnk_11e + a->mUnk_124;
    u32 i;
    if (a->mUnk_058 == 0) {
        return;
    }
    func_02029f10(a->mUnk_058, x + 26, y + 19);
    y2 = y + 21;
    x2 = (Unk02063384A) x;
    x2 = (Unk02063384A) (x2 + 20);
    func_02029f10(a->mUnk_05c, x2, y2);
    func_02029f10(a->mUnk_070, x2, y2);
    if (func_0202a140(a->mUnk_060[0]) != 1) {
        i = 0;
        y3 = (Unk02063384A) y;
        y3 = (Unk02063384A) (y3 + 17);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 10 + 15), y3);
        }
    } else {
        i = 0;
        w3 = (Unk02063384A) y;
        w3 = (Unk02063384A) (w3 + 17);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 36 - 16), w3);
        }
    }
    if (func_0202a140(a->mUnk_068[0]) != 11) {
        i = 0;
        y4 = (Unk02063384A) y;
        y4 = (Unk02063384A) (y4 + 31);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 6 + 20), y4);
        }
    } else {
        i = 0;
        w4 = (Unk02063384A) y;
        w4 = (Unk02063384A) (w4 + 31);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 40 - 16), w4);
        }
    }
    i = 0;
    y5 = (Unk02063384A) y;
    y5 = (Unk02063384A) (y5 + 10);
    for (; i < 15; i++) {
        x5 = (Unk02063384A) (x + (i * 12 + 50));
        func_02029f10(a->mUnk_074[i], x5, y5);
        func_02029f10(a->mUnk_0b0[i], x5, y5);
    }
    i = 0;
    y6 = (Unk02063384A) y;
    y6 = (Unk02063384A) (y6 + 28);
    for (; i < 5; i++) {
        if (a->mUnk_109 & (1 << i)) {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y + 28 + a->mUnk_12c);
        } else {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y6);
        }
    }
}

void func_02063260(Unk02063384 *a) {
    u32 i;
    if (a->mUnk_058 == 0) {
        return;
    }
    func_02029f10(a->mUnk_058, -10, -17);
    func_02029f10(a->mUnk_05c, -16, -15);
    func_02029f10(a->mUnk_070, -16, -16);
    if (func_0202a140(a->mUnk_060[0]) != 1) {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], i * 10 - 21, -19);
        }
    } else {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], i * 36 - 52, -19);
        }
    }
    if (func_0202a140(a->mUnk_068[0]) != 11) {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], i * 6 - 16, -5);
        }
    } else {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], i * 40 - 52, -5);
        }
    }
    for (i = 0; i < 15; i++) {
        func_02029f10(a->mUnk_074[i], i * 12 + 14, -26);
        func_02029f10(a->mUnk_0b0[i], i * 12 + 14, -26);
    }
    for (i = 0; i < 5; i++) {
        func_02029f10(a->mUnk_0ec[i], i * 36 + 21, -8);
    }
}

struct Unk02062ea0A {
    UnkStruct_020b2690 *v;
    Unk02062ea0A() {}
    ~Unk02062ea0A() {}
};

void func_0206323c(Unk02063384 *a, Vec3 *b) {
    a->mUnk_14d = 1;
    a->mUnk_120 = b->x * 2;
    a->mUnk_124 = b->z * 2;
}

void func_02063218(Unk02063384 *a) {
    if (a->mUnk_14d != 0) {
        a->mUnk_14d = 0;
        a->mUnk_120 = 0;
        a->mUnk_124 = 0;
    }
}

static s8 data_020e7da8[8][4] = {{8, 14, 22, 28}, {10, 18, 28, 36}, {8, 18, 38, 48}, {8, 18, 38, 48},
                                 {8, 18, 38, 48}, {8, 18, 38, 48},  {8, 18, 38, 48}, {8, 18, 38, 48}};

static signed char data_020e7d3c[15] = {1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4};

void func_02062ea0(Unk02063384 *a) {
    Unk02062ea0A c;
    UnkStruct_020b2690 *b = (UnkStruct_020b2690 *) a;
    c.v = func_0200140c(&data_020f1864->mUnk_00, &b);
    UnkStruct_020b2690 *d;
    u32 i;
    if (a->mUnk_0b0[0] == 0) {
        a->mUnk_0b0[0] = new InfoHpGaugeObj(0);
        func_0202a088(a->mUnk_0b0[0], a->mUnk_038, 1, 1);
        func_02029f10(a->mUnk_0b0[0], 50, 10);
        func_0202a148(a->mUnk_0b0[0], data_020e7d3c[0]);
        func_02029ee4(a->mUnk_0b0[0], 1);
        for (i = 1; i < 15; i++) {
            a->mUnk_0b0[i] = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
            func_02029f10(a->mUnk_0b0[i], i * 12 + 50, 10);
            func_0202a148(a->mUnk_0b0[i], data_020e7d3c[i]);
            func_02029ee4(a->mUnk_0b0[i], 1);
        }
        if (a->mUnk_058 == 0) {
            a->mUnk_058 = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
            func_02029f10(a->mUnk_058, 26, 19);
            func_0202a148(a->mUnk_058, 0);
            func_02029ee4(a->mUnk_058, 1);
        }
    }
    if (a->mUnk_05c == 0) {
        a->mUnk_05c = new InfoHpGaugeObj(0);
        func_0202a088(a->mUnk_05c, a->mUnk_03c, 1, 1);
        func_02029f10(a->mUnk_05c, 20, 21);
        func_0202a148(a->mUnk_05c, 0);
        func_02029ee4(a->mUnk_05c, 1);
    }
    if (a->mUnk_060[0] == 0) {
        for (i = 0; i < 2; i++) {
            a->mUnk_060[i] = new InfoHpGaugeObj(*a->mUnk_05c);
            func_02029f10(a->mUnk_060[i], i * 10 + 15, 17);
            func_0202a148(a->mUnk_060[i], 1);
            func_02029ee4(a->mUnk_060[i], 1);
        }
        for (i = 0; i < 2; i++) {
            a->mUnk_068[i] = new InfoHpGaugeObj(*a->mUnk_05c);
            func_02029f10(a->mUnk_068[i], i * 6 + 20, 31);
            func_0202a148(a->mUnk_068[i], 11);
            func_02029ee4(a->mUnk_068[i], 1);
        }
    }
    if (a->mUnk_074[0] == 0) {
        a->mUnk_074[0] = new InfoHpGaugePointObj(0);
        func_0202a088(a->mUnk_074[0], a->mUnk_040, 3, 1);
        func_02029f10(a->mUnk_074[0], 50, 10);
        func_02029ee4(a->mUnk_074[0], 1);
        for (i = 1; i < 15; i++) {
            if (a->mUnk_074[i] == 0) {
                a->mUnk_074[i] = new InfoHpGaugePointObj(*a->mUnk_074[0]);
            }
            func_02029f10(a->mUnk_074[i], i * 12 + 50, 10);
            func_0202a148(a->mUnk_074[i], 1);
            func_02029ee4(a->mUnk_074[i], 1);
        }
    }
    if (a->mUnk_0ec[0] == 0) {
        a->mUnk_0ec[0] = new InfoHpGaugeObj(0x800);
        func_0202a088(a->mUnk_0ec[0], a->mUnk_044, 4, 1);
        func_02029f10(a->mUnk_0ec[0], 57, 28);
        func_02029ee4(a->mUnk_0ec[0], 1);
        func_02029f5c(a->mUnk_0ec[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (a->mUnk_0ec[i] == 0) {
            a->mUnk_0ec[i] = new InfoHpGaugeObj(*a->mUnk_0ec[0]);
        }
        func_02029f10(a->mUnk_0ec[i], i * 36 + 57, 28);
        func_0202a148(a->mUnk_0ec[i], i);
        func_02029ee4(a->mUnk_0ec[i], 1);
    }
    if (a->mUnk_070 == 0) {
        a->mUnk_070 = new InfoHpGaugeObj(*a->mUnk_0b0[0]);
        func_02029f10(a->mUnk_070, 20, 21);
        func_0202a148(a->mUnk_070, 5);
        func_02029f5c(a->mUnk_070, 1);
    }
    d = c.v;
    func_0200140c(&data_020f1864->mUnk_00, &d);
}

void func_02062d9c(Unk02063384 *a) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if (a->mUnk_074[i] != 0) {
            delete a->mUnk_074[i];
            a->mUnk_074[i] = 0;
        }
        if (a->mUnk_0b0[i] != 0) {
            delete a->mUnk_0b0[i];
            a->mUnk_0b0[i] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (a->mUnk_0ec[i] != 0) {
            delete a->mUnk_0ec[i];
            a->mUnk_0ec[i] = 0;
        }
    }
    if (a->mUnk_070 != 0) {
        delete a->mUnk_070;
        a->mUnk_070 = 0;
    }
    if (a->mUnk_058 != 0) {
        delete a->mUnk_058;
        a->mUnk_058 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (a->mUnk_060[i] != 0) {
            delete a->mUnk_060[i];
            a->mUnk_060[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (a->mUnk_068[i] != 0) {
            delete a->mUnk_068[i];
            a->mUnk_068[i] = 0;
        }
    }
    if (a->mUnk_05c != 0) {
        delete a->mUnk_05c;
        a->mUnk_05c = 0;
    }
}

void func_02062d74(Unk02063384 *a, s32 *b, s32 *c) {
    if (a->mUnk_05c != 0) {
        *b = func_02029ef4(a->mUnk_05c);
        *c = func_02029eec(a->mUnk_05c);
    } else {
        *b = 20;
        *c = 21;
    }
}

s32 func_02062d28(Unk02063384 *a, s32 b, s32 c) {
    s32 x;
    s32 y;

    if (a->mUnk_14e != 0 && a->mUnk_05c != 0) {
        func_02062d74(a, &x, &y);
        if (b >= x - 16 && b <= x + 16 && c >= y - 16 && c <= y + 16) {
            return 1;
        }
    }
    return 0;
}

void func_020629d0(Unk02063384 *a) {
    s32 e = 1;
    s32 f = 0;
    s32 d;
    s32 i;
    u8 m;
    s32 k;

    if (a->mUnk_058 != 0) {
        e = func_02029e68(a->mUnk_058);
    }
    for (i = 0; i < 5; i++) {
        if (a->mUnk_112[i] != 0) {
            a->mUnk_112[i]--;
            if ((a->mUnk_108 & (1 << i)) != 0 && a->mUnk_112[i] == 0) {
                a->mUnk_108 ^= 1 << i;
                f = 1;
            }
            if ((a->mUnk_109 & (1 << i)) != 0) {
                if (a->mUnk_112[i] == 0) {
                    a->mUnk_109 ^= 1 << i;
                    a->mUnk_12c = 0;
                    f = 1;
                } else if ((a->mUnk_112[i] >> 3 & 1) != 0) {
                    a->mUnk_12c = -36;
                } else {
                    a->mUnk_12c = 0;
                }
            }
        }
    }
    d = 0;
    if (a->mUnk_104 != a->mUnk_106 && e == 0) {
        func_02062244((Unk02062244 *) a);
        a->mUnk_149 = func_0206239c((Unk02062244 *) a, a->mUnk_102 - 1);
        d = 1;
    }
    if (a->mUnk_14a != 0) {
        a->mUnk_14a--;
    } else {
        if (a->mUnk_14f != 0) {
            a->mUnk_14f = 0;
            for (i = 0; i < 15; i++) {
                if (a->mUnk_074[i] != 0) {
                    if ((u8) (a->mUnk_074[i]->mUnk_51 + 252) <= 1) {
                        a->mUnk_14f = 1;
                        break;
                    }
                }
            }
        }
        if (a->mUnk_100 != a->mUnk_102) {
            if (a->mUnk_102 == -1) {
                a->mUnk_102 = a->mUnk_100;
                a->mUnk_149 = func_0206239c((Unk02062244 *) a, a->mUnk_102 - 1);
                if (e == 0) {
                    func_020625b0((Unk02062244 *) a, (u16) a->mUnk_102, (u16) a->mUnk_102, 1);
                }
                d = 1;
            } else {
                k = (u16) a->mUnk_102;
                if (a->mUnk_100 > a->mUnk_102) {
                    a->mUnk_102 = a->mUnk_102 + 1;
                    a->mUnk_14a = 6;
                } else {
                    a->mUnk_102 = a->mUnk_102 - 1;
                    if (a->mUnk_100 != a->mUnk_102) {
                        a->mUnk_14f = 1;
                    }
                    a->mUnk_14a = 3;
                }
                if (e == 0) {
                    func_020625b0((Unk02062244 *) a, k, (u16) a->mUnk_102, 1);
                }
                d = 1;
                if (a->mUnk_102 > 1) {
                    m = a->mUnk_149;
                    a->mUnk_149 = func_0206239c((Unk02062244 *) a, a->mUnk_102 - 1);
                    if (a->mUnk_149 < m) {
                        if (a->mUnk_149 == 1) {
                            a->mUnk_148 = 45;
                            a->mUnk_144 = 89;
                        } else if (a->mUnk_149 == 0) {
                            a->mUnk_148 = 45;
                            a->mUnk_144 = 90;
                        }
                    }
                }
            }
        }
    }
    func_020623e4((Unk02062244 *) a, (u16) a->mUnk_102, d);
    if (a->mUnk_148 != 0) {
        a->mUnk_148--;
        if (a->mUnk_148 == 0 && a->mUnk_100 != 0) {
            a->mUnk_134.func_v2(a->mUnk_144);
        }
    }
    if (f != 0 || a->mUnk_10c != a->mUnk_10d || a->mUnk_10a != a->mUnk_10b || a->mUnk_110 != a->mUnk_10e) {
        a->mUnk_10d = a->mUnk_10c;
        a->mUnk_10b = a->mUnk_10a;
        a->mUnk_10e = a->mUnk_110;
        if (e == 0) {
            func_02062280((Unk02062244 *) a, a->mUnk_10a);
        }
    }
    switch (a->mUnk_130) {
        case 0:
            a->mUnk_11e = 0;
            a->mUnk_11c = a->mUnk_11e;
            break;
        case 1:
            if (a->mUnk_11e > -36) {
                a->mUnk_11e -= 3;
                a->mUnk_11c -= 3;
            } else {
                a->mUnk_11e = -36;
                a->mUnk_11c = -36;
                a->mUnk_130 = 4;
            }
            break;
        case 2:
            if (a->mUnk_11e > -21) {
                a->mUnk_11e -= 3;
                a->mUnk_11c -= 3;
            } else {
                a->mUnk_11e = -21;
                a->mUnk_11c = -21;
                a->mUnk_130 = 4;
            }
            break;
        case 3:
            if (a->mUnk_11e < 0) {
                a->mUnk_11e += 3;
                a->mUnk_11c += 3;
            } else {
                a->mUnk_11e = 0;
                a->mUnk_11c = 0;
                a->mUnk_130 = 0;
            }
            break;
        case 4:
            break;
    }
    func_02063384(a);
}

void func_02062970(Unk02063384 *a, s32 b, s32 c) {
    s32 d = 1;

    if (a->mUnk_058 != 0) {
        d = func_02029e68(a->mUnk_058);
    }
    func_02062958(a, b);
    func_02062940(a, c);
    a->mUnk_102 = a->mUnk_100;
    if (d == 0) {
        func_02062244((Unk02062244 *) a);
        func_020625b0((Unk02062244 *) a, (u16) a->mUnk_102, (u16) a->mUnk_102, 1);
    }
    func_020623e4((Unk02062244 *) a, (u16) a->mUnk_102, 1);
}

void func_02062958(Unk02063384 *a, s32 b) {
    if (b > 90) {
        b = 90;
    }
    if (b < 0) {
        b = 0;
    }
    a->mUnk_100 = b;
}

void func_02062940(Unk02063384 *a, s32 b) {
    if (b > 90) {
        b = 90;
    }
    if (b < 0) {
        b = 0;
    }
    a->mUnk_104 = b;
}

void func_0206292c(Unk02063384 *a) {
    if (a->mUnk_100 > 0) {
        a->mUnk_100--;
    }
}

void func_0206291c(Unk02063384 *a, u32 b) {
    if (b > 5) {
        b = 5;
    }
    a->mUnk_10a = b;
}

void func_02062908(Unk02063384 *a, u32 b) {
    if (b > 100) {
        b = 100;
    }
    a->mUnk_110 = (u8) b;
}

void func_020628f8(Unk02063384 *a, u32 b) {
    if (b > 5) {
        b = 5;
    }
    a->mUnk_10c = b;
}

void func_020628b8(Unk02063384 *a, s32 b) {
    s32 i;

    a->mUnk_109 |= 1 << b;
    a->mUnk_112[b] = 120;
    for (i = 0; i < 5; i++) {
        if (a->mUnk_0ec[i] != 0) {
            func_02029f5c(a->mUnk_0ec[i], 1);
        }
    }
}

void func_020627e0(Unk02063384 *a, s32 b) {
    s32 i;
    s32 n;

    a->mUnk_110 += b;
    a->mUnk_118 += 50;
    if (a->mUnk_110 < 0) {
        a->mUnk_10a += a->mUnk_110 / 100 - 1;
        a->mUnk_110 = a->mUnk_110 % 100 + 100;
        if (a->mUnk_10a < 0) {
            a->mUnk_10a = 0;
            a->mUnk_110 = 0;
        }
    } else if (a->mUnk_110 >= 100) {
        n = a->mUnk_110 / 100;
        a->mUnk_110 %= 100;
        for (i = 0; i < n; i++) {
            if (a->mUnk_10a + 1 > a->mUnk_10c) {
                a->mUnk_10a = a->mUnk_10c;
                a->mUnk_110 = 0;
                break;
            }
            a->mUnk_108 |= 1 << a->mUnk_10a;
            a->mUnk_112[a->mUnk_10a] = 60;
            a->mUnk_10a++;
        }
    } else if (a->mUnk_10a >= a->mUnk_10c) {
        a->mUnk_110 = 0;
    }
}

void func_02062718(Unk02062244 *a, s32 b) {
    u32 c;
    if (a->mUnk_58 != 0) {
        func_02029f5c(a->mUnk_58, b);
        func_02029f5c(a->mUnk_5c, b);
        if (b != 0) {
            for (c = 0; c < 2; c++) {
                func_02029f5c((&a->mUnk_60)[c], 1);
            }
            for (c = 0; c < 2; c++) {
                func_02029f5c((&a->mUnk_68)[c], 1);
            }
            for (c = 0; c < 15; c++) {
                func_02029f5c(a->mUnk_b0[c], 1);
                func_02029f5c(a->mUnk_74[c], 1);
            }
            for (c = 0; c < 5; c++) {
                func_02029f5c(a->mUnk_ec[c], 1);
            }
            func_02029f5c(a->mUnk_70, 1);
        } else {
            func_020625b0(a, a->mUnk_100, a->mUnk_100, 0);
            func_020623e4(a, a->mUnk_100, 1);
            func_02062280(a, a->mUnk_10a);
            func_02062244(a);
        }
    }
}

s32 func_02062700(Unk02063384 *a) {
    if (a->mUnk_058 != 0) {
        return func_02029e68(a->mUnk_058);
    }
    return 1;
}

void func_020625b0(Unk02062244 *a, u32 b, u32 c, s32 d) {
    u32 f = c;
    s32 n;
    u32 i;
    u32 g;
    s32 z = 0;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;

    n = a->mUnk_104;
    if (n > 15) {
        n = 15;
    }
    if (c >= 15) {
        f = (u16) ((s32) c % 15);
        if (f == 0) {
            f = 15;
        }
        if ((s32) b / 15 == (s32) c / 15) {
            if (b < c && f == 1) {
                for (i = 0; i < n; i++) {
                    func_020639a0(a->mUnk_74[i], z, z);
                }
            }
            if (b > c && f == 15) {
                func_020639a0(a->mUnk_74[0], 0, 0);
                for (i = 1; i < n; i++) {
                    func_02063924(a->mUnk_74[i], 3, 0);
                }
            }
        }
    }
    i = 0;
    g = f - 1;
    for (; i < n; i++) {
        func_02029f5c(a->mUnk_b0[i], z0);
        func_02029f5c(a->mUnk_74[i], z1);
        if (i >= f) {
            func_020639a0(a->mUnk_74[i], a->mUnk_14f, d);
        } else if (i == g) {
            func_02063924(a->mUnk_74[i], z2, d);
        } else {
            func_02063924(a->mUnk_74[i], 3, d);
        }
    }
    for (; i < 15; i++) {
        func_02029f5c(a->mUnk_b0[i], 1);
        func_02029f5c(a->mUnk_74[i], 1);
    }
    func_0202a148(a->mUnk_60, (s32) c / 10 + 1);
    func_0202a148(a->mUnk_64, (s32) c % 10 + 1);
}

void func_020623e4(Unk02062244 *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 k;
    s32 h;

    if (a->mUnk_74[0] == 0) {
        return;
    }
    if (b != 0) {
        g = func_0206239c(a, b - 1);
    } else {
        g = func_0206239c(a, 0);
    }
    if (g == 2) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 2;
        e = f + 18;
    } else if (g == 3) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 194;
        e = f + 2;
    } else if (g >= 4) {
        k = (g - 4) * 64;
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 0x102 + k;
        e = f + 194 + k;
    } else if (g == 1) {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 50;
        e = f + 18;
    } else {
        f = a->mUnk_40->mUnk_0c->mUnk_00;
        d = f + 34;
        e = f + 18;
    }
    if (c != 0) {
        func_020b6674(data_020f5008, 55, d, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 50, 14);
        func_020b6674(data_020f5008, 55, e, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 18, 14);
        func_020b6674(data_020f5008, 55, a->mUnk_40->mUnk_0c->mUnk_00 + 162,
                      *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 34, 14);
        func_020b6674(data_020f5008, 55, a->mUnk_40->mUnk_0c->mUnk_00 + 242,
                      *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 66, 14);
    }
    if (a->mUnk_14f != 0) {
        a->mUnk_14b = 0;
    }
    if (a->mUnk_14b >= data_020e7da8[g][3]) {
        a->mUnk_14b = 0;
    } else {
        h = a->mUnk_14b;
        if (h == 0) {
            c = 1;
        } else if (a->mUnk_14b == data_020e7da8[g][0]) {
            if (g >= 3) {
                d += 16;
            } else {
                d += 64;
            }
            c = 1;
        } else if (h == data_020e7da8[g][1]) {
            if (g >= 3) {
                d += 32;
            } else {
                d += 128;
            }
            c = 1;
        } else if (h == data_020e7da8[g][2]) {
            if (g >= 3) {
                d += 16;
            } else {
                d += 64;
            }
            c = 1;
        }
        a->mUnk_14b++;
    }
    if (c != 0) {
        func_020b6674(data_020f5008, 55, d, *(s32 *) a->mUnk_74[0]->mUnk_24->mUnk_04->mUnk_00 + 2, 14);
    }
}

u8 func_0206239c(Unk02062244 *a, u16 b) {
    s32 c;
    if ((u32) b >= 15) {
        return b / 15 + 2;
    }
    c = a->mUnk_104;
    if (c > 15) {
        c = 8;
    } else {
        c = c - (c >> 1);
    }
    if (b > c) {
        return 2;
    }
    if (b > c - (c >> 1)) {
        return 1;
    }
    return 0;
}

static signed char data_020e7d60[20] = {0, 4, 8, 12, 0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15};

enum Unk02062280A { Unk02062280A_0 };

void func_02062280(Unk02062244 *a, u16 b) {
    Unk02062280A g;
    Unk02062280A e;
    Unk02062280A h;
    Unk02062280A k;
    Unk02062280A m;
    Unk02062280A n;
    s32 c = a->mUnk_110 / 10 + 1;
    s32 d = a->mUnk_44->mUnk_0c->mUnk_00;
    e = (Unk02062280A) * (s32 *) a->mUnk_ec[0]->mUnk_24->mUnk_04->mUnk_00;
    s32 i = a->mUnk_10c - 1;
    g = (Unk02062280A) (c * 2);
    h = (Unk02062280A) d;
    h = (Unk02062280A) (h + 0x20);
    k = (Unk02062280A) ((16 - c) * 2);
    m = (Unk02062280A) (e + g);
    n = (Unk02062280A) (d + 0x40 + g);
    s32 j;
    Unk02062244 *p;

    for (; i >= 0; i--) {
        j = i * 4;
        p = (Unk02062244 *) ((u8 *) a + j);
        func_02029f5c(p->mUnk_ec[0], 0);
        if ((a->mUnk_108 & (1 << i)) != 0) {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[3]);
        } else if (i < b) {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[1]);
        } else if (i == b) {
            func_020b6674(data_020f5008, 55, h, e, g);
            func_020b6674(data_020f5008, 55, n, m, k);
            func_0202a148(p->mUnk_ec[0], data_020e7d60[j]);
        } else {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[2]);
        }
    }
    for (; i >= 0; i--) {
        func_02029f5c(a->mUnk_ec[i], 0);
    }
}

void func_02062244(Unk02062244 *a) {
    a->mUnk_106 = a->mUnk_104;
    func_0202a148(a->mUnk_68, a->mUnk_104 / 10 + 11);
    func_0202a148(a->mUnk_6c, a->mUnk_104 % 10 + 11);
}

inline InfoHpGaugeObj::~InfoHpGaugeObj() {}

void func_02062218(Unk02063384 *a, s32 b) {
    a->mUnk_14c = b;
    if (a->mUnk_070 != 0) {
        if (a->mUnk_14c != 0) {
            func_02029f5c(a->mUnk_070, 0);
        } else {
            func_02029f5c(a->mUnk_070, 1);
        }
    }
}
