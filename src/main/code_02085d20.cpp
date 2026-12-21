#include "main/code_02085d20.h"
#include "main/code_02006e80.h"
#include "main/code_02074ad4.h"
#include "main/code_02001af4.h"
#include "main/code_020200cc.h"
#include "main/code_0202025c.h"
#include "main/code_0201c21c.h"
#include "main/code_02018fcc.h"
#include "main/code_020701e4.h"
#include "main/code_0208ddd4.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b6cc.h"
#include "main/code_02029f5c.h"
#include "main/code_02029eb4.h"
#include "main/code_02029ee4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208eac8.h"
#include "main/code_0208f674.h"
#include "main/code_0208f878.h"
#include "main/code_0208e938.h"
#include "main/code_02088c34.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_020c4000.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02084888.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_020a8bb4.h"
#include "main/code_0207208c.h"
#include "main/code_0206facc.h"
#include "main/code_02097ef0.h"
#include "main/code_02097f74.h"
#include "main/code_0209a708.h"
#include "main/code_020756c4.h"
#include "main/code_02012ef4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_0208eb20.h"
#include "main/code_0209abc0.h"
#include "main/code_020b44a0.h"

#pragma thumb on

inline UnkStruct_0208ddd4::UnkStruct_0208ddd4() : Unk020295fc(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = func_020b20e8(0x6400);
}

static inline s32 func_02085d20_inline(FSFile *f, s32 z) {
    return (f->mStat & 0x10) != 0 ? 1 : z;
}

static inline u32 func_02085d20_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02085f24_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

UnkStruct_0206ff30::UnkStruct_0206ff30(s32 *param_1) : UnkStruct_020873ec(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb404);
    t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb424);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb43c);
    t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb4dc);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, data_020eac10[2]);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

// non-matching: pool, regs, order: in the four index expressions the data_020f4fbc pointer chain before ldrb r1, [r0,
// #0] of the byte at +0x30 vs ldrb r2 before it; muls r1, r0 / adds r0, r2, r1 vs muls r2, r0 / adds r0, r1, r2; before
// the first two func_020c4af4 calls the word at +0x20c8 before the halfword at +0x20cc vs after it; the pool words
// at +0x294 and +0x2a0 vs the reverse order
void UnkStruct_0206fefc::func_v29() {
    Unk02085324C *t = (Unk02085324C *) this;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    FSFile f;
    u32 n;
    u16 *p;
    func_02096610(&t->mUnk_20c4, 23, 2, OFFSET_PTR(u32, this, 0x44));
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
            s32 s = e->mUnk_08;
            const u8 *u = e->mUnk_04;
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
            if (func_02085f24_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&t->mUnk_20c4, g->mUnk_00);
    func_02096608(&t->mUnk_20c4, 1, 3, 2);
    t->mUnk_20c4.mUnk_00 &= ~2;
    p = func_02097f74(data_020f474c, 12, data_020f4fbc->mUnk_0c[*OFFSET_PTR(u8, this, 0x30)].mUnk_18 != 0);
    func_020965f8(&t->mUnk_20c4, 0, 0);
    func_020965e8(&t->mUnk_20c4, 0, 3);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x20, t->mUnk_20c4.mUnk_08);
    func_02096610(&t->mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    p = func_02097f74(data_020f474c, 13, data_020f4fbc->mUnk_0c[*OFFSET_PTR(u8, this, 0x30)].mUnk_1c != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x5e0, t->mUnk_20c4.mUnk_08);
    func_02096610(&t->mUnk_20c4, 15, 2, OFFSET_PTR(u32, this, 0x44));
    p = func_02097f74(data_020f474c, 14, data_020f4fbc->mUnk_0c[*OFFSET_PTR(u8, this, 0x30)].mUnk_20 != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0x9a0, t->mUnk_20c4.mUnk_08);
    func_02096610(&t->mUnk_20c4, 26, 10, OFFSET_PTR(u32, this, 0x44));
    p = func_02097f74(data_020f474c, 15, data_020f4fbc->mUnk_0c[*OFFSET_PTR(u8, this, 0x30)].mUnk_24 != 0);
    func_02096524(&t->mUnk_20c4);
    func_020965c8(&t->mUnk_20c4, p);
    DC_FlushRange(t->mUnk_20c4.mUnk_04, t->mUnk_20c4.mUnk_08);
    func_020c4af4(t->mUnk_20c4.mUnk_04, 0xd60, t->mUnk_20c4.mUnk_08);
}

s32 UnkStruct_0206fefc::func_v28() {
    return 1;
}

void UnkStruct_0206fefc::func_v27(s32 a) {
    mUnk_54d0 = 0x1000;
}

s32 UnkStruct_0206fefc::func_v26() {
    s32 r;
    if (mUnk_54dc == 0) {
        if (func_0202025c(this) != 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (r) {
                    case 14:
                        mUnk_54d8 = 0;
                        OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(36);
                        func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10,
                                      5);
                        break;
                    case 15:
                        mUnk_54d8 = 1;
                        OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(37);
                        func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x4798), (signed char) (u8) r, 6, 6, 2, 10,
                                      5);
                        break;
                }
            }
        }
    }
    return 22;
}

