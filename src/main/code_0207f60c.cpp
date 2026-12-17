#include "main/code_0207f60c.h"
#include "main/code_02083c0c.h"
#include "main/code_0207dae0.h"
#include "main/code_02001af4.h"
#include "main/code_020878ac.h"
#include "main/code_02074ad4.h"
#include "main/code_02022808.h"
#include "main/code_0201cf50.h"
#include "main/code_02016f20.h"
#include "main/code_0202b680.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202a088.h"
#include "main/code_0202c408.h"
#include "main/code_02029f5c.h"
#include "main/code_020295fc.h"
#include "main/code_020701d0.h"
#include "main/code_020701e4.h"
#include "main/code_02096248.h"
#include "main/code_02096594.h"
#include "main/code_020964f8.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_020901d4.h"
#include "main/code_0208cc4c.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea70.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b6714.h"
#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "code_020cbe2c.h"
#include "code_020c5034.h"
#include "file_archive_access_7.h"

#pragma thumb on

inline void *operator new(unsigned long a, Unk02096248B *b) {
    return b;
}

static inline s32 func_0207f60c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207f60c_inline2() {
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
            if (func_0207f60c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size, frame: the ldrh of the halfword at +0x280c into r4 comes before the call to func_0202b680 in both
// blocks; here it is loaded into r0 after that call and stored to [sp]; the constant added to the result of
// func_0201cf50 is in r4 (adds r3, r3, r4), not r1; 4 bytes larger
void UnkStruct_0207fbd0::func_v28() {
    Unk020f4fd0 *g;
    u32 t;
    u32 t2;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 14, 4, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 1, 14, 15);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    t = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1560, t);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 13, 2, (u32 *) &mUnk_0044 + 0x1c0);
    g = func_0207f60c_inline2();
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804),
                  func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[*OFFSET_PTR(s32, this, 0x20)].mUnk_04));
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    t2 = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1c60, t2);
}

void UnkStruct_0207fbd0::func_v27() {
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
    func_020b45b8(&f, data_020eb170);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2c8);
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
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_0207fbd0::func_v26() {
    s32 r;
    if (func_0208e8e8((UnkStruct_0208eebc *) &mUnk_50d8)) {
        r = func_0207efd0(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (r) {
            case 14:
                mUnk_5148 = 0;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                func_0208e938((UnkStruct_0208eebc *) &mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mUnk_5148 = 1;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                func_0208e938((UnkStruct_0208eebc *) &mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    } else {
        mUnk_5fbd = 0;
    }
    return 19;
}

UnkStruct_0207fbd0::~UnkStruct_0207fbd0() {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (mUnk_5fc4[i] != 0) {
            if (mUnk_5fc4[i] != 0) {
                mUnk_5fc4[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

UnkStruct_0207fbd0::UnkStruct_0207fbd0() {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 12; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 12);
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

// non-matching: regs, sched: the load of the word at +0x24 (ldr r3, [r5, #36]) comes before the adds r0, r5, #0 that
// sets up the first call argument; here the adds comes first; the stores of the two stack words at +0x0 and +0x4 are
// swapped (4 words)
void UnkStruct_020806b0::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 k;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new (func_020b2118(0x4c)) Unk020295fc(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fc4[j] = new (func_020b2118(0x4c)) Unk020295fc(*mUnk_5fc4[0]);
        }
    }
    k = *OFFSET_PTR(s32, this, 0x24);
    e = func_0208cc4c(this, data_020f398c->mUnk_00[k].mUnk_00->mUnk_2c->mUnk_08);
    i = 0;
    if (e != -1) {
        n = func_0202c408(data_020f398c, *OFFSET_PTR(s32, this, 0x24));
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fc4[i], e);
                func_02029eb4(mUnk_5fc4[i]);
                func_02029f5c(mUnk_5fc4[i], 0);
            } else {
                func_02029f5c(mUnk_5fc4[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fc4[i], 1);
        }
    }
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020806b0::func_v32() {
    func_02070578(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void UnkStruct_020806b0::func_v30() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, this, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size: r4 holds the object pointer and r6 a copy of it, r5 and r7 hold the two loaded values;
// here r5 holds the object pointer and r4 the buffer, so the register numbers differ throughout; 4 bytes smaller
void UnkStruct_020806b0::func_v29() {
    u16 *r = (u16 *) func_020b20e8(200);
    u32 *w;
    u16 v;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 15, 2, &mUnk_11d0 + 0x3d);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 4, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, *OFFSET_PTR(s32, this, 0x515c), 3, 0, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 95;
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), r);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    w = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04;
    v = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    func_020b6674(data_020f5008, 111, (s32) w,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20, v);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 28, 5, &mUnk_11d0 + 0x3d + 0xf0);
    u16 *t = func_02097f74(data_020f474c, 20, *OFFSET_PTR(s32, this, 0x20));
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 5);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 4, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), t);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    w = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04;
    v = OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08;
    func_020b6674(data_020f5008, 111, (s32) w,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0, v);
    func_020b20b0(r);
}

// (+0x2804 is read through OFFSET_PTR until UnkStruct_02071058 is split: an Unk02096248 member in the base adds
// its constructor and destructor to every structor of the base; that costs this function the this+0x2804 sharing,
// so it is further apart than the note below says, which holds with a member there)
// non-matching: size, frame: at two places the load of the word at +0x24 (ldr r2, [r5, #36]) comes first, before the
// pool load of data_020f398c; here it is loaded into r0 after the pool load (6 words)
void UnkStruct_020806b0::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    Unk020f4fd0 *g;
    s32 k;
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(OFFSET_PTR(Unk02096248, this, 0x2804), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, this, 0x2804), 0, 3);
    func_020901d4(func_02090248(func_02090248(0, r, 0xd40073, 0), r, 0xd4007e, 0), r, e, 3, 1, 1);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), r);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0xfa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40079));
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    k = *OFFSET_PTR(s32, this, 0x24);
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804),
                  func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[k].mUnk_00->mUnk_02]));
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x13a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_00 &= ~2;
    func_02096608(OFFSET_PTR(Unk02096248, this, 0x2804), 2, 3, 1);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40075));
    k = *OFFSET_PTR(s32, this, 0x24);
    if (data_020f398c->mUnk_00[k].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
        func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40056));
    }
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x17a0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), func_02097f74(data_020f474c, 22, 0xd40076));
    k = *OFFSET_PTR(s32, this, 0x24);
    func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[k].mUnk_00->mUnk_30->mUnk_0c], 1);
    OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_0b = 75;
    func_020965c8(OFFSET_PTR(Unk02096248, this, 0x2804), r);
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1ba0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, this, 0x2804), 10, 2, (u32 *) &mUnk_0044 + 0x400);
    func_02096524(OFFSET_PTR(Unk02096248, this, 0x2804));
    func_02096594(OFFSET_PTR(Unk02096248, this, 0x2804), func_02098000(data_020f474c, *OFFSET_PTR(s32, this, 0x20), 0));
    DC_FlushRange(OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_04, 0x1fa0,
                  OFFSET_PTR(Unk02096248, this, 0x2804)->mUnk_08);
    func_020b20b0(r);
}

