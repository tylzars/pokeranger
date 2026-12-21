#include "main/code_0207e270.h"
#include "main/code_02001af4.h"
#include "main/code_0208fcd0.h"
#include "main/code_0207b554.h"
#include "main/code_020b6714.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_02065c30.h"
#include "main/code_0202025c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b44a0.h"
#include "main/code_0208e6f4.h"
#include "main/code_02065c30.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0201d5a8.h"
#include "main/code_0207018c.h"
#include "main/code_020701e4.h"
#include "main/code_0208fbf8.h"
#include "main/code_02065b34.h"
#include "main/code_02065d68.h"
#include "main/code_020295fc.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_020346f0.h"
#include "main/code_0201d5c4.h"
#include "main/code_0201a3d8.h"
#include "main/code_020200cc.h"
#include "main/code_020834ec.h"
#include "main/code_02096610.h"
#include "main/code_02090c28.h"
#include "main/code_020756c4.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0207dae0.h"
#include "main/code_0202a088.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202c2e0.h"
#include "main/code_0208e818.h"
#include "main/code_02006e80.h"
#include "main/code_02019218.h"
#include "main/code_0207f60c.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_020d93b4.h"
#include "main/code_0208cc4c.h"
#include "main/code_020701d0.h"
#include "main/code_02097f74.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020b46d8.h"
#include "main/code_02096af4.h"
#include "registers.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline u32 func_0207e270_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0207e270_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207e270_inline3() {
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
            if (func_0207e270_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void UnkStruct_0207e554::vfunc_3() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_G2_BG1OFS = 0;
    func_020b6714(data_020f5008, 87, 1);
}

void UnkStruct_0207e554::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, data_020eb278);
    if (mUnk_6fb8 == 0) {
        mUnk_6fb8 = func_020b20e8(func_0207e270_inline(&f, m));
    }
    func_020b44a0(&f, mUnk_6fb8, 0);
    DC_FlushRange(mUnk_6fb8, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb8, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb290);
    func_0202b6f4(&mUnk_6fec, 0x800);
    func_0202b688(&mUnk_6fec, OFFSET_PTR(void, this, 0x47b4));
    func_0202b5c8(&mUnk_6fec, 2, 0x2c00, 32, 0x800);
    func_0202b708(&mUnk_6fec, (Unk0202ba08B *) q, 2, 0, 0);
    func_020b6714(data_020f5008, 87, 3);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_0207e554::func_v9(s32 a, s32 b) {
    Unk020ea5c4 *p = &data_020ea5c4[mUnk_8188];
    s32 i;
    if (p != 0) {
        for (i = 0; i < p->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_6d != 0) {
                if (mUnk_0014.mUnk_22 != 0) {
                    return 0;
                }
                if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), a, b) != 0) {
                        return i;
                    }
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                    mUnk_0014.mUnk_22 = 1;
                    return 0;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

s32 UnkStruct_0207e554::func_v5() {
    return func_0202025c(this);
}

void UnkStruct_0207e554::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

s32 UnkStruct_0207e554::func_v2() {
    func_0208e6f4(OFFSET_PTR(UnkStruct_0208e818, this, 0x7168));
    func_0207e20c();
    switch (mUnk_81a9) {
        case 0:
            func_02065c30(data_020f458c, 16);
            func_02079d88();
            func_0207b038();
            func_0207acdc();
            func_0208cc78((UnkStruct_02074ad4 *) this, 10);
            mUnk_81a9 = 4;
            break;
        case 4:
            func_0207a074();
            func_02078cdc();
            func_0207b554();
            func_02078b74();
            func_0207da4c();
            if (mUnk_81ad == 1) {
                if (func_v5() != 0) {
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    return 3;
                }
            }
            break;
    }
    return 10;
}

