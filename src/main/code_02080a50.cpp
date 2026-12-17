#include "main/code_02080a50.h"
#include "main/code_0208c954.h"
#include "main/code_02083c0c.h"
#include "main/code_0207018c.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline s32 func_02080a50_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02080a50_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline void func_02080a50_inline3(Unk020f4fd0 *g) {
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *r;
    FSFile f;
    s32 i;
    s32 n;
    s32 s;
    const u8 *u;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = func_020b2118(12);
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
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

// non-matching: pool, regs, order: the load of the word at +0x5fe0 (ldr r3, [r5, r0]) comes before the adds r0, r5, #0
// that sets up the first call argument, and before the pool load of data_020f398c; here both come first (7 words)
void UnkStruct_02081964::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 k = 0;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fcc[0] = new Unk020295fc(32);
        func_0202a088(mUnk_5fcc[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fcc[j] = new Unk020295fc(*mUnk_5fcc[0]);
        }
    }
    e = func_0208cc4c(this, data_020f398c->mUnk_00[mUnk_5fe0].mUnk_00->mUnk_2c->mUnk_08);
    if (e != -1 && mUnk_0034 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1) {
        n = func_0202c408(data_020f398c, mUnk_5fe0);
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fcc[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fcc[i], e);
                func_02029eb4(mUnk_5fcc[i]);
                func_02029f5c(mUnk_5fcc[i], k);
            } else {
                func_02029f5c(mUnk_5fcc[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fcc[i], 1);
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb310);
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc8 = new Unk020295fc(32);
        func_0202a088(mUnk_5fc8, (s32) q, 1, 1);
        func_02029eb4(mUnk_5fc8);
        func_02029ee4(mUnk_5fc8, 1);
        func_02029f10(mUnk_5fc8, 0, 210);
        func_02029f5c(mUnk_5fc8, 1);
    }
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_02081964::func_v32() {
    if (mUnk_0034 != 0) {
        func_0207018c(data_020f4724, 1);
        func_02029f5c(mUnk_5fc8, 0);
    } else {
        func_02070578(data_020f4724, mUnk_5fdc, 0);
        func_02029f5c(mUnk_5fc8, 1);
    }
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size, frame: the sum of the object pointer and 0x2804 is formed again at each call (ldr r0, pool;
// adds r0, r5, r0); here it is kept in r4 and r6 and one stack slot; 36 bytes smaller
void UnkStruct_02081964::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    t = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    r = func_0208cc18(this, 0, b);
    r = func_02090248(r, b, 0xd40015, 0);
    func_02090248(func_020901d4(r, b, func_0208cb18(this), 1, 0, 0), b, 0xd40016, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 80;
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), b);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    r = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 32;
    func_020b6674(data_020f5008, 111, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, q, r);
    p = OFFSET_PTR(u32, this, 0x12c4);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0034 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_5fdc);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 5);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    r = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, q, r);
    func_020b20b0(b);
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size, frame: the sum of the object pointer and 0x2804 is formed again at each call (ldr r0, pool;
// adds r0, r5, r0); here it is kept in registers and stack slots; 88 bytes smaller
void UnkStruct_02081964::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, mUnk_5fdc);
    Unk020f4fd0 *g;
    s32 k;
    u16 *t;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
    if (mUnk_0034 == 0) {
        func_020901d4(func_02090248(func_02090248(0, r, 0xd40073, 0), r, 0xd4007e, 0), r, e, 3, 1, 1);
    } else {
        func_02090248(func_02090248(0, r, 0xd40073, 0), r, 0xd40070, 1);
    }
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), r);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0xfa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40079));
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0034 == 0) {
        k = mUnk_5fe0;
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804),
                      func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[k].mUnk_00->mUnk_02]));
    } else {
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x13a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40075));
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 ||
        mUnk_0034 == 1) {
        OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40070));
    } else {
        k = mUnk_5fe0;
        if (data_020f398c->mUnk_00[k].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
            func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40056));
        }
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x17a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40076));
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0034 == 0) {
        k = mUnk_5fe0;
        func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[k].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), r);
    } else {
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1ba0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 10, 2, (u32 *) &mUnk_0044 + 0x400);
    if (mUnk_0034 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_5fdc, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1fa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b20b0(r);
}

