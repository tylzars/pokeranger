#include "main/code_02084888.h"
#include "main/code_02074ad4.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_0202025c.h"
#include "main/code_0201cf50.h"
#include "main/code_02078df0.h"
#include "main/code_020901d4.h"
#include "main/code_0202b61c.h"
#include "main/code_0202b680.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202c23c.h"
#include "main/code_02029f5c.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208e6f4.h"
#include "main/code_0208e938.h"
#include "main/code_0208ee74.h"
#include "main/code_02088c34.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_020c4000.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline s32 func_02084888_inline(FSFile *f, s32 z) {
    return (f->mStat & 0x10) != 0 ? 1 : z;
}

static inline u32 func_02085324_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02085324_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline s32 func_02084af8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02084888_inline2(s32 m, s32 n, s32 o, s32 z) {
    FSFile f;
    UnkStruct_020e89dc *e;
    s32 s;
    const u8 *u;
    u32 l;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = m; i < 1; i++) {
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
            l = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_00, n);
            DC_FlushRange(r->mUnk_00, l);
            func_020b45b8(&f, (u8 *) s);
            l = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_04, o);
            DC_FlushRange(r->mUnk_04, l);
            if (func_02084888_inline(&f, z) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline Unk020f4fd0 *func_02084af8_inline2() {
    FSFile f;
    s32 s;
    const u8 *u;
    u32 l;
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
            l = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, l);
            func_020b45b8(&f, (u8 *) s);
            l = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(l);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, l);
            if (func_02084af8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void UnkStruct_02085060::func_02084888() {
    u16 k = 0;
    u16 j = 0;
    u16 *e = (u16 *) func_020b20e8(200);
    s8 v = data_020f18ac->mUnk_0002;
    s32 i = 0;
    s32 m = 0;
    s32 n = 0;
    s32 o = 0;
    s32 z = 0;
    s32 q = 0;
    s32 r = 0;
    s32 s = 0;
    s32 t = 0;
    for (i = 0; i < 10; i++) {
        UnkStruct_020e9c34 *v1 = &data_020e9c34[i];
        u32 x = j << 5;
        x &= ~3;
        Unk020f4fd0 *g;
        s32 w;
        s32 y;
        func_02096610(((Unk02096248 *) &mUnk_1e04), v1->mUnk_04, v1->mUnk_05, (u32 *) (mUnk_4518 + x));
        g = func_02084888_inline2(m, n, o, z);
        func_02096468(((Unk02096248 *) &mUnk_1e04), g->mUnk_00);
        ((Unk02096248 *) &mUnk_1e04)->mUnk_00 &= ~2;
        func_02096608(((Unk02096248 *) &mUnk_1e04), v1->mUnk_06, v1->mUnk_07, v1->mUnk_08);
        if (i == 8) {
            func_020901d4(func_02090248(r, e, v1->mUnk_00, r), e, v, 2, 1, 1);
        } else {
            func_02090248(q, e, v1->mUnk_00, 1);
        }
        func_020965f8(((Unk02096248 *) &mUnk_1e04), s, s);
        func_020965e8(((Unk02096248 *) &mUnk_1e04), t, 3);
        func_02096524(((Unk02096248 *) &mUnk_1e04));
        func_02096594(((Unk02096248 *) &mUnk_1e04), e);
        DC_FlushRange(mUnk_1e08, mUnk_1e0c);
        w = ((k + 20) << 5) + ((Unk020295fc *) mUnk_7044[0])->mUnk_20->mUnk_00->mUnk_00;
        if (mUnk_7059 == 2) {
            func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_1e08, w, mUnk_1e0c);
        } else if (mUnk_7059 == 7) {
            func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) mUnk_1e08, w, mUnk_1e0c);
        }
        y = v1->mUnk_04 * v1->mUnk_05;
        k = k + y;
        j = j + y;
        if (i == 2) {
            k += 18;
        }
        if (i == 5 || i == 8) {
            k += 24;
        }
    }
    func_020b20b0(e);
}