// non-matching: regs, sched: call to _ZN11Unk0202c330D1Ev at +0x218 vs call to _ZN11Unk02083c0cD1Ev at +0x238; 5 words
// differ
UnkStruct_0207e554::~UnkStruct_0207e554() {
    s32 i;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    for (i = 0; i < 3; i++) {
        Unk0208fc40 *p = mUnk_707c[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            mUnk_707c[i] = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        if (mUnk_7128[i] != 0) {
            if (mUnk_7128[i] != 0) {
                mUnk_7128[i]->vfunc_04();
            }
            mUnk_7128[i] = 0;
        }
    }
    for (i = 15; i >= 0; i--) {
        if (mUnk_7088[i] != 0) {
            if (mUnk_7088[i] != 0) {
                ((Unk020295fc *) mUnk_7088[i])->vfunc_04();
            }
            mUnk_7088[i] = 0;
        }
    }
    for (i = 13; i >= 0; i--) {
        if (mUnk_70c8[i] != 0) {
            if (mUnk_70c8[i] != 0) {
                mUnk_70c8[i]->vfunc_04();
            }
            mUnk_70c8[i] = 0;
        }
    }
    for (i = 9; i >= 0; i--) {
        if (mUnk_7100[i] != 0) {
            if (mUnk_7100[i] != 0) {
                mUnk_7100[i]->vfunc_04();
            }
            mUnk_7100[i] = 0;
        }
    }
    UnkStruct_0208fbf8 *q = mUnk_7fc0;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_0208fbf8();
            func_020b20cc(q);
        }
        mUnk_7fc0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_7144[i] != 0) {
            if (mUnk_7144[i] != 0) {
                mUnk_7144[i]->vfunc_04();
            }
            mUnk_7144[i] = 0;
        }
    }
    if (mUnk_7064 != 0) {
        func_020b20b0(mUnk_7064);
    }
    if (mUnk_7074 != 0) {
        func_020b20b0(mUnk_7074);
    }
    if (mUnk_7068 != 0) {
        func_020b20b0(mUnk_7068);
    }
    if (mUnk_706c != 0) {
        func_020b20b0(mUnk_706c);
    }
    if (mUnk_7070 != 0) {
        func_020b20b0(mUnk_7070);
    }
    if (mUnk_7078 != 0) {
        func_020b20b0(mUnk_7078);
    }
    if (mUnk_6fb4 != 0) {
        func_020b20b0(mUnk_6fb4);
    }
    if (mUnk_6fb8 != 0) {
        func_020b20b0(mUnk_6fb8);
    }
    if (mUnk_6fbc != 0) {
        func_020b20b0(mUnk_6fbc);
    }
    if (mUnk_6fc0 != 0) {
        func_020b20b0(mUnk_6fc0);
    }
    func_0201d5a8(*this);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    func_020b6714(data_020f5008, 86, 1);
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e7f8(0, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 8, 7, 127);
    OFFSET_PTR(Unk020295fc, this, 0x7f68)->~Unk020295fc();
    OFFSET_PTR(Unk0202c330, this, 0x703c)->~Unk0202c330();
    OFFSET_PTR(Unk0202c330, this, 0x7014)->~Unk0202c330();
    OFFSET_PTR(Unk0202c330, this, 0x6fec)->~Unk0202c330();
    OFFSET_PTR(Unk0202c330, this, 0x6fc4)->~Unk0202c330();
}