UnkStruct_0206fefc::UnkStruct_0206fefc(s32 *param_1) : UnkStruct_020873ec(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb474);
    t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38e8, 0);
    DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb490);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
    func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    func_020b45b8(&d, data_020eb4a4);
    t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
    func_020b44a0(&d, t->mUnk_38ec, 0);
    DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
    func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb4c4);
    func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
    func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
    func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, data_020eab90.mUnk_70);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 30;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

s32 UnkStruct_02086828::func_v28() {
    Unk02085324C *t = (Unk02085324C *) this;
    return func_02018fcc(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]]) != 0x1000;
}

void UnkStruct_02086828::func_v27(s32 a) {
    mUnk_54d0 = func_0201c21c(data_020f18b8, 0x1000d1);
    if (mUnk_54d0 == 0) {
        mUnk_54d0 = 0x1000;
    }
}

s32 UnkStruct_02086828::func_v26() {
    Unk02085324C *t = (Unk02085324C *) this;
    s32 r;
    UnkStruct_0208802cD **q;
    UnkStruct_0209a610 *p;
    switch (mUnk_54fc) {
        case 0:
            if (func_0208e8e8(&t->mUnk_4798) == 0) {
                if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
                    p = mUnk_54f8;
                    if (p != 0) {
                        p->UnkStruct_0209a610::~UnkStruct_0209a610();
                        func_020b20cc(p);
                    }
                }
                func_0208ee58(&t->mUnk_4798, 10, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 0, 0);
                if (mUnk_54d0 == 0x1000 || *OFFSET_PTR(s32, data_020f18b8, 0x24) <= 0) {
                    q = &t->mUnk_4798.mUnk_48[func_0208eac8(&t->mUnk_4798, 33)];
                    if (*q != 0) {
                        func_0208f674((Unk0208f674 *) *q, 0);
                    }
                    if (*q != 0) {
                        func_0208f878((Unk0208f878 *) *q, 1);
                    }
                }
            }
            if (func_0202025c(this) != 0) {
                if (func_0208e8bc(&t->mUnk_4798) != 0) {
                    mUnk_54fc = 2;
                }
            }
            break;
        case 2:
            r = -1;
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                r = 6;
                mUnk_0014.mUnk_22 = 1;
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                r = 6;
            }
            switch (r) {
                case 6:
                    mUnk_54fc = 7;
                    func_0208cca4(this, 0, 1, 10, 0);
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(32);
                    break;
                case 33:
                    mUnk_54fc = 3;
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(31);
                    break;
            }
            break;
        case 3:
            if (func_0208e8e8(&t->mUnk_4798) == 0) {
                mUnk_54fc = 4;
                mUnk_54f8 = func_0209ac38(6, 0x12e0008, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (func_0209ac08(6) == 0) {
                func_0208ee58(&t->mUnk_4798, 15, 128, 96, 30, 0);
                mUnk_54fc = 5;
            }
            break;
        case 5:
            r = func_02086aec(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_54fc = 6;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(36);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    data_020f18c8->vfunc_110(0);
                    func_0209abe0(6);
                    break;
                case 15:
                    mUnk_54fc = 0;
                    OFFSET_PTR(UnkStruct_020b7b10, this, 4)->func_v2(37);
                    func_0208e938(&t->mUnk_4798, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    func_0209abe0(6);
                    break;
            }
            break;
        case 6:
            if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
                p = mUnk_54f8;
                if (p != 0) {
                    p->UnkStruct_0209a610::~UnkStruct_0209a610();
                    func_020b20cc(p);
                }
            }
            break;
        case 7:
            if (func_v5() != 0) {
                return 3;
            }
            break;
    }
    return 7;
}

