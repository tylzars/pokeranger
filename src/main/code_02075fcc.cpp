#include "main/code_02075fcc.h"
#include "main/code_020756c4.h"
#include "main/code_02074ad4.h"
#include "main/code_02006e80.h"
#include "main/code_0206facc.h"
#include "main/code_020701e4.h"
#include "main/code_0207018c.h"
#include "main/code_020701a0.h"
#include "main/code_020701d0.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ab4.h"
#include "main/code_0202a074.h"
#include "main/code_0202a088.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_02019288.h"
#include "main/code_02065b34.h"
#include "main/code_02065c30.h"
#include "main/code_02065d68.h"
#include "main/code_0208e938.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eac8.h"
#include "main/code_0208ee40.h"
#include "main/code_0208ee74.h"
#include "main/code_0208f5ec.h"
#include "main/code_0208f674.h"
#include "main/code_0208f7d4.h"
#include "main/code_0208f878.h"
#include "main/code_0208fbcc.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b61c.h"
#include "main/code_0202b680.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6714.h"
#include "main/code_0201cf50.h"
#include "main/code_02078df0.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_020878ac.h"
#include "main/code_0207932c.h"
#include "code_020c4fd4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020194b0.h"
#include "main/code_02077398.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0201dba4.h"
#include "main/code_02047c6c.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020b44a0.h"
#include "code_020c4954.h"

#pragma thumb on