void UnkStruct_02085060::func_02084af8() {
    Unk020f4fd0 *g;
    u32 n;
    u32 *a;
    func_02096610(((Unk02096248 *) &mUnk_1e04), 14, 2, OFFSET_PTR(u32, this, 0x44));
    g = func_02084af8_inline2();
    func_02096468(((Unk02096248 *) &mUnk_1e04), g->mUnk_00);
    ((Unk02096248 *) &mUnk_1e04)->mUnk_00 &= ~2;
    func_02096608(((Unk02096248 *) &mUnk_1e04), 2, 5, 4);
    func_020965f8(((Unk02096248 *) &mUnk_1e04), 0, 0);
    func_020965e8(((Unk02096248 *) &mUnk_1e04), 0, 3);
    func_02096524(((Unk02096248 *) &mUnk_1e04));
    func_02096594(((Unk02096248 *) &mUnk_1e04), func_02097f74(data_020f474c, 22, 0xd40006));
    DC_FlushRange(mUnk_1e08, mUnk_1e0c);
    a = (u32 *) mUnk_1e08;
    n = mUnk_1e0c;
    if (mUnk_7059 == 2) {
        func_020c4a8c(
            a,
            func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Unk0202c330, this, 0x7008))) + 0x7e0,
            n);
    } else if (mUnk_7059 == 7) {
        func_020c4954(
            a,
            func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Unk0202c330, this, 0x7008))) + 0x7e0,
            n);
    }
    func_02096610(((Unk02096248 *) &mUnk_1e04), 28, 2, OFFSET_PTR(u32, this, 0x44));
    g = func_02084af8_inline2();
    func_02096468(((Unk02096248 *) &mUnk_1e04), g->mUnk_00);
    ((Unk02096248 *) &mUnk_1e04)->mUnk_00 &= ~2;
    func_02096608(((Unk02096248 *) &mUnk_1e04), 2, 5, 4);
    func_020965f8(((Unk02096248 *) &mUnk_1e04), 0, 0);
    func_020965e8(((Unk02096248 *) &mUnk_1e04), 0, 3);
    func_02096524(((Unk02096248 *) &mUnk_1e04));
    func_02096594(((Unk02096248 *) &mUnk_1e04), func_02097f74(data_020f474c, 22, 0xd40011));
    DC_FlushRange(mUnk_1e08, mUnk_1e0c);
    a = (u32 *) mUnk_1e08;
    n = mUnk_1e0c;
    if (mUnk_7059 == 2) {
        func_020c4a8c(
            a,
            func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Unk0202c330, this, 0x7008))) + 0xb60,
            n);
    } else if (mUnk_7059 == 7) {
        func_020c4954(
            a,
            func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) OFFSET_PTR(Unk0202c330, this, 0x7008))) + 0xb60,
            n);
    }
}

void UnkStruct_02085060::func_02084df8(u8 a) {
    data_020f18ac->mUnk_0002 = a;
    func_02084e0c();
}

void UnkStruct_02085060::func_02084e0c() {
    s32 n = *OFFSET_PTR(u8, data_020f18ac, 2) - 1;
    func_0202b61c((Unk0202ba08 *) OFFSET_PTR(Unk0202c330, this, 0x6fe0), mUnk_7058,
                  ((Unk02084e0cB *) mUnk_7030)->mUnk_04->mUnk_00 + (n << 8), 0x100, 0);
    func_0202b638((Unk0202ba08 *) ((u32) this + 0x6fe0), mUnk_7058,
                  ((Unk02084e0cB *) mUnk_7030)->mUnk_08->mUnk_00 + (n << 5), 0x20);
}

s32 UnkStruct_02085060::func_v5() {
    if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_02085060::func_v4() {
    if (mUnk_7060 == 3) {
        func_0208cca4(this, 1, 0, 10, 0);
        func_02089a0c((UnkStruct_02089174 *) this);
    } else {
        func_0208cca4(this, 0, 1, 10, 0);
    }
}

// non-matching: frame, regs, order: the two byte loads from the data_020f18ac pointer (+0 and +2) go to r6 and r7 (r7
// and r6 in the other order); in the case that adds 1 to the second byte the sum stays in r1 (lsrs r1, r0, #24; cmp r1,
// #11; movs r1, #1) with no adds r1, r6, #0 before the call
s32 UnkStruct_02085060::func_02084ec4() {
    u8 b;
    u8 a;
    s32 c;
    switch (mUnk_705c) {
        case 0:
            if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
                a = data_020f18ac->mUnk_0000;
                b = *OFFSET_PTR(u8, data_020f18ac, 2);
                c = 5;
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                    c = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                    c = 4;
                    mUnk_0036 = 1;
                } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    c = 4;
                }
                switch (c) {
                    case 0:
                    case 1:
                    case 2:
                        if (a != c) {
                            data_020f18ac->mUnk_0000 = c;
                            ((UnkStruct_020b7b10 *) &mUnk_0004)->func_v2(33);
                            func_020845ac(this, a, 0);
                            func_020845ac(this, c, 1);
                        }
                        break;
                    case 3:
                        ((UnkStruct_020b7b10 *) &mUnk_0004)->func_v2(33);
                        b = b + 1;
                        if (b == 11) {
                            b = 1;
                        }
                        func_02084df8(b);
                        func_02084888();
                        func_0208df44(mUnk_7044[3], 2, 2, 3, 0, 0);
                        break;
                    case 4:
                        ((UnkStruct_020b7b10 *) &mUnk_0004)->func_v2(30);
                        mUnk_705c = 1;
                        mUnk_001c = 24;
                        mUnk_001e = -32;
                        func_0208df44(mUnk_7044[4], 2, 2, 1, 0, 0);
                        break;
                }
            }
            break;
        case 1:
            if (((Unk02084ec4B *) mUnk_7044[4])->mUnk_64 == 0) {
                func_v4();
                mUnk_705c = 2;
            }
            break;
        case 2:
            if (func_v5() != 0) {
                return mUnk_7060;
            }
            break;
    }
    return 21;
}

