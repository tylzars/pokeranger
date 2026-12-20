#include "main/code_020756c4.h"
#include "main/code_02073eb8.h"
#include "main/code_0201cf50.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020b6714.h"
#include "main/code_0207dae0.h"
#include "main/code_0202a088.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0208eac8.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_0208f7d4.h"
#include "main/code_0208f878.h"
#include "main/code_0208e938.h"
#include "main/code_0208ee40.h"
#include "main/code_0208fbcc.h"
#include "main/code_0208f5ec.h"
#include "main/code_02001af4.h"
#include "code_020c4fd4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02029ee4.h"
#include "main/code_0207208c.h"
#include "main/code_02075fcc.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_020756c4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020756c4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_020756c4_inline3() {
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
            if (func_020756c4_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

// non-matching: pool, regs, order: the pool load of GXS_LoadOBJ into r4 comes before the load of the +0x20 member chain
// instead of after it, at the first call of the five; 10 words differ
void func_020756c4(UnkStruct_02074ad4 *a) {
    Unk020f4fd0 *g;
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 12, 2, OFFSET_PTR(u32, a, 0x44));
    g = func_020756c4_inline3();
    func_02096468(OFFSET_PTR(Unk02096248, a, 0xb04), g->mUnk_00);
    func_02096608(OFFSET_PTR(Unk02096248, a, 0xb04), 1, 2, 0);
    OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_00 &= ~2;
    func_020965f8(OFFSET_PTR(Unk02096248, a, 0xb04), 0, 0);
    func_020965e8(OFFSET_PTR(Unk02096248, a, 0xb04), 0, 2);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd40028));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04,
                  a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1280, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 8, 2, OFFSET_PTR(u32, a, 0x44) + 0xc0);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd40029));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04,
                  a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1580, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 5, 2, OFFSET_PTR(u32, a, 0x44) + 0x140);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002a));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04,
                  a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1780, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 13, 2, OFFSET_PTR(u32, a, 0x44) + 0x190);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002b));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04,
                  a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x18c0, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_02096610(OFFSET_PTR(Unk02096248, a, 0xb04), 5, 2, OFFSET_PTR(u32, a, 0x44) + 0x260);
    func_02096524(OFFSET_PTR(Unk02096248, a, 0xb04));
    func_02096594(OFFSET_PTR(Unk02096248, a, 0xb04), func_02097f74(data_020f474c, 22, 0xd4002c));
    DC_FlushRange(OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_04,
                  a->mUnk_1440->mUnk_20->mUnk_00->mUnk_00 + 0x1c00, OFFSET_PTR(Unk02096248, a, 0xb04)->mUnk_08);
}

void func_020759fc(UnkStruct_02074ad4 *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 x;
    if (a->mUnk_143c == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_020eaf98);
        a->mUnk_143c = (u32) func_020b20e8(func_020756c4_inline2(&f, 1));
        func_020b44a0(&f, (void *) a->mUnk_143c, 0);
        DC_FlushRange((void *) a->mUnk_143c, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_143c, func_020b4554(&f));
        a->mUnk_1438 = (u32) func_020b4fb0(&u, data_020ead1c);
        if (func_020756c4_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_1440 == 0) {
        a->mUnk_1440 = new Unk020295fc(32);
        func_0202a088(a->mUnk_1440, a->mUnk_1438, 4, 1);
        func_0202a148(a->mUnk_1440, 30);
        func_02029f10(a->mUnk_1440, 128, 96);
    }
    x = 40;
    for (i = 0; i < 5; i++) {
        a->mUnk_1444[i] = new Unk020295fc(*a->mUnk_1440);
        func_02029f10(a->mUnk_1444[i], x, 60);
        if ((i & 1) == 0) {
            x += 48;
        } else {
            x += 40;
        }
    }
    x = 60;
    for (i = 0; i < 3; i++) {
        a->mUnk_1458[i] = new Unk020295fc(*a->mUnk_1440);
        func_0202a148(a->mUnk_1458[i], 31);
        func_02029f10(a->mUnk_1458[i], x, 32);
        if ((i & 1) == 0) {
            x += 84;
        } else {
            x += 8;
        }
    }
    for (i = 0; i < 7; i++) {
        a->mUnk_1464[i] = new Unk020295fc(*a->mUnk_1440);
        func_02029f10(a->mUnk_1464[i], i * 15 + 89, 122);
    }
    for (i = 0; i < 4; i++) {
        a->mUnk_1480[i] = new Unk020295fc(*a->mUnk_1440);
        func_02029f10(a->mUnk_1480[i], i * 12 + 150, 166);
    }
    a->func_02075528();
    a->func_0207548c();
    a->func_020753f0();
}

