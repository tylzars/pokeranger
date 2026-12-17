#include "main/code_02081f78.h"
#include "main/code_0208c954.h"
#include "registers.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02080a50.h"
#include "main/code_02029ee4.h"

#pragma thumb on

static inline s32 func_02081f78_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02081f78_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline void func_02082234_inline(Unk020f4fd0 *g) {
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
            if (func_02081f78_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

void UnkStruct_0208339c::func_v32() {
    if (mUnk_60ed != 4) {
        func_02070578(data_020f4724, mUnk_60d8, 0);
    }
}

void UnkStruct_0208339c::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    u8 i;
    s32 j;
    s32 r;
    s32 n;
    s32 k;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8(func_02081f78_inline2(&f, 1));
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        mUnk_5fdc[0] = new Unk020295fc(32);
        func_0202a088(mUnk_5fdc[0], t, 4, 1);
        for (i = 1; i < 3; i++) {
            mUnk_5fdc[i] = new Unk020295fc(*mUnk_5fdc[0]);
        }
    }
    r = -1;
    if (mUnk_60dc != 0) {
        r = func_0208cc4c(this, data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08);
    }
    if (r != -1 && mUnk_0034 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1) {
        n = func_0202c408(data_020f398c, mUnk_60dc);
        k = 0;
        for (j = 0; j < 3; j++) {
            if (j < n) {
                func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
                func_0202a148(mUnk_5fdc[j], r);
                func_02029eb4(mUnk_5fdc[j]);
                func_02029f5c(mUnk_5fdc[j], k);
            } else {
                func_02029f5c(mUnk_5fdc[j], 1);
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            func_02029f5c(mUnk_5fdc[j], 1);
        }
    }
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_0208339c::func_v30() {
    Unk02082178A s;
    s32 i;
    u8 j;
    for (j = 0; j < 3; j++) {
        if (mUnk_5fdc[j] != 0) {
            func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
        }
    }
    if (mUnk_60d8 != 0) {
        i = func_02083be0(&mUnk_514c, mUnk_60d8);
        if (i != -1) {
            s = ((Unk02082178A *) mUnk_5150)[i];
            func_020701d0(data_020f4724, (s.mUnk_00[5] + 67 - mUnk_60e8) & 0x1ff, s.mUnk_00[6] + 114);
        } else {
            func_020701d0(data_020f4724, (67 - mUnk_60e8) & 0x1ff, 114);
        }
    }
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size, frame: the second call to func_02096610 loads the sum 0x12c0 and adds #4 to the offset 0xf0*4
// where the first loads 0x12c4 and adds 0xf0*4; one extra pool word, 4 bytes larger
void UnkStruct_0208339c::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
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
    p = OFFSET_PTR(u32, this, 0x12c0) + 1;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0034 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_60d8);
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
// non-matching: size, frame: in the two branches that index data_020e94d0 and data_020e9560, the load of the word
// at +0x60dc comes after the load of data_020f398c and its first member, where it comes before them
void UnkStruct_0208339c::func_v28() {
    u16 *b = (u16 *) func_020b20e8(200);
    s32 i = func_02083be0(&mUnk_514c, mUnk_60d8);
    u32 *p;
    u16 *t;
    s32 r;
    s32 k;
    Unk020f4fd0 *g;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
    func_020901d4(func_02090248(func_02090248(0, b, 0xd40073, 0), b, 0xd4007e, 0), b, i, 3, 1, 1);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), b);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0xfa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, p + 0x100);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    t = func_02097f74(data_020f474c, 22, 0xd40079);
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0034 == 0) {
        k = mUnk_60dc;
        t = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[k].mUnk_00->mUnk_02]);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x13a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, p + 0x200);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    t = func_02097f74(data_020f474c, 22, 0xd40075);
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 ||
        mUnk_0034 == 1) {
        OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    } else if (mUnk_60dc != 0 && data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40056);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x17a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, p + 0x300);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    t = func_02097f74(data_020f474c, 22, 0xd40076);
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0034 == 0) {
        k = mUnk_60dc;
        func_02090248(0, b, data_020e9560[data_020f398c->mUnk_00[k].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), b);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1ba0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 10, 2, p + 0x400);
    if (mUnk_0034 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_60d8, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1fa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b20b0(b);
}