void UnkStruct_02085060::func_v2() {
    func_v26();
}

UnkStruct_02085060::~UnkStruct_02085060() {
    s32 i;
    void *p;
    UnkStruct_0208802cB *q;
    for (i = 0; i < 5; i++) {
        p = mUnk_7044[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            mUnk_7044[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        q = (UnkStruct_0208802cB *) mUnk_703c[i];
        if (q != 0) {
            delete q;
            mUnk_703c[i] = 0;
        }
    }
    if (mUnk_7038 != 0) {
        func_020b20b0(mUnk_7038);
    }
    if (mUnk_6fd8 != 0) {
        func_020b20b0(mUnk_6fd8);
    }
    if (mUnk_6fdc != 0) {
        func_020b20b0(mUnk_6fdc);
    }
    OFFSET_PTR(Unk0202c330, this, 0x7008)->Unk0202c330::~Unk0202c330();
    OFFSET_PTR(Unk0202c330, this, 0x6fe0)->Unk0202c330::~Unk0202c330();
}

// non-matching: size: each of the two member constructor calls (placement new) is preceded by cmp r0, #0 / beq; the
// calls follow adds r0, r4, r0 directly; 8 bytes larger
UnkStruct_02085060::UnkStruct_02085060() {
    mUnk_6fd8 = 0;
    mUnk_6fdc = 0;
    ::new (OFFSET_PTR(Unk0202c330, this, 0x6fe0)) Unk0202c330(0);
    ::new (OFFSET_PTR(Unk0202c330, this, 0x7008)) Unk0202c330(0);
    mUnk_7034 = 0;
    mUnk_7038 = 0;
    mUnk_7058 = 1;
    mUnk_7059 = 2;
    mUnk_705a = 0;
    mUnk_705b = 0;
    mUnk_705c = 0;
    mUnk_7060 = 3;
}

void UnkStruct_0206ffa8::func_v26() {}

// non-matching: size: each of the 6 constructor calls on members (placement new) is preceded by cmp r0, #0 / beq; the
// calls follow adds r0, r4, r0 directly; 28 bytes larger
Unk020f4724B *func_02085324(Unk020f4724B *a, s32 *b) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) a;
    func_02020474(a);
    *(void **) a = data_020eb7b8;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8((s32) b);
    *OFFSET_PTR(Unk02077980B, a, 0x14) = *(Unk02077980B *) b;
    ((UnkStruct_02071058 *) a)->mUnk_0038 = 0;
    ((UnkStruct_02071058 *) a)->mUnk_003c = 0;
    ((UnkStruct_02071058 *) a)->mUnk_0040 = 0;
    *(void **) a = data_020e9bc8;
    new (&t->mUnk_20c4) Unk02096248;
    t->mUnk_38e8 = 0;
    t->mUnk_38ec = 0;
    new (&t->mUnk_38f0) Unk0202c330(0);
    new (&t->mUnk_3918) Unk0202c330(0);
    new (&t->mUnk_3940) UnkStruct_0208e818;
    new (&t->mUnk_4798) UnkStruct_0208eebc(0, 2);
    t->mUnk_4808 = 0;
    t->mUnk_480c = -1;
    t->mUnk_4810 = 0;
    t->mUnk_4811 = 1;
    *(void **) a = data_020e9ae0;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb404);
    t->mUnk_38e8 = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb424);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb43c);
    t->mUnk_38ec = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb45c);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(a, 22);
    func_0208e818(&t->mUnk_3940, data_020eaa10[10]);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    t->mUnk_3940.mUnk_0e52 = 0;
    func_0208cc78((UnkStruct_02074ad4 *) a, 10);
    if (func_02085324_inline2(&d)) {
        FS_CloseFile(&d);
    }
    return a;
}

void UnkStruct_0206ff74::func_v26() {}