UnkStruct_02086828::~UnkStruct_02086828() {
    UnkStruct_0209a610 *p;
    if (func_02098a3c(data_020f4754, mUnk_54f8) != 0) {
        p = mUnk_54f8;
        if (p != 0) {
            p->UnkStruct_0209a610::~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
}

UnkStruct_02086828::UnkStruct_02086828(s32 *param_1) : UnkStruct_020873ec(*(Unk020737c8D *) param_1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    Unk02085324C *t = (Unk02085324C *) this;
    s32 z;
    mUnk_54f8 = 0;
    mUnk_54fc = 0;
    func_v27(0);
    mUnk_54d4 = func_v28();
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (t->mUnk_38e8 == 0) {
        func_020b45b8(&d, data_020eb4f4);
        t->mUnk_38e8 = func_020b20e8(func_02085d20_inline2(&d, 1));
        func_020b44a0(&d, t->mUnk_38e8, 0);
        DC_FlushRange(t->mUnk_38e8, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_38e8, func_020b4554(&d));
        e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb50c);
        func_0202b6f4((Unk0202ba08 *) &t->mUnk_38f0, 0x800);
        func_0202b688((Unk0202ba08 *) &t->mUnk_38f0, &t->mUnk_20e8);
        func_0202b5c8((Unk0202ba08 *) &t->mUnk_38f0, 5, 0x4000, 0x60, 0x800);
        func_0202b708((Unk0202ba08 *) &t->mUnk_38f0, e, 5, 0, 0);
    }
    if (t->mUnk_38ec == 0) {
        func_020b45b8(&d, data_020eb520);
        t->mUnk_38ec = func_020b20e8(func_02085d20_inline2(&d, 1));
        func_020b44a0(&d, t->mUnk_38ec, 0);
        DC_FlushRange(t->mUnk_38ec, func_020b4554(&d));
        func_020b5148(&c, t->mUnk_38ec, func_020b4554(&d));
        e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb53c);
        func_0202b6f4((Unk0202ba08 *) &t->mUnk_3918, 0x400);
        func_0202b688((Unk0202ba08 *) &t->mUnk_3918, &t->mUnk_30e8);
        func_0202b5c8((Unk0202ba08 *) &t->mUnk_3918, 6, 0x1000, 0x80, 0x400);
        func_0202b708((Unk0202ba08 *) &t->mUnk_3918, e, 6, 0, 0);
    }
    func_020200cc(this, 22);
    func_0208e818(&t->mUnk_3940, data_020eaa10[10]);
    func_02029f10(&t->mUnk_3940.mUnk_0e00, 24, -32);
    func_02029f5c(&t->mUnk_3940.mUnk_0e00, 0);
    func_0208e6e0(&t->mUnk_3940, 22, 21);
    t->mUnk_3940.mUnk_0e4c = 3;
    t->mUnk_3940.mUnk_0e50 = 8;
    z = 0;
    t->mUnk_3940.mUnk_0e52 = z;
    if (func_02085d20_inline(&d, z)) {
        FS_CloseFile(&d);
    }
}

s32 UnkStruct_020873ec::func_02086aec(u16 a, u16 b) {
    Unk02085324C *t = (Unk02085324C *) this;
    if (func_0208e8bc(&t->mUnk_4798) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_v9(a, b);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (mUnk_4798.mUnk_6c == 0) {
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

void UnkStruct_020873ec::func_02086b78(s32 a) {
    for (s32 i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            func_02029f5c(mUnk_54e4[i], a);
        }
    }
}

void UnkStruct_020873ec::func_02086ba4() {
    if (mUnk_54ec != 0) {
        func_02029f10(mUnk_54ec, (0xcb - mUnk_54f0) & 0x1ff, 0x4f);
    }
}

void UnkStruct_020873ec::func_02086bd4() {
    s32 v;
    u16 h;
    if (mUnk_54ec == 0) {
        mUnk_54ec = new UnkStruct_0208ddd4();
    }
    if (mUnk_54ec->mUnk_54 != 0) {
        func_0208ddd4(mUnk_54ec);
    }
    v = mUnk_54d0;
    if (v != 0x1000) {
        if (v >= 0x1039 && v < 0x1040) {
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, data_020f18ac, (v - 0x1039) * 0x56c), 0x74);
        } else {
            Unk020f18b4 *g = data_020f18b4;
            s32 k = v - 0x1000;
            if (k < 0) {
                k = 0;
            }
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, g->mUnk_144, k * 100), 0x5c);
        }
        if (h != 0) {
            func_0208dea0(mUnk_54ec, (u8 *) *OFFSET_PTR(u32, data_020f1898->mUnk_08, h * 20), data_020ead1c, 1);
            func_02029eb4(mUnk_54ec);
            func_02029f5c(mUnk_54ec, 0);
            func_02029ee4(mUnk_54ec, 1);
        } else {
            func_02029f5c(mUnk_54ec, 1);
        }
    } else {
        func_02029f5c(mUnk_54ec, 1);
    }
}

void UnkStruct_020873ec::func_02086cec() {
    switch (mUnk_54f4) {
        case 1:
            mUnk_54f0 = (mUnk_54f0 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0x100) {
                mUnk_54f4 = 3;
                func_v27(1);
                func_v29();
                func_02086bd4();
                mUnk_3940.mUnk_0e4c = 3;
                mUnk_3940.mUnk_0e50 = 8;
                mUnk_3940.mUnk_0e52 = 0;
            }
            break;
        case 2:
            mUnk_54f0 = (mUnk_54f0 + 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0x100) {
                mUnk_54f4 = 4;
                func_v27(2);
                func_v29();
                func_02086bd4();
                mUnk_3940.mUnk_0e4c = 3;
                mUnk_3940.mUnk_0e50 = 8;
                mUnk_3940.mUnk_0e52 = 0;
            }
            break;
        case 3:
            mUnk_54f0 = (mUnk_54f0 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0) {
                mUnk_54f4 = 0;
                func_02086b78(0);
            }
            break;
        case 4:
            mUnk_54f0 = (mUnk_54f0 + 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x80, mUnk_54f0, mUnk_54f2);
            if (mUnk_54f0 == 0) {
                mUnk_54f4 = 0;
                func_02086b78(0);
            }
            break;
    }
}