static inline s32 func_02075fcc_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02075fcc_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_02075fcc_inline3() {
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
            if (func_02075fcc_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

s32 UnkStruct_02076100::func_v2() {
    s32 a;
    s32 b;
    UnkStruct_02074ad4 *t = (UnkStruct_02074ad4 *) this;
    func_0208ea0c((UnkStruct_0208eebc *) t->mUnk_1354);
    func_0208ea0c((UnkStruct_0208eebc *) &t->mUnk_1354[0x70]);
    ((UnkStruct_02074ad4 *) this)->func_02075528();
    ((UnkStruct_02074ad4 *) this)->func_0207548c();
    ((UnkStruct_02074ad4 *) this)->func_020753f0();
    if (t->mUnk_14a0[0] == 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            a = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            if (a == 18 || a == 22) {
                t->mUnk_14a0[0] = 1;
                func_0208e938((UnkStruct_0208eebc *) t->mUnk_1354, (s8) (u8) a, 4, 4, 2, 10, 5);
                data_020f18c8->vfunc_81(0);
            }
        }
        b = func_02075eac(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (b) {
            case 14:
                *OFFSET_PTR(s32, this, 0x1434) = 0;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                func_0208e938((UnkStruct_0208eebc *) &t->mUnk_1354[0x70], (s8) (u8) b, 6, 6, 2, 10, 5);
                break;
            case 15:
                *OFFSET_PTR(s32, this, 0x1434) = 1;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                func_0208e938((UnkStruct_0208eebc *) &t->mUnk_1354[0x70], (s8) (u8) b, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 28;
}

UnkStruct_02076100::~UnkStruct_02076100() {
    UnkStruct_02074ad4 *t = (UnkStruct_02074ad4 *) this;
    for (s32 i = 0; i < 4; i++) {
        Unk020295fc *p = t->mUnk_1480[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    for (s32 i = 0; i < 7; i++) {
        Unk020295fc *p = t->mUnk_1464[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    for (s32 i = 0; i < 3; i++) {
        Unk020295fc *p = t->mUnk_1458[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        Unk020295fc *p = t->mUnk_1444[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    {
        Unk020295fc *p = t->mUnk_1440;
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    if (t->mUnk_1328 != 0) {
        func_020b20b0(t->mUnk_1328);
    }
    if (t->mUnk_143c != 0) {
        func_020b20b0((void *) t->mUnk_143c);
    }
    OFFSET_PTR(UnkStruct_0208eebc, this, 0x13c4)->UnkStruct_0208eebc::~UnkStruct_0208eebc();
    OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354)->UnkStruct_0208eebc::~UnkStruct_0208eebc();
    OFFSET_PTR(Unk0202c330, this, 0x132c)->Unk0202c330::~Unk0202c330();
}

// non-matching: size: each of the 4 constructor calls on members (placement new) is preceded by cmp r0, #0 / beq; the
// calls follow adds r0, r4, r0 directly; 24 bytes larger
Unk020f4724B *func_0207632c(Unk020f4724B *a, s32 *b) {
    func_02020474(a);
    *(void **) a = data_020eb7b8;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8();
    *OFFSET_PTR(Unk02077980B, a, 0x14) = *(Unk02077980B *) b;
    ((UnkStruct_02071058 *) a)->mUnk_0038 = 0;
    ((UnkStruct_02071058 *) a)->mUnk_003c = 0;
    ((UnkStruct_02071058 *) a)->mUnk_0040 = 0;
    *(void **) a = data_020e9918;
    new (OFFSET_PTR(Unk02096248, a, 0xb04)) Unk02096248;
    *OFFSET_PTR(s32, a, 0x1328) = 0;
    new (OFFSET_PTR(Unk0202c330, a, 0x132c)) Unk0202c330(0);
    new (OFFSET_PTR(UnkStruct_0208eebc, a, 0x1354)) UnkStruct_0208eebc(0, 3);
    new (OFFSET_PTR(UnkStruct_0208eebc, a, 0x13c4)) UnkStruct_0208eebc(0, 2);
    *OFFSET_PTR(s32, a, 0x1434) = -1;
    *OFFSET_PTR(s32, a, 0x1438) = 0;
    *OFFSET_PTR(s32, a, 0x143c) = 0;
    *OFFSET_PTR(s32, a, 0x1440) = 0;
    *OFFSET_PTR(s32, a, 0x1490) = -1;
    *OFFSET_PTR(s32, a, 0x1494) = -1;
    *OFFSET_PTR(s32, a, 0x1498) = -1;
    *OFFSET_PTR(s32, a, 0x149c) = 0;
    *OFFSET_PTR(u8, a, 0x14a0) = 0;
    func_020200cc(a, 20);
    func_02075bf4((UnkStruct_02074ad4 *) a);
    func_020759fc((UnkStruct_02074ad4 *) a);
    func_020756c4((UnkStruct_02074ad4 *) a);
    func_0208cc78((UnkStruct_02074ad4 *) a, 10);
    return a;
}

void func_02076424(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    u16 b = t->mUnk_3cd4;
    if (b < 10) {
        if ((b & 3) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else if (b < 20) {
        if ((b & 1) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else if (b < 30) {
        if ((b & 3) == 0) {
            if (t->mUnk_3cd6 == 0) {
                t->mUnk_3cd2 -= 1;
            } else {
                t->mUnk_3cd2 += 1;
            }
        }
    } else {
        u16 c = t->mUnk_3cd6;
        if (c == 0 && b == 40) {
            t->mUnk_3cd4 = 0;
            t->mUnk_3cd6 = 1;
        } else if (c != 0 && b == 50) {
            t->mUnk_3cd4 = 0;
            t->mUnk_3cd6 = 0;
        }
    }
    t->mUnk_3cd4 += 1;
    func_020b66c8(data_020f5008, 129, 0, t->mUnk_3cd2);
}

void func_02076508(void *a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020b4f84 c;
    FSFile d;
    s8 *e = (s8 *) &data_020e93a5[b * 2];
    if (e[0] != -1) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, ((const u8 **) &data_020e8580)[((s8 *) data_020e93a4)[b * 2]]);
        func_020b44a0(&d, t->mUnk_3c20, 0);
        DC_FlushRange(t->mUnk_3c20, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_3c20, func_020b4554(&d));
        t->mUnk_3c30 = (u8 **) func_020b4f84(&c, 0);
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bf0, 6, *t->mUnk_3c30 + (e[0] << 5), 64);
        if (func_02075fcc_inline(&d)) {
            FS_CloseFile(&d);
        }
    } else {
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bf0, 6, t->mUnk_3c24->mUnk_08->mUnk_00, 64);
    }
}

void func_020765e0(void *a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020e9514[b]);
    if (t->mUnk_3c1c == 0) {
        t->mUnk_3c1c = func_020b20e8(func_02075fcc_inline2(&d, 1));
    }
    func_020b44a0(&d, t->mUnk_3c1c, 0);
    DC_FlushRange(t->mUnk_3c1c, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_3c1c, func_020b4554(&d));
    t->mUnk_3c2c = (u8 **) func_020b4f84(&c, 0);
    if (func_02075fcc_inline(&d)) {
        FS_CloseFile(&d);
    }
}

void UnkStruct_02077694::func_v24() {
    Unk02077694C *t = (Unk02077694C *) this;
    if (t->mUnk_3dc5 != 0) {
        t->mUnk_3dc5 = 0;
        func_020b66c8(data_020f5008, 128, 0, 0);
        func_020b66c8(data_020f5008, 129, 0, 0);
        t->mUnk_3c34.mUnk_16 = 0;
        t->mUnk_3c34.mUnk_18 = 0;
        t->mUnk_3c5c.mUnk_16 = 0;
        t->mUnk_3c5c.mUnk_18 = 0;
        t->mUnk_3c94.mUnk_16 = 0;
        t->mUnk_3c94.mUnk_18 = 0;
    }
}

void UnkStruct_02077694::func_v23(s32 *a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 b;
    s32 c;
    t->mUnk_3dc5 = 1;
    b = a[0] >> 8;
    c = a[2] >> 8;
    func_020b66c8(data_020f5008, 128, b, c);
    func_020b66c8(data_020f5008, 129, b, c);
    t->mUnk_3c34.mUnk_16 = b;
    t->mUnk_3c34.mUnk_18 = c;
    t->mUnk_3c5c.mUnk_16 = b;
    t->mUnk_3c5c.mUnk_18 = c;
    t->mUnk_3c94.mUnk_16 = b;
    t->mUnk_3c94.mUnk_18 = c;
}

void func_0207675c(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020f4fd0 *g;
    u16 *e;
    func_02096610(&t->mUnk_1344, 10, 2, OFFSET_PTR(u32, t, 0xe44));
    g = func_02075fcc_inline3();
    func_02096468(&t->mUnk_1344, g->mUnk_00);
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    func_020965f8(&t->mUnk_1344, 0, 0);
    func_020965e8(&t->mUnk_1344, 0, 2);
    if (t->mUnk_3cce != 0) {
        e = func_02097f74(data_020f474c, 22, 0xd40019);
    } else {
        e = data_020e8548;
    }
    func_02096524(&t->mUnk_1344);
    func_02096594(&t->mUnk_1344, e);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) t->mUnk_1344.mUnk_04,
                  t->mUnk_3c5c.mUnk_04->mUnk_20->mUnk_00->mUnk_00 + 0x1a0, t->mUnk_1344.mUnk_08);
    func_02096610(&t->mUnk_1344, 10, 2, OFFSET_PTR(u32, t, 0x10c4));
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    if (t->mUnk_3cce != 0) {
        e = func_02098000(data_020f474c, t->mUnk_3cca, 0);
    } else {
        e = data_020e8548;
    }
    func_02096524(&t->mUnk_1344);
    func_02096594(&t->mUnk_1344, e);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) t->mUnk_1344.mUnk_04,
                  t->mUnk_3c34.mUnk_04->mUnk_20->mUnk_00->mUnk_00 + 0xc0, t->mUnk_1344.mUnk_08);
}

void func_02076984(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    Unk020f4fd0 *g;
    u8 *e;
    func_02096610(&t->mUnk_1344, 28, 2, OFFSET_PTR(u32, t, 0x44));
    g = func_02075fcc_inline3();
    func_02096468(&t->mUnk_1344, g->mUnk_00);
    func_02096608(&t->mUnk_1344, 2, 3, 1);
    t->mUnk_1344.mUnk_00 &= ~2;
    func_020965f8(&t->mUnk_1344, 2, 0);
    func_020965e8(&t->mUnk_1344, 0, 3);
    func_02096524(&t->mUnk_1344);
    func_020965c8(&t->mUnk_1344, data_020e8548);
    DC_FlushRange(t->mUnk_1344.mUnk_04, t->mUnk_1344.mUnk_08);
    e = (u8 *) t->mUnk_1344.mUnk_04;
    func_0202b680((Unk0202b680 *) &t->mUnk_3ba0);
    func_020c4bc4(e, func_0201cf50() + 0x200, t->mUnk_1344.mUnk_08);
}

// non-matching: size: the second argument of each func_020701d0 call in cases 1 and 5 is computed after the first
// argument instead of before it; 4 bytes larger
void func_02076adc(void *a) {
    Unk02077694C *t = (Unk02077694C *) a;
    s32 b;
    s32 c;
    s16 d;
    switch (t->mUnk_3cc8) {
        case 0:
            if (t->mUnk_3cd0 != 0) {
                func_02076dd0(a, t->mUnk_3cd0, t->mUnk_3ccc, 1);
                t->mUnk_3cd0 = 0;
                t->mUnk_3ccc = 0;
                func_0207675c(a);
            }
            break;
        case 1:
            t->mUnk_3cc9 += 1;
            b = (s16) func_020701b8((Unk0207018c *) data_020f4724);
            c = (s16) func_020701a0((Unk0207018c *) data_020f4724);
            d = c + t->mUnk_3cc9 / 3 * 2;
            func_020701d0(data_020f4724, (s16) (b - 4), d);
            if ((s16) (b - 4) <= 78) {
                t->mUnk_3cc9 = 0;
                t->mUnk_3cc8 = 2;
                func_020701d0(data_020f4724, 78, 130);
            }
            break;
        case 3:
            if (func_02070174((Unk0207018c *) data_020f4724) != 0) {
                func_02070418(data_020f4724, t->mUnk_3cca, data_020ead1c, 1);
                t->mUnk_3cc8 = 4;
            }
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            break;
        case 2: {
            s32 f[5] = {0, 3, 5, 4, 2};
            t->mUnk_3cc9 += 1;
            if (t->mUnk_3cc9 < 5) {
                func_020701d0(data_020f4724, 78, 130 - f[t->mUnk_3cc9]);
            } else {
                func_020701d0(data_020f4724, 78, 130);
                t->mUnk_3cc8 = 4;
            }
            break;
        }
        case 4:
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            if (t->mUnk_3cd0 != 0) {
                ((UnkStruct_02077694 *) a)->func_v22();
            }
            break;
        case 5:
            t->mUnk_3cc9 += 1;
            b = (s16) func_020701b8((Unk0207018c *) data_020f4724);
            c = (s16) func_020701a0((Unk0207018c *) data_020f4724);
            d = c - (4 - t->mUnk_3cc9 / 3);
            func_020701d0(data_020f4724, (s16) (b - 2), d);
            if ((s16) (b - 2) <= -8) {
                t->mUnk_3cc8 = 0;
                t->mUnk_3cca = 0;
                t->mUnk_3cce = 0;
                func_0207018c(data_020f4724, 1);
            }
            break;
        case 6:
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
            if (func_02070174((Unk0207018c *) data_020f4724) != 0) {
                t->mUnk_3cc8 = 0;
                t->mUnk_3cca = 0;
                t->mUnk_3cce = 0;
                func_0207018c(data_020f4724, 1);
            }
            break;
    }
}

void UnkStruct_02077694::func_v22() {
    Unk02077694C *t = (Unk02077694C *) this;
    if ((u16) (t->mUnk_3cca + 0xffe4) <= 1) {
        func_02070418(data_020f4724, t->mUnk_3cca, data_020eafe8, 1);
        func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
        t->mUnk_3cc8 = 6;
    } else {
        t->mUnk_3cc8 = 5;
        t->mUnk_3cc9 = 0;
    }
    t->mUnk_3c34.func_020785e4(5, 80, -28);
    t->mUnk_3c5c.func_020785e4(5, 0x138, 127);
    t->mUnk_3c94.func_020785e4(5, 0x138, 47);
    func_020765e0(this, 0);
    func_02076508(this, 0);
    if (t->mUnk_3cd0 == 0) {
        *OFFSET_PTR(s32, this, 0x28) = 0;
        *OFFSET_PTR(s32, this, 0x2c) = 0;
    }
}

// non-matching: pool, regs, order: the ldrh of the +0x3cce member comes before the load of data_020f398c, here after
// it; 4 words differ
void func_02076dd0(void *a, u16 b, u16 c, u8 d) {
    Unk02077694C *t = (Unk02077694C *) a;
    u8 e;
    u16 f;
    if (t->mUnk_3cce == 0) {
        t->mUnk_3cca = c;
        t->mUnk_3cce = b;
        if ((u16) (t->mUnk_3cca + 0xffe4) <= 1) {
            if (d == 0) {
                func_02070418(data_020f4724, t->mUnk_3cca, data_020ead1c, 0);
                t->mUnk_3cc8 = 4;
            } else {
                func_02070418(data_020f4724, t->mUnk_3cca, data_020eaffc, 1);
                t->mUnk_3cc8 = 3;
            }
            func_020701d0(data_020f4724, 78, 130 - t->mUnk_3cd2);
        } else {
            func_02070578(data_020f4724, t->mUnk_3cca, 0);
            if (d == 0) {
                func_020701d0(data_020f4724, 78, 130);
                t->mUnk_3cc8 = 4;
            } else {
                func_020701d0(data_020f4724, 144, 0);
                t->mUnk_3cc8 = 1;
            }
        }
        f = t->mUnk_3cce;
        e = data_020f398c->mUnk_00[f].mUnk_00->mUnk_30->mUnk_0c;
        t->mUnk_3c34.func_020786ec(80, 20, 32, d);
        t->mUnk_3c5c.func_02078238(200, 127, 16, e, d);
        t->mUnk_3c94.func_02077f08(200, 47, 10, e, d);
        func_020765e0(a, e);
        func_02076508(a, e);
        t->mUnk_3cc9 = 0;
    }
}

void UnkStruct_02077694::func_v21(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    t->mUnk_3cd0 = a;
    t->mUnk_3ccc = b;
    *OFFSET_PTR(s32, this, 0x28) = b;
    *OFFSET_PTR(s32, this, 0x2c) = a;
}

void UnkStruct_02077694::func_v17(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        if (*p != 0) {
            func_0208f878((Unk0208f878 *) *p, b);
        }
        if (*p != 0) {
            func_0208f674((Unk0208f674 *) *p, b == 0);
        }
    }
}

void UnkStruct_02077694::func_v16(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    t->mUnk_3c5c.func_02078150(a);
}

void UnkStruct_02077694::func_v15() {
    func_v10(16);
    func_v12(19);
    func_v13(21);
}

void UnkStruct_02077694::func_v14() {
    func_v13(18);
    func_v13(19);
}

void UnkStruct_02077694::func_v13(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    UnkStruct_0208802cD *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 4;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
        }
    }
}

void UnkStruct_02077694::func_v12(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 i = func_0208eac8(&t->mUnk_3cd8, (s8) a);
    UnkStruct_0208802cD **p;
    UnkStruct_0208802cD *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mUnk_3cd8, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mUnk_3cd8, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mUnk_3cd8, 24);
        }
    }
    if (i != -1) {
        p = &t->mUnk_3cd8.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 1;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
        }
        if (*p != 0) {
            func_0208f878((Unk0208f878 *) *p, 0);
        }
    }
}