// non-matching: size: each of the 6 constructor calls on members (placement new) is preceded by cmp r0, #0 / beq; the
// calls follow adds r0, r4, r0 directly; 28 bytes larger
Unk020f4724B *func_020855f0(Unk020f4724B *a, s32 *b) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) a;
    func_02020474(a);
    *(void **) a = data_020eb7b8;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8((s32) b);
    *OFFSET_PTR(Unk02077980B, a, 0x14) = *(Unk02077980B *) b;
    ((UnkStruct_02071058 *) a)->mUnk_0038 = 0;
    ((UnkStruct_02071058 *) a)->mUnk_003c = 0;
    ((UnkStruct_02071058 *) a)->mUnk_0040 = 0;
    *(void **) a = data_020e9bc8;
    new (&t->mUnk_20c4) Unk02096248;
    t->mUnk_38e8 = 0;
    t->mUnk_38ec = 0;
    new (&t->mUnk_38f0) Unk0202c330(0);
    new (&t->mUnk_3918) Unk0202c330(0);
    new (&t->mUnk_3940) UnkStruct_0208e818;
    new (&t->mUnk_4798) UnkStruct_0208eebc(0, 2);
    t->mUnk_4808 = 0;
    t->mUnk_480c = -1;
    t->mUnk_4810 = 0;
    t->mUnk_4811 = 1;
    *(void **) a = data_020e9b54;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb474);
    t->mUnk_38e8 = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb490);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb4a4);
    t->mUnk_38ec = func_020b20e8(func_02085324_inline(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb4c4);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(a, 22);
    func_0208e818(&t->mUnk_3940, data_020eaa10[10]);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    t->mUnk_3940.mUnk_0e52 = 0;
    func_0208cc78((UnkStruct_02074ad4 *) a, 10);
    if (func_02085324_inline2(&d)) {
        FS_CloseFile(&d);
    }
    return a;
}

s32 UnkStruct_02085adc::func_020858b8(u16 a, u16 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208e8bc(&t->mUnk_4798) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_v9(a, b);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (t->mUnk_4798.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

void UnkStruct_02085adc::func_v10() {
    Unk02085324C *t = (Unk02085324C *) this;
    func_0208ee58(&t->mUnk_4798, 15, 128, 96, 30, 0);
    t->mUnk_480c = -1;
}

s32 UnkStruct_02085adc::func_v9(s32 a, s32 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208ea70(&t->mUnk_4798, a, b) == 0) {
        return -1;
    }
}

s32 UnkStruct_02085adc::func_v5() {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_02020278(this) != 0 && func_0202025c(this) != 0 && func_0208e8e8(&t->mUnk_4798) == 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_02085adc::func_v4() {
    Unk02085324C *t = (Unk02085324C *) this;
    func_0208cca4(this, 0, 1, 10, 0);
    if (func_0208e8e8(&t->mUnk_4798) == 0) {
        func_0208e938(&t->mUnk_4798, 0, 6, 6, 2, 10, 5);
    }
}

void UnkStruct_02085adc::func_v2() {
    Unk02085324C *t = (Unk02085324C *) this;
    s32 r;
    if (t->mUnk_4811 != 0) {
        func_v26();
        t->mUnk_4811 = 0;
    }
    func_0208e6f4(&t->mUnk_3940);
    func_0208ea0c(&t->mUnk_4798);
    if (t->mUnk_4810 == 0) {
        if (func_0202025c(this) != 0) {
            r = func_020858b8(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    t->mUnk_480c = 0;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(36);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    t->mUnk_480c = 1;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(37);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    func_v6();
}

// non-matching: size: after the last member destructor call the tail is ldr r0, [pc] (data_020eb7b8) / str r0, [r4, #0]
// / adds r0, r4, #4 / bl / adds r0, r4, #0 / bl func_02020470; here it is adds r0, r4, #0 / bl, one call to the base
// destructor; 16 bytes smaller in the deleting form, 12 bytes smaller in the complete form; the base-object form is not
// emitted
UnkStruct_02085adc::~UnkStruct_02085adc() {
    Unk02085324C *t = (Unk02085324C *) this;
    if (t->mUnk_38e8 != 0) {
        func_020b20b0(t->mUnk_38e8);
    }
    if (t->mUnk_38ec != 0) {
        func_020b20b0(t->mUnk_38ec);
    }
    t->mUnk_4798.UnkStruct_0208eebc::~UnkStruct_0208eebc();
    t->mUnk_3940.UnkStruct_0208e818::~UnkStruct_0208e818();
    t->mUnk_3918.Unk0202c330::~Unk0202c330();
    t->mUnk_38f0.Unk0202c330::~Unk0202c330();
    t->mUnk_20c4.Unk02096248::~Unk02096248();
}

s32 UnkStruct_0206ff30::func_v28() {
    return 1;
}

void UnkStruct_0206ff30::func_v27(s32 a, s32 b, s32 c) {
    mUnk_54d0 = 0x1000;
}

s32 UnkStruct_0206ff30::func_v26() {
    s32 r;
    if (mUnk_54dc == 0) {
        if (func_0202025c(this) != 0) {
            r = func_02086aec(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_54d8 = 0;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(36);
                    func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mUnk_54d8 = 1;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(37);
                    func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return 23;
}

#pragma thumb off