// non-matching: size: 0x4b4 vs 0x4a0 bytes, 135 words from +0xc; 4 calls to _ZN11Unk0202c330C1Et each behind a cmp/beq
// and after the stores at +0x6fb4..+0x6fc0 vs 4 plain calls before those stores; 20 bytes larger
UnkStruct_0207e554::UnkStruct_0207e554(const Unk020737c8D &a) : UnkStruct_02071058(a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 i;
    mUnk_6fb4 = 0;
    mUnk_6fb8 = 0;
    mUnk_6fbc = 0;
    mUnk_6fc0 = 0;
    ::new (&mUnk_6fc4) Unk0202c330(0);
    ::new (&mUnk_6fec) Unk0202c330(0);
    ::new (&mUnk_7014) Unk0202c330(0);
    ::new (OFFSET_PTR(Unk0202c330, this, 0x703c)) Unk0202c330(0);
    ::new (OFFSET_PTR(UnkStruct_0208e818, this, 0x7168)) UnkStruct_0208e818();
    mUnk_7fc0 = 0;
    mUnk_7fc4 = 0;
    mUnk_7fc6 = 0;
    mUnk_7fc8 = 60;
    mUnk_8178 = 1;
    mUnk_817c = 46;
    mUnk_8180 = 1;
    mUnk_8184 = 1;
    mUnk_8188 = 0;
    mUnk_818c = 1;
    mUnk_8190 = 0;
    mUnk_8194 = 0;
    mUnk_8198 = -1;
    mUnk_819c = -1;
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    mUnk_81a5 = 0;
    mUnk_81a6 = 0;
    mUnk_81a7 = 0;
    mUnk_81a8 = 2;
    mUnk_81a9 = 0;
    mUnk_81aa = 0;
    mUnk_81ab = 0;
    mUnk_81ac = 0;
    mUnk_81ad = 0;
    mUnk_81ae = 0;
    mUnk_81af = 1;
    mUnk_81b0 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    mUnk_8178 = data_020f4724->mUnk_2d4;
    mUnk_817c = data_020f4724->mUnk_2d8;
    func_02083c0c(&mUnk_7150, 10);
    func_0207a9a0();
    func_020200cc(this, 31);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_6fc0 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_6fc0, 0);
    DC_FlushRange(mUnk_6fc0, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fc0, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4(OFFSET_PTR(Unk0202ba08, this, 0x703c), 0x400);
    func_0202b688(OFFSET_PTR(Unk0202ba08, this, 0x703c), OFFSET_PTR(void, this, 0x57b4));
    func_0202b5c8(OFFSET_PTR(Unk0202ba08, this, 0x703c), 4, 0x4000, 32, 0x400);
    func_0202b708(OFFSET_PTR(Unk0202ba08, this, 0x703c), (Unk0202ba08B *) q, 4, 0, 0);
    mUnk_6fbc = 0;
    func_02079dd8();
    func_020b45b8(&f, data_020eb218);
    mUnk_7078 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_7078, 0);
    DC_FlushRange(mUnk_7078, func_020b4554(&f));
    func_020b5148(&u, mUnk_7078, func_020b4554(&f));
    q = func_020b4f84(&u, 0);
    mUnk_7144[0] = new (func_020b2118(0x4c)) Unk020295fc(32);
    func_0202a088(mUnk_7144[0], (s32) q, 4, 1);
    func_02029f5c(mUnk_7144[0], 1);
    for (i = 1; i < 3; i++) {
        mUnk_7144[i] = new (func_020b2118(0x4c)) Unk020295fc(*mUnk_7144[0]);
        func_02029f5c(mUnk_7144[i], 1);
    }
    func_02078ac0();
    func_020789b4();
    func_02078b74();
    func_0201d5e0(*this, 2);
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x7168), data_020eaa10[28]);
    func_02029f10(OFFSET_PTR(Unk020295fc, this, 0x7f68), 24, -31);
    mUnk_7fb8 = 4;
    mUnk_7fba = 0;
    func_02029f5c(OFFSET_PTR(Unk020295fc, this, 0x7f68), 0);
    mUnk_7fb4 = 3;
    func_0207dae0();
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0201a3d8(data_020f18b0, 0x1100000f, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 18, 3, 127);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 func_0207efd0(UnkStruct_020837b4 *a, u16 b, u16 c) {
    if (func_0208e8bc(&a->mUnk_50d8) != 0) {
        u8 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(&a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_50d8.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

// non-matching: regs, order: the load of the word at +4 before the load of the word at +0x20 vs after it; the loaded
// bytes in r1 and r0 vs r2 and r1
void UnkStruct_0207fbd0::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    Unk0207e270B v;
    u8 w[4];
    Unk020f4734 *g;
    u8 *q;
    s32 m = 1;
    s32 i;
    s32 j;
    s32 k;
    s32 e;
    u8 x;
    u8 y;
    func_020b5124(&u);
    func_020cbe2c(&f);
    v = *(Unk0207e270B *) data_020de488;
    func_020d93b4(w, 4);
    g = data_020f4734;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            s32 n = *OFFSET_PTR(s32, this, 0x20);
            x = g->mUnk_04[n].mUnk_20[i].mUnk_04[j].mUnk_00;
            y = g->mUnk_04[n].mUnk_20[i].mUnk_04[j].mUnk_01;
            if (x != 0) {
                for (k = 0; k < 4; k++) {
                    if (v.mUnk_00[k] == 50) {
                        v.mUnk_00[k] = x;
                        w[k] = y;
                        break;
                    } else if (v.mUnk_00[k] == x) {
                        if (w[k] > y) {
                            w[k] = y;
                        }
                        break;
                    }
                }
            }
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8(func_0207e270_inline(&f, m));
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new (func_020b2118(0x4c)) Unk020295fc(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        func_02029eb4(mUnk_5fc4[0]);
        for (i = 1; i < 12; i++) {
            mUnk_5fc4[i] = new (func_020b2118(0x4c)) Unk020295fc(*mUnk_5fc4[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        e = func_0208cc4c(this, v.mUnk_00[i]);
        for (j = 0; j < 3; j++) {
            if (e != -1 && v.mUnk_00[i] != 50 && j < w[i]) {
                func_02029f10(mUnk_5fc4[j + i * 3], j * 30 + 154, 95);
                func_0202a148(mUnk_5fc4[j + i * 3], e);
                func_02029f5c(mUnk_5fc4[j + i * 3], 0);
            } else {
                func_02029f5c(mUnk_5fc4[j + i * 3], 1);
            }
        }
    }
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_0207fbd0::func_v32() {
    func_02070208(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void UnkStruct_0207fbd0::func_v30() {
    s32 i;
    s32 e;
    Unk0207e270A v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 30 + 154, 95);
        }
    }
    e = func_02083bac(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207e270A *, this, 0x5154))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[2] + 63) & 0x1ff, v.mUnk_00[3] + 106);
    } else {
        func_020701d0(data_020f4724, 63, 106);
    }
}

// non-matching: frame, pool, regs, order: the ldr/ldrh at +0x2808 and +0x280c into r4 and r0 after the call to
// func_0202b680 vs into r6 and r4 before it; the object pointer at [sp, #4] vs [sp, #12]; the constants at [sp, #8] vs
// [sp, #4]
void UnkStruct_0207fbd0::func_v29() {
    Unk020f4fd0 *g;
    u32 *w;
    u16 v;
    u16 *t;
    Unk0207e270C *p = *OFFSET_PTR(Unk0207e270C *, data_020f44bc, 0x6f38) + *OFFSET_PTR(s32, this, 0x14);
    func_02096610(&mUnk_2804, 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    t = func_02097f74(data_020f474c, 5, p->mUnk_04);
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_020b6674(data_020f5008, 111, (s32) w,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20, v);
    func_02096610(&mUnk_2804, 28, 5, OFFSET_PTR(u32, this, 0x12c4 + 0x3c0));
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[*OFFSET_PTR(s32, this, 0x20)].mUnk_1c);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_020b6674(data_020f5008, 111, (s32) w,
                  func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0, v);
}