void UnkStruct_02077694::func_v11(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    switch (a) {
        case 16:
            func_0208e938(&t->mUnk_3cd8, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
        case 18:
            func_0208e938(&t->mUnk_3d48, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void UnkStruct_02077694::func_v10(s32 a) {
    Unk02077694C *t = (Unk02077694C *) this;
    UnkStruct_0208802cD **p;
    s32 i;
    s32 j;
    s32 k;
    switch (a) {
        case 16:
            if (data_020f18c8->vfunc_21(0) == 0) {
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                    func_0208ee40(&t->mUnk_3cd8, 16, 0);
                } else {
                    func_0208ee40(&t->mUnk_3cd8, 17, 0);
                }
            } else {
                func_0208ee40(&t->mUnk_3cd8, 20, 0);
            }
            i = func_0208eac8(&t->mUnk_3cd8, 23);
            j = func_0208eac8(&t->mUnk_3cd8, 22);
            k = func_0208eac8(&t->mUnk_3cd8, 24);
            if (i == -1) {
                i = func_0208eac8(&t->mUnk_3cd8, 19);
            }
            if (i != -1) {
                if (t->mUnk_3cd8.mUnk_48[i] != 0) {
                    func_0208f5ec(t->mUnk_3cd8.mUnk_48[i], 0x116, 214);
                }
            }
            if (j != -1) {
                p = &t->mUnk_3cd8.mUnk_48[j];
                if (*p != 0) {
                    func_0208fbcc(*p, -24, 214);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, -24, 214);
                }
            }
            if (k != -1) {
                p = &t->mUnk_3cd8.mUnk_48[k];
                if (*p != 0) {
                    func_0208fbcc(*p, 0x116, -24);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, 0x116, -24);
                }
            }
            break;
        case 15:
            func_0208ee58(&t->mUnk_3d48, 15, 128, 96, 30, 0);
            t->mUnk_3db8 = -1;
            break;
    }
}

s32 UnkStruct_02077694::func_v9(s32 a, s32 b) {
    Unk02077694C *t = (Unk02077694C *) this;
    u8 r;
    if (func_0208e8e8(&t->mUnk_3cd8)) {
        r = func_0208ea70(&t->mUnk_3cd8, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&t->mUnk_3d48)) {
        r = func_0208ea70(&t->mUnk_3d48, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 UnkStruct_02077694::func_v5() {
    return func_0202025c(this);
}

void UnkStruct_02077694::func_v4() {
    func_0208cca4(this, 0, 1, 16, 0);
    if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]], 12) == 0) {
        *OFFSET_PTR(s16, this, 0x1c) = 24;
        *OFFSET_PTR(s16, this, 0x1e) = -32;
    }
    func_02065d68(data_020f458c, 16, 11, 5, 127);
    func_02065ccc(data_020f458c, 16);
    ((Unk02077694C *) this)->mUnk_3dc0 = 0;
}