void func_02075bf4(UnkStruct_02074ad4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eafb0);
    a->mUnk_1328 = func_020b20e8(func_020756c4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_1328, 0);
    DC_FlushRange(a->mUnk_1328, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_1328, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eafd0);
    func_0202b6f4(&a->mUnk_132c, 0x400);
    func_0202b688(&a->mUnk_132c, &a->mUnk_b28);
    func_0202b5c8(&a->mUnk_132c, 6, 0x4000, 0x80, 0x400);
    func_0202b708(&a->mUnk_132c, b, 6, 0, 0);
    if (func_020756c4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_02076100::func_v25(s32 a) {
    *OFFSET_PTR(s32, this, 0x149c) += a;
}

void UnkStruct_02076100::func_v14() {
    func_v13(18);
}

// non-matching: size, frame: the sum of this and the +0x1354 offset is held in r6 across both calls (push {r4, r5, r6,
// lr}, 4 bytes smaller) instead of being reloaded from the pool before each call
void UnkStruct_02076100::func_v13(s32 a) {
    s32 i = func_0208eac8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), (signed char) a);
    UnkStruct_0208802cD **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), 22);
    }
    if (i != -1) {
        UnkStruct_0208802cD *q;
        t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        q = OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 4;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
    }
}

// non-matching: size, frame: the sum of this and the +0x1354 offset is held in r6 across the calls (push {r4, r5, r6,
// lr}, 4 bytes smaller) instead of being reloaded from the pool before each call
void UnkStruct_02076100::func_v12(s32 a) {
    s32 i = func_0208eac8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), (signed char) a);
    UnkStruct_0208802cD **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), 22);
    }
    if (i != -1) {
        UnkStruct_0208802cD *q;
        t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        q = OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
        if (q != 0 && q->mUnk_cc1 == 1) {
            q->mUnk_ca0 = 1;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
        if (*t != 0) {
            func_0208f878((Unk0208f878 *) *t, 0);
        }
    }
}

void UnkStruct_02076100::func_v11(s32 a) {
    switch (a) {
        case 19:
            func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x13c4), 0, 6, 6, 2, 10, 5);
            break;
    }
}

// non-matching: size, frame: the sum of this and the +0x1354 offset is held in r5 across the calls (push {r4, r5, lr},
// 4 bytes larger) instead of being reloaded from the pool before each call
void UnkStruct_02076100::func_v10(s32 a) {
    UnkStruct_0208802cD **t;
    s32 i;
    switch (a) {
        case 19:
            func_0208ee40(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), 20, 0);
            i = func_0208eac8(OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354), 22);
            t = &OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i];
            if (OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i] != 0) {
                func_0208fbcc(OFFSET_PTR(UnkStruct_0208802cD *, this, 0x139c)[i], -24, 214);
            }
            if (*t != 0) {
                func_0208f5ec(*t, -24, 214);
            }
            break;
        case 15:
            func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x13c4), 15, 128, 96, 30, 0);
            *OFFSET_PTR(s32, this, 0x1434) = -1;
            break;
    }
}

// non-matching: size, frame: the sum of the first parameter and the +0x13c4 offset is held in r7 across the calls (4
// bytes larger) instead of being reloaded from the pool before each call
s32 func_02075eac(UnkStruct_02076100 *a, s32 b, s32 c) {
    if (func_0208e8bc(OFFSET_PTR(UnkStruct_0208eebc, a, 0x13c4))) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            u8 r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, a, 0x13c4), b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x1430) == 0) {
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

// non-matching: frame, regs, order: the sums of this with the +0x1354 and +0x13c4 offsets are held in r5 and r4 (push
// {r4, r5, r6, r7, lr}, 4 bytes larger) instead of being reloaded from the pool before each call
s32 UnkStruct_02076100::func_v9(s32 a, s32 b) {
    UnkStruct_0208eebc *p = OFFSET_PTR(UnkStruct_0208eebc, this, 0x1354);
    UnkStruct_0208eebc *q = OFFSET_PTR(UnkStruct_0208eebc, this, 0x13c4);
    u8 r;
    if (func_0208e8e8(p)) {
        r = func_0208ea70(p, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(q)) {
        r = func_0208ea70(q, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 UnkStruct_02076100::func_v5() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_02076100::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    *OFFSET_PTR(u8, this, 0x14a0) = 1;
}

#pragma thumb off