void UnkStruct_02081964::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4(&mUnk_5060, 0x400);
    func_0202b688(&mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8(&mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708(&mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb300);
    ((Unk0202ba08B *) q)->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4(&mUnk_5088, 0x800);
    func_0202b688(&mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8(&mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708(&mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4(&mUnk_50b0, 0x400);
    func_0202b688(&mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8(&mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708(&mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_02081964::func_v26() {
    s32 r;
    switch (mUnk_5fe4) {
        case 0:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
            }
            break;
        case 1:
            if (func_0202025c(this) != 0) {
                if (func_0208e8e8(&mUnk_50d8) == 0) {
                    func_0208ee58(&mUnk_50d8, 15, *OFFSET_PTR(s16, this, 0x18), *OFFSET_PTR(s16, this, 0x1a), 30, 0);
                } else {
                    r = func_020807f4(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    switch (r) {
                        case 14:
                            mUnk_5148 = 0;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            data_020f18c8->vfunc_35(0);
                            data_020f4724->mUnk_2dc = 1;
                            mUnk_5fe4 = 2;
                            break;
                        case 15:
                            mUnk_5148 = 1;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            mUnk_5fe4 = 2;
                            break;
                    }
                }
            }
            break;
        case 2:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
                mUnk_5fe4 = 3;
            }
            break;
        case 3:
            if (func_v5() != 0) {
                mUnk_001c = 24;
                mUnk_001e = -32;
                return 2;
            }
            break;
    }
    return mUnk_5fd8;
}

// non-matching: regs: the three parameters are not used; the stores at +0x20 and +0x24 use r2 and r1 where r1 and r0
// are used (2 words)
s32 UnkStruct_02081964::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    mUnk_5fe4 = 0;
}

// non-matching: regs: the three parameters are not used; the constants stored at +0x2c to +0x3c sit in r1/r2 where
// r0/r1 are used (5 words)
s32 UnkStruct_02081964::func_v10(s32 a, s32 b, s32 c) {
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
    mUnk_5fe4 = 1;
}

s32 UnkStruct_02081964::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0 && func_0208e8e8(&mUnk_50d8) == 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_02081964::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

UnkStruct_02081964::~UnkStruct_02081964() {
    s32 i;
    if (mUnk_5fc8 != 0) {
        if (mUnk_5fc8 != 0) {
            mUnk_5fc8->vfunc_04();
        }
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fcc[i] != 0) {
            if (mUnk_5fcc[i] != 0) {
                mUnk_5fcc[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
    if (mUnk_5fc4 != 0) {
        func_020b20b0(mUnk_5fc4);
    }
}

UnkStruct_02081964::UnkStruct_02081964(s32 *a, s32 b) {
    s32 i;
    mUnk_5fc0 = 0;
    mUnk_5fc4 = 0;
    mUnk_5fc8 = 0;
    mUnk_5fd8 = b;
    mUnk_5fdc = 0;
    mUnk_5fe0 = 0;
    mUnk_5fe4 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fcc[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v33();
    func_v34();
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(void, this, 0x5164), data_020ea990.mUnk_48);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Unk020295fc, this, 0x5f64), 0);
    mUnk_5fb0 = 3;
    mUnk_5fb4 = 8;
    mUnk_5fb6 = 0;
}

s32 func_02081b3c(UnkStruct_0208339c *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc(&a->mUnk_5ff0)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&a->mUnk_5ff0, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x605c) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void func_02081bc8(UnkStruct_0208339c *a, s32 b) {
    a->mUnk_60ec = b;
    a->mUnk_5fb0 = 4;
    a->mUnk_5fb4 = 8;
    a->mUnk_5fb6 = 0;
    func_02065ccc(data_020f458c, 16);
}

void func_02081c00(UnkStruct_0208339c *a) {
    switch (a->mUnk_60ec) {
        case 3:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60d8 = a->mUnk_60e0;
                a->mUnk_60dc = a->mUnk_60e4;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->func_v28();
                a->func_v29();
                a->func_v31();
                a->func_v32();
                a->mUnk_60ec = 4;
                a->mUnk_5fb0 = 3;
                a->mUnk_5fb4 = 8;
                a->mUnk_5fb6 = 0;
                func_02065c30(data_020f458c, 16);
            }
            break;
        case 4:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 < 0) {
                a->mUnk_60e8 = 0;
                a->mUnk_60ec = 0;
            }
            break;
        case 2:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->mUnk_60ec = 1;
            }
            break;
    }
    func_020b66c8(data_020f5008, 128, a->mUnk_60e8 & 0x1ff, 0);
}

void UnkStruct_0208339c::func_v20(s32 a, s32 b) {
    mUnk_60e4 = a;
    mUnk_60e0 = b;
}

void func_02081d50(UnkStruct_0208339c *a) {
    UnkStruct_020f18c8 *g;
    s32 t;
    s32 r;
    s32 z;
    s32 d;
    s32 m;
    if (a->mUnk_5fc8[0] != 0) {
        g = data_020f18c8;
        t = func_0208cb8c(a);
        r = t - g->vfunc_114(0);
        z = func_0208cb18(a);
        if (a->mUnk_60d0 != r) {
            a->mUnk_60d0 = r;
            d = r / 10;
            m = r % 10;
            if (d != 0) {
                func_02029f10(a->mUnk_5fc8[0], 7, 12);
                func_0202a148(a->mUnk_5fc8[0], d);
                func_02029f5c(a->mUnk_5fc8[0], 0);
            } else {
                func_02029f5c(a->mUnk_5fc8[0], 1);
            }
            func_02029f10(a->mUnk_5fc8[1], 19, 12);
            func_0202a148(a->mUnk_5fc8[1], m);
            if (r > z) {
                a->mUnk_5fc8[0]->mUnk_2d = 1;
                a->mUnk_5fc8[1]->mUnk_2d = 1;
            } else {
                a->mUnk_5fc8[0]->mUnk_2d = 0;
                a->mUnk_5fc8[1]->mUnk_2d = 0;
            }
        }
        if (a->mUnk_60d4 != z) {
            a->mUnk_60d4 = z;
            func_02029f10(a->mUnk_5fc8[2], 39, 32);
            func_0202a148(a->mUnk_5fc8[2], z);
        }
    }
}

void func_02081e50(UnkStruct_0208339c *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    s32 m = 1;
    u8 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb328);
        a->mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, a->mUnk_5fc0, 0);
        DC_FlushRange(a->mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_5fc0, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        a->mUnk_5fc8[0] = new Unk020295fc(0);
        func_0202a088(a->mUnk_5fc8[0], t, 2, 1);
        func_02029f5c(a->mUnk_5fc8[0], 0);
        for (i = 1; i < 5; i++) {
            a->mUnk_5fc8[i] = new Unk020295fc(*a->mUnk_5fc8[0]);
        }
    }
    func_02081d50(a);
    func_02029f10(a->mUnk_5fc8[3], 29, 23);
    func_0202a148(a->mUnk_5fc8[3], 10);
    func_02029f10(a->mUnk_5fc8[4], 59, 37);
    func_0202a148(a->mUnk_5fc8[4], 11);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}