void UnkStruct_0208339c::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202b6cc *) &mUnk_5060, 0x400);
    func_0202b688(&mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8(&mUnk_5060, 4, 0x4000, 32, 0x400);
    func_0202b708(&mUnk_5060, b, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb300);
    b->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202b6cc *) &mUnk_5088, 0x800);
    func_0202b688(&mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8(&mUnk_5088, 5, 0x3c00, 64, 0x800);
    func_0202b708(&mUnk_5088, b, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202b6cc *) &mUnk_50b0, 0x400);
    func_0202b688(&mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8(&mUnk_50b0, 6, 0x400, 128, 0x400);
    func_0202b708(&mUnk_50b0, b, 6, 0, 0);
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_0208339c::func_v26() {
    s32 i;
    func_0208ea0c(&mUnk_5ff0);
    func_0208ea0c(&mUnk_6060);
    func_02081c00(this);
    func_02081d50(this);
    if (mUnk_60e0 != 214) {
        switch (mUnk_60ec) {
            case 0:
                if (mUnk_60e0 != 0) {
                    func_02081bc8(this, 3);
                } else {
                    func_02081bc8(this, 2);
                }
                break;
            case 1:
                if (mUnk_60e0 != 0) {
                    mUnk_60d8 = mUnk_60e0;
                    mUnk_60dc = mUnk_60e4;
                    func_v28();
                    func_v29();
                    func_v31();
                    func_v32();
                    mUnk_60ec = 4;
                    mUnk_5fb0 = 3;
                    mUnk_5fb4 = 8;
                    mUnk_5fb6 = 0;
                    func_02065c30(data_020f458c, 16);
                }
                mUnk_60e0 = 214;
                mUnk_60e4 = 236;
                break;
        }
    }
    switch (mUnk_60ed) {
        case 0:
            if (func_0202025c(this) != 0) {
                mUnk_60ed = 1;
            }
            break;
        case 1:
            i = -1;
            if (func_0208e8e8(&mUnk_5ff0)) {
                i = func_02081b3c(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (i) {
                    case 14:
                        mUnk_5148 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_5148 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                }
            } else {
                if (func_0208e8bc(&mUnk_50d8)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_50d8, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                        i = 24;
                        mUnk_0036 = 1;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                        i = 24;
                    }
                    if (i != -1 && i == 24) {
                        mUnk_5148 = 8;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(32);
                        func_0208e938(&mUnk_50d8, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        if (mUnk_5fe8 == 16) {
                            mUnk_60ed = 4;
                            func_v4();
                        }
                    }
                }
                if (func_0208e8bc(&mUnk_6060)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_6060, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                        switch (i) {
                            case 13:
                                mUnk_5148 = 6;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                break;
                            case 34:
                                mUnk_5148 = 0;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                func_v4();
                                mUnk_60ed = 4;
                                break;
                        }
                    }
                }
            }
            break;
        case 4:
            if (func_v5() != 0) {
                if (mUnk_5fe8 == 16) {
                    data_020f18c8->vfunc_80(0);
                }
                mUnk_001c = 24;
                mUnk_001e = -32;
                return mUnk_5fec;
            }
            break;
    }
    return mUnk_5fe8;
}

s32 UnkStruct_0208339c::func_v9(s32 a, s32 b) {
    if (func_0208e8e8(&mUnk_50d8)) {
        s32 r = func_0208ea70(&mUnk_50d8, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_5ff0)) {
        s32 r = func_0208ea70(&mUnk_5ff0, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_6060)) {
        s32 r = func_0208ea70(&mUnk_6060, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 UnkStruct_0208339c::func_v11(s32 a, s32 b, s32 c) {
    switch (a) {
        case 12:
            func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mUnk_5ff0, 0, 6, 6, 2, 10, 5);
            break;
        case 13:
        case 18:
            func_0208e938(&mUnk_6060, 0, 6, 6, 2, 10, 5);
            break;
    }
}

static inline void func_02083114_inline(UnkStruct_0208eebc *p, s32 i, s32 x) {
    UnkStruct_0208802cD **t = &p->mUnk_48[i];
    UnkStruct_0208802cD *q = p->mUnk_48[i];
    if (q != 0 && q->mUnk_cc1 == 1) {
        q->mUnk_ca0 = 1;
    }
    if (*t != 0) {
        func_0208f7d4(*t, 8, 0);
    }
    if (*t != 0) {
        func_0208f878((Unk0208f878 *) *t, 0);
    }
    if (*t != 0) {
        func_0208f848((Unk0208f830 *) *t, 1);
    }
    if (*t != 0) {
        func_0208f724(*t, 0x100);
    }
    if (*t != 0) {
        func_0208f75c((Unk0208f75c *) *t, x, 0x1000, -0x800);
    }
}

// non-matching: size: the tested pointer is loaded into r1 and copied to r0 before each of the five calls, where it is
// loaded into r0; the array base and index use r2 and r1 where they use r1 and r0; the jump table index is in r1, not
// r0; 28 bytes larger
s32 UnkStruct_0208339c::func_v10(s32 a, s32 b, s32 c) {
    s32 i;
    switch (a) {
        case 12:
            i = func_0208eac8(&mUnk_50d8, 24);
            if (i == -1) {
                func_0208ee58(&mUnk_50d8, 12, 0x116, -24, 0, 0);
            } else {
                func_02083114_inline(&mUnk_50d8, i, 0x2000);
            }
            mUnk_5148 = -1;
            break;
        case 15:
            func_0208ee58(&mUnk_5ff0, 15, 128, 96, 30, 0);
            mUnk_5148 = -1;
            break;
        case 13:
            i = func_0208eac8(&mUnk_6060, 13);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 13, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
        case 18:
            i = func_0208eac8(&mUnk_6060, 34);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 18, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
    }
}

s32 UnkStruct_0208339c::func_v5() {
    return func_02020430(this);
}

void UnkStruct_0208339c::func_v4() {
    func_0208cca4(this, 0, 1, 20, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

UnkStruct_0208339c::~UnkStruct_0208339c() {
    s32 i;
    func_020b66c8(data_020f5008, 128, 0, 0);
    for (i = 0; i < 5; i++) {
        if (mUnk_5fc8[i] != 0) {
            if (mUnk_5fc8[i] != 0) {
                mUnk_5fc8[i]->vfunc_04();
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fdc[i] != 0) {
            if (mUnk_5fdc[i] != 0) {
                mUnk_5fdc[i]->vfunc_04();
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
