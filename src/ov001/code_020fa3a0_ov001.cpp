#include "ov001/code_020fa3a0_ov001.h"
#include "main/code_020a410c.h"
#include "main/code_020a5d28.h"
#include "main/code_020a5df4.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "ov001/code_020fbba8.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020878ac.h"
#include "code_020c39b8.h"
#include "code_020c5094.h"
#include "code_020c1f28.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "ov001/code_020fb59c.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_020b46d8.h"
#include "code_020c4954.h"
#include "main/code_020b46fc.h"
#include "main/code_02003260.h"
#include "main/code_0201e754.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_020b27dc.h"
#include "main/code_020aef18.h"
#include "main/code_02001418.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_020b44a0.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_020d93b4.h"

#pragma thumb on

void func_ov001_020fad9c(Unk020fad9c *a) {
    u32 r6;
    u32 r5;
    s32 v;
    s32 x;
    s32 y;
    Unk020fb6ccB *d;
    Unk020fad9cE *e;
    if (a->mUnk_1c != 0) {
        func_020a60ec(&a->mUnk_10, 0xe2, 1);
        a->mUnk_1c = 0;
    }
    reg_GX_POWCNT;
    a->mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? 1 : 0;
    a->mUnk_0e = 1;
    v = func_020a5a10(data_020f4fb0, 0x32);
    r6 = a->mUnk_08;
    a->mUnk_08 = a->mUnk_08 + (v != 0 ? 2 : 1);
    if (a->mUnk_0e != 0) {
        r5 = a->mUnk_08;
        if (r5 % 0xc6c > 0x84 && r5 % 0xc6c < 0x12c) {
            x = (u32) a->mUnk_08 % 0xc6c + 0x12c;
            y = r6 % 0xc6c + 0x12c;
            x = x * x * x / 0x493e0 / 50;
            y = y * y * y / 0x493e0 / 50;
            if (x != y) {
                a->mUnk_20.func_v8(0x7f);
                a->mUnk_20.func_v2(0x50);
            }
        }
        if (r6 % 0xc6c < 0x12c && a->mUnk_08 % 0xc6c >= 0x12c) {
            func_020a5c0c(data_020f4fb8, 0x7f);
            func_020a5d28(data_020f4fb8, 0x2012);
        }
        if (r6 / 0xc6c != a->mUnk_08 / 0xc6c) {
            data_ov001_020ff620 = 0;
            d = a->mUnk_00;
            if (d != 0) {
                d->mUnk_00 = 0;
                d->mUnk_04 = 0;
                data_ov001_020ff620 = d;
                func_ov001_020fe8b8(&d->mUnk_08, 1, data_ov001_020ff604, 128, 128, data_ov001_020ff5ec, 64);
                func_ov001_020fe8b8(&d->mUnk_1c, 1, data_ov001_020ff5d8, 32, 32, data_ov001_020ff5c4, 64);
            }
            a->mUnk_0c = (a->mUnk_0c + 1) % 3;
            switch (a->mUnk_0c) {
                case 0:
                    e = a->mUnk_04;
                    if (e != 0) {
                        e->mUnk_00 = data_ov001_020fef90;
                        func_ov001_020fe8b8(&e->mUnk_04[0], 1, data_ov001_020ff5a4, 196, 102, data_ov001_020ff584, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[1], 1, data_ov001_020ff560, 181, 115, data_ov001_020ff53c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[2], 1, data_ov001_020ff51c, 130, 90, data_ov001_020ff4fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[3], 6, data_ov001_020ff4dc, 253, 50, data_ov001_020ff4bc, 64);
                        func_ov001_020fea0c(&e->mUnk_04[4], 6, data_ov001_020feb40, 16, 8, data_ov001_020feafc, 16);
                        func_ov001_020fe8b8(&e->mUnk_04[5], 3, data_ov001_020ff4a4, 256, 32, data_ov001_020ff48c, 32);
                        e->mUnk_00 = data_ov001_020fef6c;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff474, 256, 192, data_ov001_020ff45c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 1, data_ov001_020ff448, 108, 47, data_ov001_020ff434, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 1, data_ov001_020ff420, 108, 47, data_ov001_020ff40c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 1, data_ov001_020ff3f8, 108, 47, data_ov001_020ff3e4, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 1, data_ov001_020ff3d0, 18, 23, data_ov001_020ff3bc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 1, data_ov001_020ff3a8, 6, 7, data_ov001_020ff394, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[12], 1, data_ov001_020ff37c, 36, 180, data_ov001_020ff364, 64);
                    }
                    break;
                case 1:
                    e = a->mUnk_04;
                    if (e != 0) {
                        e->mUnk_00 = data_ov001_020fef90;
                        func_ov001_020fe8b8(&e->mUnk_04[0], 1, data_ov001_020ff5a4, 196, 102, data_ov001_020ff584, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[1], 1, data_ov001_020ff560, 181, 115, data_ov001_020ff53c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[2], 1, data_ov001_020ff51c, 130, 90, data_ov001_020ff4fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[3], 6, data_ov001_020ff4dc, 253, 50, data_ov001_020ff4bc, 64);
                        func_ov001_020fea0c(&e->mUnk_04[4], 6, data_ov001_020feb40, 16, 8, data_ov001_020feafc, 16);
                        func_ov001_020fe8b8(&e->mUnk_04[5], 3, data_ov001_020ff4a4, 256, 32, data_ov001_020ff48c, 32);
                        e->mUnk_00 = data_ov001_020fef84;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff34c, 256, 192, data_ov001_020ff334, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 6, data_ov001_020ff320, 128, 150, data_ov001_020ff30c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 1, data_ov001_020ff2f8, 32, 32, data_ov001_020ff2e4, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 1, data_ov001_020ff2d0, 32, 16, data_ov001_020ff2bc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 1, data_ov001_020ff2a4, 16, 16, data_ov001_020ff28c, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 1, data_ov001_020ff274, 32, 16, data_ov001_020ff25c, 64);
                    }
                    break;
                case 2:
                    e = a->mUnk_04;
                    if (e != 0) {
                        func_ov001_020fb59c(e);
                        e->mUnk_00 = data_ov001_020fef60;
                        func_ov001_020fe8b8(&e->mUnk_04[6], 4, data_ov001_020ff244, 256, 192, data_ov001_020ff22c, 512);
                        func_ov001_020fe8b8(&e->mUnk_04[7], 6, data_ov001_020ff214, 217, 160, data_ov001_020ff1fc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[8], 3, data_ov001_020ff1e4, 100, 116, data_ov001_020ff1cc, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[9], 3, data_ov001_020ff1b4, 108, 141, data_ov001_020ff19c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[10], 3, data_ov001_020ff184, 256, 118, data_ov001_020ff16c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[11], 3, data_ov001_020ff154, 57, 110, data_ov001_020ff13c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[12], 3, data_ov001_020ff124, 72, 119, data_ov001_020ff10c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[13], 3, data_ov001_020ff0f4, 155, 78, data_ov001_020ff0dc, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[14], 3, data_ov001_020ff0c4, 55, 31, data_ov001_020ff0ac, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[15], 3, data_ov001_020ff094, 45, 36, data_ov001_020ff07c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[16], 3, data_ov001_020ff064, 80, 50, data_ov001_020ff04c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[17], 3, data_ov001_020ff034, 74, 44, data_ov001_020ff01c, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[18], 3, data_ov001_020ff004, 25, 22, data_ov001_020fefec, 32);
                        func_ov001_020fe8b8(&e->mUnk_04[19], 1, data_ov001_020fefd4, 32, 32, data_ov001_020fefbc, 64);
                        func_ov001_020fe8b8(&e->mUnk_04[20], 1, data_ov001_020fefa8, 35, 189, data_ov001_020fef94, 64);
                    }
                    break;
            }
        }
        if ((r6 - 1) / 0xc6c != (a->mUnk_08 - 1) / 0xc6c) {
            a->mUnk_18 = 60;
        }
        if (func_020a60dc(&a->mUnk_10) == 0 && (r6 - 1) % 0xc6c < 0x168 && (a->mUnk_08 - 1) % 0xc6c >= 0x168) {
            a->mUnk_1c = 1;
            a->mUnk_18 = 0;
            a->mUnk_14 = 0x7f;
        }
    } else if (a->mUnk_0f == 0 && func_020a60dc(&a->mUnk_10) == 0 && a->mUnk_08 % 0xc6c > 13) {
        a->mUnk_1c = 1;
        a->mUnk_18 = 0;
        a->mUnk_14 = 0x7f;
    }
    if (a->mUnk_18 != 0) {
        a->mUnk_18 = a->mUnk_18 - 1;
        if (a->mUnk_18 == 0) {
            func_020a60cc(&a->mUnk_10, 1);
        }
        func_020a5f3c(data_020f4fb4, a->mUnk_14 * a->mUnk_18 / 60);
    } else {
        func_020a5f3c(data_020f4fb4, a->mUnk_14);
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

inline State0::State0() : mUnk_04(0), mUnk_08(0) {
    VBlankIntrWait();
    reg_G2S_DB_BG0OFS = 0xaa0000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x5d67;
}

inline State1::State1() : mUnk_04(0), mUnk_08(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 1;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0xa0b4;
    func_02020294(data_020f18c8, 30);
}

inline State2::State2() : mUnk_04(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0x840000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x3c82;
    func_02020294(data_020f18c8, 30);
}

void func_ov001_020facc4(s32 a, s16 b) {
    s32 c;
    s32 *p;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    c = (s32) ((_ll_mul(b, 31) + 0x800) >> 12);
    p = &data_ov001_020feef4;
    if (*p >= c) {
        p = &c;
    }
    if ((s16) *p != 0) {
        reg_G3_POLYGON_ATTR = ((s16) *p << 16) | 0x0a0000c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = a != 0 ? 0 : 0x7fff;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0xffec;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    }
}

void func_ov001_020fac00(UnkStruct_020fb6cc *a) {
    u32 r;
    if (a->mUnk_0e != 0) {
        r = a->mUnk_08 % 0xc6c;
        if (r < 300) {
            func_ov001_020fe120(a->mUnk_00, r);
        } else if (r < 360) {
            func_ov001_020facc4(0, 0x1000);
        } else {
            func_ov001_020fdd6c(a->mUnk_04, r);
            if (r < 90) {
                func_ov001_020facc4(1, (s16) (((90 - r) << 12) / 90));
            } else if (r >= 360 && r < 470) {
                func_ov001_020facc4(0, (s16) (((470 - r) << 12) / 90));
            } else if (r >= 0xc12 && r < 0xc6c) {
                func_ov001_020facc4(1, (s16) (((r - 0xc12) << 12) / 90));
            }
        }
    } else {
        func_ov001_020fdd6c(a->mUnk_04, a->mUnk_08);
    }
}

void func_ov001_020fabd4(Unk020fab80 *a, s32 b, Unk020fab80B c) {
    void *p = ::operator new(b);
    if (p == 0) {
        func_020d35ac(data_020ef56c, data_ov001_020feed8);
        func_020d2c84();
    }
    a->mUnk_00 = p;
    a->mUnk_08 = b;
}

void func_ov001_020fab80(Unk020fab80 *a, s32 b) {
    if (b != 0) {
        Unk020fab80B v;
        Unk020fab80B w;
        func_ov001_020fabd4(a, b, *(Unk020fab80B *) __clear(&v, 1));
        __clear(&w, 1);
        func_020d342c((u8 *) a->mUnk_00 + a->mUnk_04, 0, b);
        a->mUnk_04 += b;
    }
}

Unk020fab80 *func_ov001_020fab58(Unk020fab80 *a) {
    s32 b = a->mUnk_04;
    s32 c;
    __clear(&c, 1);
    a->mUnk_04 -= b;
    if (a->mUnk_00 != 0) {
        ::operator delete(a->mUnk_00);
    }
    return a;
}

s32 State2::func_v2() {
    mUnk_04++;
    if (mUnk_04 == 270) {
        func_020201cc(data_020f18c8, 30);
        func_020201a8(data_020f18c8, 30);
    }
    return mUnk_04 > 300;
}

s32 State1::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if (mUnk_04 > 120 && ((mUnk_04 / 30) & 1)) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (mUnk_04 > 90 && (mUnk_04 > 0xe10 || data_020f1874->mUnk_10 != 0)) {
            mUnk_08 = 1;
            func_020201a8(data_020f18c8, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 State0::func_v2() {
    if (mUnk_08 == 0) {
        mUnk_04++;
        if ((mUnk_04 / 30) & 1) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (data_020f1874->mUnk_10 != 0) {
            mUnk_08 = 1;
            func_020201a8(data_020f18c8, 30);
        }
    } else {
        mUnk_08++;
        if (mUnk_08 > 30) {
            return 1;
        }
        return 0;
    }
    return 0;
}

inline UnkStruct_020fa568::~UnkStruct_020fa568() {}

inline State2::~State2() {}

inline State1::~State1() {}

inline State0::~State0() {}

struct Unk020fa684B {
    UnkStruct_020fb6cc *mUnk_00;
};

struct Unk020fa684A {
    Unk020fa684A(UnkStruct_020fb6cc *a) : mUnk_00(a) {}
    ~Unk020fa684A() {
        delete mUnk_00;
    }
    Unk020fa684B func_ov001_020fa684_inline3() {
        UnkStruct_020fb6cc *p = mUnk_00;
        mUnk_00 = 0;
        Unk020fa684B r;
        r.mUnk_00 = p;
        return r;
    }

    UnkStruct_020fb6cc *mUnk_00;
};

static inline void func_ov001_020fa684_inline2(ModeWarning *t, Unk020fa684B a) {
    UnkStruct_020fb6cc *b = a.mUnk_00;
    UnkStruct_020fb6cc *o = t->mUnk_34;
    if (o != a.mUnk_00) {
        delete o;
        t->mUnk_34 = b;
    }
}

static inline void func_ov001_020fa684_inline(Unk020fab80 *a, s32 n) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    func_ov001_020fab80(a, n);
}

// non-matching: frame, order: movs r0, #0 and three str r0 before the add forming the address vs add r0 first and three
// str r2 after movs r2, #0 at +0xec, +0x14c and +0x1ac; 9 words differ (first +0xec)
ModeWarning::ModeWarning() {
    State0 *p;
    Unk020fab80 g1;
    Unk020fab80 g2;
    Unk020fab80 g3;
    FSFile f1;
    FSFile f2;
    FSFile f3;
    mUnk_34 = 0;
    p = new State0;
    mUnk_38 = p;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    func_0201ef40(OFFSET_PTR(Unk0201f034, this, 8));
    func_0201f074((Unk0201f034 *) &mUnk_00, 4);
    func_0201f0b4((Unk0201f034 *) &mUnk_00, 3);
    func_0201f094((Unk0201f034 *) &mUnk_00, 0x70);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x8084;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    VBlankIntrWait();
    func_020b46d8(&f1, data_ov001_020fede4);
    func_ov001_020fa684_inline(&g1, (func_020b4554(&f1) + 15) & ~15);
    func_020b44a0(&f1, g1.mUnk_00, 0);
    DC_FlushRange(g1.mUnk_00, g1.mUnk_04);
    func_020c4bc4(g1.mUnk_00, 0, g1.mUnk_04);
    func_ov001_020fab58(&g1);
    if ((f1.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f1);
    }
    func_020b46d8(&f2, data_ov001_020fedfc);
    func_ov001_020fa684_inline(&g2, (func_020b4554(&f2) + 15) & ~15);
    func_020b44a0(&f2, g2.mUnk_00, 0);
    DC_FlushRange(g2.mUnk_00, g2.mUnk_04);
    GXS_LoadBGPltt(g2.mUnk_00, 0, g2.mUnk_04);
    func_ov001_020fab58(&g2);
    if ((f2.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f2);
    }
    func_020b46d8(&f3, data_ov001_020fee14);
    func_ov001_020fa684_inline(&g3, (func_020b4554(&f3) + 15) & ~15);
    func_020b44a0(&f3, g3.mUnk_00, 0);
    DC_FlushRange(g3.mUnk_00, g3.mUnk_04);
    func_020c4f04(g3.mUnk_00, 0, g3.mUnk_04);
    func_ov001_020fab58(&g3);
    if ((f3.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f3);
    }
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    func_0201e54c(&data_020f18c8->mUnk_08, 4);
    {
        Unk020fa684A m(new UnkStruct_020fb6cc);
        func_ov001_020fa684_inline2(this, m.func_ov001_020fa684_inline3());
    }
    func_020202dc(data_020f18c8, 30);
    func_02020294(data_020f18c8, 30);
}

ModeWarning::~ModeWarning() {
    VBlankIntrWait();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, 0);
    if (mUnk_38 != 0) {
        delete mUnk_38;
    }
    delete mUnk_34;
}

void ModeWarning::func_v119() {
    func_ov001_020fac00(mUnk_34);
}

UnkStruct_0201e8d0B *ModeWarning::func_v118() {
    if (mUnk_38->func_v2()) {
        if (dynamic_cast<State0 *>(mUnk_38)) {
            delete mUnk_38;
            mUnk_38 = new State1;
        } else if (dynamic_cast<State1 *>(mUnk_38)) {
            delete mUnk_38;
            mUnk_38 = new State2;
        } else if (dynamic_cast<State2 *>(mUnk_38)) {
            return data_020f18e4;
        }
    }
    func_ov001_020fad9c((Unk020fad9c *) mUnk_34);
    return 0;
}

#pragma thumb off
#pragma thumb on
