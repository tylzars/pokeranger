#include "main/code_020a8bb4.h"
#include "main/code_020a6d18.h"
#include "main/code_02006e80.h"
#include "main/code_02001650.h"
#include "main/code_02047210.h"
#include "main/code_020194b0.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02007818.h"
#include "main/code_02048acc.h"
#include "main/code_02066774.h"
#include "main/code_0204307c.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b132c.h"
#include "main/code_0208c1e0.h"
#include "main/code_020a7f7c.h"
#include "code_020c7d94.h"
#include "file_archive_access_7.h"
#include "main/code_02074ad4.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"
#include "main/code_020a604c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_020a92d8_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_020a92d8_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

inline UnkStruct_020a90fc::UnkStruct_020a90fc(char *a) : UnkStruct_02066b4c(a) {
    Vec3 v;
    mUnk_2b8 = func_02066a98(this, data_020ef1f4);
    func_020070c8(this, mUnk_2b8);
    func_020b1468(&v, 0, 0, 0x800);
    func_0200702c(this, &v);
    func_020669d8(this, 21);
}

Unk020f4fbc *func_020a92d8(Unk020f4fbc *a) {
    Unk020b4f84 c;
    FSFile f;
    u8 *r;
    s32 i;
    s32 j;
    s32 k;
    u8 *m;
    data_020f4fbc = a;
    func_020b46d8(&f, data_020ef214);
    a->mUnk_08 = func_020b20e8(func_020a92d8_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    DC_FlushRange(a->mUnk_08, func_020b4554(&f));
    k = func_020b4554(&f);
    m = (u8 *) a->mUnk_08;
    func_020b5124(&c);
    func_020b5148(&c, m, k);
    a->mUnk_0c = (Unk020f4fbcB *) func_020b4fb0(&c, data_020ef234);
    r = func_020b4fb0(&c, data_020ef23c);
    a->mUnk_00 = *(s32 *) func_020b4fb0(&c, data_020ef228);
    a->mUnk_04 = *(s32 *) func_020b4fb0(&c, data_020ef244);
    a->mUnk_10 = (Unk020f4fbcE *) func_020b20e8(a->mUnk_00 << 3);
    for (i = 0; i < a->mUnk_00; i++) {
        Unk020a7828C *q;
        a->mUnk_10[i].mUnk_00 = 0;
        a->mUnk_10[i].mUnk_02 = 0;
        a->mUnk_10[i].mUnk_04 = 0;
        a->mUnk_10[i].mUnk_06 = 0;
        q = a->mUnk_0c[i].mUnk_04;
        if (q != 0) {
            Unk020a7828C *p = q;
            while (p->mUnk_00 != 6) {
                if (p->mUnk_00 == 2) {
                    if (p->mUnk_02 == 21) {
                        a->mUnk_10[i].mUnk_02 = p->mUnk_04;
                    } else if (p->mUnk_02 == 9) {
                        a->mUnk_10[i].mUnk_04 = p->mUnk_04;
                    } else if (p->mUnk_02 == 10) {
                        a->mUnk_10[i].mUnk_06 = p->mUnk_04;
                    }
                }
                p++;
            }
            a->mUnk_10[i].mUnk_00 = (p - q + 1) << 4;
        }
    }
    a->mUnk_14 = (Unk020f4fbcC *) func_020b20e8((a->mUnk_04 - 1000) << 3);
    for (j = 0; ((Unk020f4fbcD *) r)->mUnk_00 != a->mUnk_04; j++) {
        u16 x = 0;
        u16 y = 0;
        a->mUnk_14[j].mUnk_00 = (Unk020f4fbcD *) r;
        do {
            x += ((Unk020f4fbcD *) r)->mUnk_06;
            r += 12;
            y++;
        } while (((Unk020f4fbcD *) r)->mUnk_00 == 0);
        a->mUnk_14[j].mUnk_04 = x;
        a->mUnk_14[j].mUnk_06 = y;
    }
    if (func_020a92d8_inline2(&f)) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4fbc *func_020a92b4(Unk020f4fbc *a) {
    data_020f4fbc = 0;
    func_020b20b0(a->mUnk_14);
    func_020b20b0(a->mUnk_10);
    func_020b20b0(a->mUnk_08);
    return a;
}

inline UnkStruct_020a90fc::~UnkStruct_020a90fc() {}

// non-matching: regs, sched: movs r2, #0 comes before movs r1, #1 and the zero stores use r2 for the value and r0 for
// the offset; movs r1, #1 should come first, movs r0, #0 after the store at +0x4, r0 value and r2 offset
void func_020a9110(UnkStruct_020a7828 *a) {
    Vec3 v;
    s32 i;
    a->mUnk_004.mUnk_04 = OS_GetTick() | 1;
    a->mUnk_004.mUnk_00 = a->mUnk_004.mUnk_04;
    a->mUnk_000 = 0;
    a->mUnk_00c = 0;
    a->mUnk_318 = 0;
    a->mUnk_2ea = 0;
    a->mUnk_2e5 = 0;
    a->mUnk_2f5 = 0;
    a->mUnk_2e0 = 0xffff0000;
    a->mUnk_2e7 = 0;
    a->mUnk_2e8 = 0;
    a->mUnk_01c.mUnk_84 |= 1;
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    a->mUnk_01c.mUnk_70 = v.x;
    a->mUnk_01c.mUnk_74 = v.y;
    a->mUnk_01c.mUnk_78 = v.z;
    for (i = 0; i < 16; i++) {
        a->mUnk_42c[i].mUnk_00 = 0;
    }
    func_020a6224(a);
    a->mUnk_368 = 0;
    a->mUnk_36c = 0;
    a->mUnk_418 = 0;
    a->mUnk_33c = 0;
    a->mUnk_342 = 0;
    a->mUnk_344 = 0;
    a->mUnk_346 = 0;
    a->mUnk_348 = 0;
    a->mUnk_370 = 0;
    a->mUnk_34a = 0;
    a->mUnk_34c = 0;
    a->mUnk_34d = 0;
    a->mUnk_360 = 0;
    a->mUnk_314 = 0;
    a->mUnk_2fc = -1;
    a->mUnk_300 = -1;
    a->mUnk_304 = 0;
    a->mUnk_308 = 0;
    a->mUnk_2f6 = 0;
    a->mUnk_2f7 = 0;
    a->mUnk_2f8 = 0;
    a->mUnk_2f2 = 0;
    a->mUnk_2f3 = 0;
    a->mUnk_338 = 5;
    a->mUnk_333 = 0;
    a->mUnk_010 = 0;
}

// non-matching: regs, order: each of the four table lookups at +0xa8, +0xba, +0xd4, +0xfc loads the table pointer first
// and the index from +0x4 second; the index load (ldr r3, [r4, #4]) should be first; 18 words differ
UnkStruct_020a7828::UnkStruct_020a7828(Unk020a8f84B *b) : mUnk_004(7), mUnk_01c(data_020ef204), mUnk_350() {
    Unk020a7828G *p = mUnk_378;
    do {
        p->mUnk_00.mUnk_00 = 0;
        p++;
    } while (p != &mUnk_378[8]);
    func_020a9110(this);
    mUnk_00c = b->mUnk_04;
    mUnk_000 = b->mUnk_00;
    mUnk_2e6 = b->mUnk_08;
    mUnk_2e9 = b->mUnk_09;
    if (b->mUnk_0a != 0) {
        mUnk_314 = b->mUnk_18;
        mUnk_300 = b->mUnk_0c;
        mUnk_2fc = b->mUnk_14;
        mUnk_304 = b->mUnk_10;
        mUnk_308 = b->mUnk_1c;
    }
    mUnk_014 = data_020f4fbc->mUnk_0c[b->mUnk_04].mUnk_04;
    mUnk_2e5 = data_020f4fbc->mUnk_0c[b->mUnk_04].mUnk_15 != 0 ? 1 : 0;
    mUnk_2e4 = data_020f4fbc->mUnk_0c[b->mUnk_04].mUnk_12 != 0 ? 1 : 0;
    mUnk_2dc = data_020f44bc->mUnk_04.mUnk_04;
    if (data_020f4fbc->mUnk_0c[b->mUnk_04].mUnk_11 != 0) {
        Unk02003260F *g = data_020f44bc;
        Unk020b2bfc *t = &g->mUnk_04;
        t->mUnk_04 = 15;
        g->mUnk_04.mUnk_00 = t->mUnk_04;
    }
    func_020a7714(this);
}

UnkStruct_020a7828::~UnkStruct_020a7828() {
    Unk02003260F *g = data_020f44bc;
    Unk020b2bfc *t;
    Unk02048accH *a;
    t = &g->mUnk_04;
    a = (Unk02048accH *) t;
    t->mUnk_04 = mUnk_2dc;
    a->mUnk_00 = t->mUnk_04;
    if (mUnk_318 != 0) {
        func_020476d4(data_020f44bc, (Unk02003260C *) mUnk_318);
    }
    func_020a7714(this);
    data_020f18c8->vfunc_92(0, 0);
    if (mUnk_2e7 != 0) {
        func_0200188c(data_020f1878, 0);
    }
}

void func_020a8e64(UnkStruct_020a7828 *a) {
    s32 i;
    for (i = 0; i < a->mUnk_374; i++) {
        Unk02003260A *p = func_02007818(&a->mUnk_378[i]) != 0 ? a->mUnk_378[i].mUnk_00.mUnk_00 : 0;
        if (p != 0 && a->mUnk_378[i].mUnk_09 != 0) {
            Vec3 v = *p->vfunc_130();
            v.x = a->mUnk_378[i].mUnk_0c;
            v.z = a->mUnk_378[i].mUnk_10;
            p->vfunc_128(&v);
        }
    }
}

void func_020a8df0(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c) {
    Unk020a7828G *g = &a->mUnk_378[c - 1];
    Unk02003260A *p = func_02007818(g) != 0 ? g->mUnk_00.mUnk_00 : 0;
    if (p != 0) {
        func_02002e00(data_020f1884, p);
        a->mUnk_378[c - 1].mUnk_09 = 1;
        a->mUnk_378[c - 1].mUnk_0c = p->vfunc_130()->x;
        a->mUnk_378[c - 1].mUnk_10 = p->vfunc_130()->z;
    }
}

void func_020a8d60(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c, s32 d, s32 e, s32 f) {
    Unk020a7828G *g = &a->mUnk_378[c - 1];
    Unk02003260A *p = func_02007818(g) != 0 ? g->mUnk_00.mUnk_00 : 0;
    if (p != 0) {
        Vec3 v;
        Vec3 t = b->mUnk_19ec;
        v.x = t.x;
        v.y = t.y;
        v.z = t.z;
        v.x += (d + 128) << 9;
        v.z += (96 - e) << 9;
        func_02002e6c(data_020f1884, p);
        p->vfunc_e4(&v, f);
        a->mUnk_378[c - 1].mUnk_09 = 0;
    }
}

void func_020a8d10(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c) {
    Unk020a7828G *g = &a->mUnk_378[c - 1];
    Unk02003260A *p = func_02007818(g) != 0 ? g->mUnk_00.mUnk_00 : 0;
    if (p != 0) {
        func_02002e6c(data_020f1884, p);
        p->vfunc_ec();
        a->mUnk_378[c - 1].mUnk_09 = 0;
    }
}

void func_020a8cb4(UnkStruct_020a7828 *a, UnkStruct_0204774c *b, s32 c, s32 d) {
    Unk020a7828G *g = &a->mUnk_378[c - 1];
    Unk02003260A *p = func_02007818(g) != 0 ? g->mUnk_00.mUnk_00 : 0;
    if (p != 0) {
        func_02002e6c(data_020f1884, p);
        func_020434d4((UnkStruct_020346f0 *) p, d);
        a->mUnk_378[c - 1].mUnk_08 = 1;
        a->mUnk_378[c - 1].mUnk_09 = 0;
    }
}

s32 func_020a8c6c(UnkStruct_020a7828 *a, UnkStruct_0204774c *b) {
    s32 i;
    for (i = 0; i < a->mUnk_374; i++) {
        if (func_02007818(&a->mUnk_378[i]) != 0 && a->mUnk_378[i].mUnk_08 != 0) {
            return 0;
        }
    }
    return 1;
}

void func_020a8bf0(UnkStruct_020a7828 *a) {
    s32 i;
    for (i = 0; i < a->mUnk_374; i++) {
        Unk020a7828G *g = &a->mUnk_378[i];
        Unk02003260A *p = func_02007818(g) != 0 ? a->mUnk_378[i].mUnk_00.mUnk_00 : 0;
        if (p != 0 && a->mUnk_378[i].mUnk_08 != 0 && func_020434c0((UnkStruct_020346f0 *) p) != 0) {
            a->mUnk_378[i].mUnk_08 = 0;
            if (p != 0) {
                p->vfunc_04();
            }
            func_02007830(&g->mUnk_00, 0);
        }
    }
}

u32 func_020a8bb4(UnkStruct_020a7828 *a, s32 b) {
    if (b == 236) {
        return func_020194f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_000]);
    }
    return b;
}