void UnkStruct_020806b0::func_v27() {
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
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020806b0::~UnkStruct_020806b0() {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            if (mUnk_5fc4[i] != 0) {
                mUnk_5fc4[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

UnkStruct_020806b0::UnkStruct_020806b0() {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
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

s32 func_020807f4(UnkStruct_02081964 *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc((UnkStruct_0208eebc *) &a->mUnk_50d8)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70((UnkStruct_0208eebc *) &a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x5144) == 0) {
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

void func_02080880(UnkStruct_02081964 *a) {
    s32 v;
    if (a->mUnk_5fd8 == 14) {
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            v = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, a->mUnk_0040 * 0x68), 0x6134);
        } else {
            v = 0;
        }
        *OFFSET_PTR(s32, a, 0x5fe0) = v;
    } else {
        *OFFSET_PTR(s32, a, 0x5fe0) = *OFFSET_PTR(s32, a, 0x24);
    }
}

void func_020808d8(UnkStruct_02081964 *a) {
    s32 n;
    s32 i;
    s32 k;
    func_0208c9d4(a, 0);
    if (a->mUnk_5fd8 == 14) {
        n = func_0201795c(data_020f18ac->mUnk_60dc);
        for (i = 0; i < n; i++) {
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, a->mUnk_0040 * 0x68), 0x6134);
            } else {
                k = 0;
            }
            if (*OFFSET_PTR(s32, a, 0x20) == data_020f398c->mUnk_00[k].mUnk_00->mUnk_22) {
                break;
            }
            func_0208c9d4(a, 1);
        }
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, a->mUnk_0040 * 0x68), 0x6134);
        } else {
            k = 0;
        }
        a->mUnk_5fdc = (void *) data_020f398c->mUnk_00[k].mUnk_00->mUnk_22;
    } else {
        a->mUnk_5fdc = (void *) *OFFSET_PTR(s32, a, 0x20);
    }
}

void func_020809a4(UnkStruct_02081964 *a) {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (OFFSET_PTR(void *, a, 0x5fcc)[i] != 0) {
            func_02029f10(OFFSET_PTR(void *, a, 0x5fcc)[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&a->mUnk_514c, *OFFSET_PTR(s32, a, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, a, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
    if (*OFFSET_PTR(void *, a, 0x5fc8) != 0) {
        func_02029f10(*OFFSET_PTR(void *, a, 0x5fc8), 65, 80);
    }
}
