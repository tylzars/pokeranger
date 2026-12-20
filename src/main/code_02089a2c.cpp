#include "main/code_02089a2c.h"
#include "main/code_02029ee4.h"
#include "file_archive_access_7.h"
#include "main/code_020194b0.h"
#include "main/code_0202b6cc.h"
#include "main/code_020707e8.h"
#include "main/code_02085d20.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_0207208c.h"
#include "main/code_0208acc4.h"
#include "main/code_02097f74.h"
#include "main/code_020701e4.h"
#include "main/code_02001afc.h"
#include "main/code_02018fcc.h"
#include "main/code_020200cc.h"
#include "main/code_0202a088.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b61c.h"
#include "main/code_0202b688.h"
#include "main/code_0202b708.h"
#include "main/code_02090068.h"
#include "main/code_020901d4.h"
#include "main/code_02090248.h"
#include "main/code_020964f8.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

#pragma thumb on

static inline s32 func_02089abc_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02089abc_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_02089a2c(UnkStruct_0208a0b4 *a, s32 b, s32 c, u16 d) {
    if (((UnkStruct_0208bf1c *) a)->func_v6() == 3 || ((UnkStruct_0208bf1c *) a)->func_v6() == 4) {
        func_0208e818(&a->mUnk_36bc, (s32) data_020eab90.mUnk_58);
    } else {
        func_0208e818(&a->mUnk_36bc, data_020ea990.mUnk_60);
    }
    func_02029f10(&a->mUnk_36bc.mUnk_0e00, b, c);
    func_0208e6e0(&a->mUnk_36bc, 25, 19);
    func_02029f5c(&a->mUnk_36bc.mUnk_0e00, 0);
    a->mUnk_36bc.mUnk_0e4c = 3;
    a->mUnk_36bc.mUnk_0e50 = d;
    a->mUnk_36bc.mUnk_0e52 = 0;
}

// non-matching: order: the movs r4, #0 sits at +0x10e, before the pool loads and the ldrh at +0x120; the other order
// has it after that ldrh
void func_02089abc(UnkStruct_0208a0b4 *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    s32 i;
    u16 n;

    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb5f0);
    a->mUnk_3680 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3680, 0);
    DC_FlushRange(a->mUnk_3680, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3680, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_368c[0] = new Unk020295fc(32);
    func_0202a088(a->mUnk_368c[0], (s32) p, 1, 1);
    func_0202a148(a->mUnk_368c[0], 0);
    func_02029ee4(a->mUnk_368c[0], 1);
    func_02029f5c(a->mUnk_368c[0], 1);
    func_02029f10(a->mUnk_368c[0], 15, 173);
    for (i = 1; i < 10; i++) {
        a->mUnk_368c[i] = new Unk020295fc(*a->mUnk_368c[0]);
        func_0202a148(a->mUnk_368c[i], i);
        if ((i & 1) == 0) {
            func_02029f10(a->mUnk_368c[i], i * 25 + 15, 173);
        } else {
            func_02029f10(a->mUnk_368c[i], i * 25 + 15, 180);
        }
    }
    n = *(u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c4);
    for (i = 0; i < n; i++) {
        func_02029f5c(a->mUnk_368c[i], 0);
    }
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_020b45b8(&f, data_020eb60c);
    } else {
        func_020b45b8(&f, data_020eb620);
    }
    a->mUnk_3684 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3684, 0);
    DC_FlushRange(a->mUnk_3684, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3684, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_36b4 = new Unk020295fc(32);
    func_0202a088(a->mUnk_36b4, (s32) p, 1, 1);
    func_02029ee4(a->mUnk_36b4, 0);
    func_02029f5c(a->mUnk_36b4, 0);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_02029f10(a->mUnk_36b4, 188, 52);
    } else {
        func_02029f10(a->mUnk_36b4, 185, 52);
    }
    func_02029f1c(a->mUnk_36b4, 1);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 0) {
        func_020b45b8(&f, data_020eb638);
    } else {
        func_020b45b8(&f, data_020eb650);
    }
    a->mUnk_3688 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3688, 0);
    DC_FlushRange(a->mUnk_3688, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3688, func_020b4554(&f));
    p = func_020b4fb0(&g, data_020ead1c);
    a->mUnk_36b8 = new Unk020295fc(32);
    func_0202a088(a->mUnk_36b8, (s32) p, 2, 1);
    func_02029ee4(a->mUnk_36b8, 1);
    func_02029f10(a->mUnk_36b8, 234, 46);
    func_02029f1c(a->mUnk_36b8, 1);
    if (func_02019164((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) != 0) {
        func_02029f5c(a->mUnk_36b8, 0);
        a->mUnk_4515 = 1;
    } else {
        func_02029f5c(a->mUnk_36b8, 1);
        a->mUnk_4515 = 0;
    }
    if (func_02089abc_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02089e3c(UnkStruct_0208a0b4 *a) {
    Unk020b4f84 g;
    FSFile f;
    Unk0202ba08B *b;

    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb668);
    a->mUnk_3628 = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_3628, 0);
    DC_FlushRange(a->mUnk_3628, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_3628, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&g, data_020eb680);
    func_0202b6f4((Unk0202b6cc *) &a->mUnk_3630, 0x800);
    func_0202b688((Unk0202ba08 *) &a->mUnk_3630, &a->mUnk_1e28[0]);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_3630, 5, 0x3800, 0x60, 0x800);
    b->mUnk_04->mUnk_04 = 0x1600;
    func_0202b708((Unk0202ba08 *) &a->mUnk_3630, b, 5, 0, 0);
    if (*(u8 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x56ec) == 1) {
        func_0202b638((Unk0202ba08 *) &a->mUnk_3630, 5, (u8 *) b->mUnk_08->mUnk_00 + 32, 32);
    }
    func_020b45b8(&f, data_020eb2d8);
    a->mUnk_362c = func_020b20e8(func_02089abc_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_362c, 0);
    DC_FlushRange(a->mUnk_362c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_362c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&g, data_020eb2f0);
    func_0202b6f4((Unk0202b6cc *) &a->mUnk_3658, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_3658, &a->mUnk_1e28[0x1000]);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_3658, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_3658, b, 6, 0, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    if (func_02089abc_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0208a028(UnkStruct_0208a0b4 *a) {
    a->mUnk_4514 = 1;
    func_02089e3c(a);
    func_02089abc(a);
    func_020200cc(a, 30);
}

void func_0208a04c(UnkStruct_0208a0b4 *a) {
    if (a->mUnk_4514 != 0) {
        if (a->mUnk_4515 == 0) {
            if (func_02019164((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) !=
                0) {
                func_02029f5c(a->mUnk_36b8, 0);
                a->mUnk_4515 = 1;
            }
        }
        func_0208e6f4(&a->mUnk_36bc);
    }
}

UnkStruct_0208a0b4::~UnkStruct_0208a0b4() {
    s32 i;
    Unk020295fc *p;
    for (i = 0; i < 10; i++) {
        p = mUnk_368c[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
            mUnk_368c[i] = 0;
        }
    }
    p = mUnk_36b4;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
    }
    p = mUnk_36b8;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
    }
    if (mUnk_3680 != 0) {
        func_020b20b0(mUnk_3680);
    }
    if (mUnk_3684 != 0) {
        func_020b20b0(mUnk_3684);
    }
    if (mUnk_3688 != 0) {
        func_020b20b0(mUnk_3688);
    }
    if (mUnk_3628 != 0) {
        func_020b20b0(mUnk_3628);
    }
    if (mUnk_362c != 0) {
        func_020b20b0(mUnk_362c);
    }
}

UnkStruct_0208a0b4::UnkStruct_0208a0b4(s32 *a)
    : UnkStruct_0202025c(a), mUnk_3628(0), mUnk_362c(0), mUnk_3630(0), mUnk_3658(0), mUnk_3680(0), mUnk_3684(0),
      mUnk_3688(0), mUnk_36b4(0), mUnk_36b8(0) {
    s32 i;
    mUnk_4514 = 0;
    mUnk_4515 = 0;
    for (i = 0; i < 10; i++) {
        mUnk_368c[i] = 0;
    }
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
}

s32 UnkStruct_0208ab34::func_v29(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    u32 z;
    u32 q2;
    u16 *w;
    u16 *buf;
    u16 *x;
    s32 i;
    s32 j;
    u32 k;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const u8 *u;
    s32 v;
    u32 n;
    FSFile f;

    if (data_020f4724->mUnk_2aa == 0 && b == 0) {
        r = 0;
    } else {
        s = 71;
        t = 0;
        buf = (u16 *) func_020b20e8(200);
        i = 0;
        data_020f4724->mUnk_2aa = i;
        for (i = 0; i < 7; i++) {
            k = t << 5;
            k &= ~3;
            func_02096610((Unk02096248 *) &mUnk_2f84, 15, 2, (u32 *) ((u8 *) this + 0x1544 + k));
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_020e89dc;
                for (j = 0; j < 1; j++) {
                    h = &data_020e89dc[j];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                q = func_020b2118(12);
                if (q != 0) {
                    u8 d = e->mUnk_0d;
                    v = e->mUnk_08;
                    u = e->mUnk_04;
                    q->mUnk_08 = e->mUnk_0c;
                    q->mUnk_09 = d;
                    func_020b46d8(&f, u);
                    n = func_020b4554(&f);
                    q->mUnk_00 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, q->mUnk_00, 0);
                    DC_FlushRange(q->mUnk_00, n);
                    func_020b45b8(&f, (u8 *) v);
                    n = func_020b4554(&f);
                    q->mUnk_04 = (u8 *) func_020b20e8(n);
                    func_020b44a0(&f, q->mUnk_04, 0);
                    DC_FlushRange(q->mUnk_04, n);
                    if (func_02089abc_inline(&f) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = q;
            }
            func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
            ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
            func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
            func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
            if (data_020f4724->mUnk_270[i] != 0) {
                w = func_02098000(data_020f474c, data_020f4724->mUnk_270[i], 0);
                func_02090108(0, buf, data_020f4724->mUnk_28c[i], 4, 0, 1);
                x = buf;
            } else {
                w = data_020e8548;
                x = w;
            }
            if ((i & 1) != 0) {
                func_02096608((Unk02096248 *) &mUnk_2f84, 1, 9, 7);
            } else {
                func_02096608((Unk02096248 *) &mUnk_2f84, 1, 10, 8);
            }
            func_02096524((Unk02096248 *) &mUnk_2f84);
            func_020965c8((Unk02096248 *) &mUnk_2f84, w);
            ((Unk02096248 *) &mUnk_2f84)->mUnk_0b = 82;
            func_020965c8((Unk02096248 *) &mUnk_2f84, x);
            DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
            z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
            q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5808)) + (s << 5);
            func_020b6674(data_020f5008, 112, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
            s += 30;
            t += 30;
        }
        func_020b20b0(buf);
    }
    return r;
}

void UnkStruct_0208ab34::func_v28() {
    s32 v;
    s32 v2;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g2;
    Unk020f4fd0 *g;
    u32 z;
    u32 q2;
    u16 *buf;
    s32 j;
    u32 n;
    u32 *p;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const u8 *u;
    UnkStruct_020e89dc *e1;
    UnkStruct_020e89dc *h1;
    Unk02096248B *q1;
    const u8 *u1;
    s32 j1;
    u32 n1;
    FSFile f;
    FSFile f2;
    u32 *a;
    buf = (u16 *) func_020b20e8(200);
    w = func_02097f74(
        data_020f474c, 5,
        ((UnkStruct_0208802cC *) (*((void **) ((u8 *) data_020f44bc + 0x6f38))) + *((s32 *) ((u8 *) this + 0x14)))
            ->mUnk_04);
    a = (u32 *) ((u8 *) this + 0x44);
    p = a;
    func_02096610((Unk02096248 *) (&mUnk_2f84), 14, 2, p);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (j = 0; j < 1; j++) {
            h = &data_020e89dc[j];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }

        q = func_020b2118(12);
        if (q != 0) {
            u8 d = e->mUnk_0d;
            v = e->mUnk_08;
            u = e->mUnk_04;
            q->mUnk_08 = e->mUnk_0c;
            q->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            q->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_00, 0);
            DC_FlushRange(q->mUnk_00, n);
            func_020b45b8(&f, (u8 *) v);
            n = func_020b4554(&f);
            q->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, q->mUnk_04, 0);
            DC_FlushRange(q->mUnk_04, n);
            if (func_02089abc_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = q;
    }
    func_02096468((Unk02096248 *) (&mUnk_2f84), g->mUnk_00);
    func_02096608((Unk02096248 *) (&mUnk_2f84), 2, 3, 1);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 2, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    func_02096594((Unk02096248 *) (&mUnk_2f84), w);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x180;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    func_02090248(func_020901d4(0, buf, data_020f4724->mUnk_2a8, 3, 0, 0), buf, 0xd40016, 1);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) (&mUnk_2f84), 14, 2, (u32 *) ((u8 *) p + 0x380));
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 0, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    w = func_02097f74(data_020f474c, 22, 0xd4008c);
    func_020965c8((Unk02096248 *) (&mUnk_2f84), w);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_0b = 92;
    func_020965c8((Unk02096248 *) (&mUnk_2f84), buf);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x500;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    x = func_02097f74(data_020f474c, 22, 0xd40017);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) (&mUnk_2f84), 28, 4, (u32 *) ((u8 *) p + 0x700));
    g2 = data_020f4fd0;
    if (g2->mUnk_00 == 0) {
        e1 = data_020e89dc;
        for (j1 = 0; j1 < 1; j1++) {
            h1 = &data_020e89dc[j1];
            if (h1->mUnk_00 == 0) {
                e1 = h1;
                break;
            }
        }

        q1 = func_020b2118(12);
        if (q1 != 0) {
            u8 d = e1->mUnk_0d;
            v2 = e1->mUnk_08;
            u1 = e1->mUnk_04;
            q1->mUnk_08 = e1->mUnk_0c;
            q1->mUnk_09 = d;
            func_020b46d8(&f2, u1);
            n1 = func_020b4554(&f2);
            q1->mUnk_00 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_00, 0);
            DC_FlushRange(q1->mUnk_00, n1);
            func_020b45b8(&f2, (u8 *) v2);
            n1 = func_020b4554(&f2);
            q1->mUnk_04 = (u8 *) func_020b20e8(n1);
            func_020b44a0(&f2, q1->mUnk_04, 0);
            DC_FlushRange(q1->mUnk_04, n1);
            if (func_02089abc_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = q1;
    }
    func_02096468((Unk02096248 *) (&mUnk_2f84), g2->mUnk_00);
    func_020965f8((Unk02096248 *) (&mUnk_2f84), 2, 0);
    func_020965e8((Unk02096248 *) (&mUnk_2f84), 0, 3);
    func_02096524((Unk02096248 *) (&mUnk_2f84));
    func_020965c8((Unk02096248 *) (&mUnk_2f84), x);
    func_020964f8((Unk02096248 *) (&mUnk_2f84));
    func_02090248(func_020901d4(0, buf, data_020f18c8->vfunc_22(0), 6, 0, 0), buf, 0xd40018, 1);
    ((Unk02096248 *) (&mUnk_2f84))->mUnk_0b = 162;
    func_020965c8((Unk02096248 *) (&mUnk_2f84), buf);
    DC_FlushRange(((Unk02096248 *) (&mUnk_2f84))->mUnk_04, ((Unk02096248 *) (&mUnk_2f84))->mUnk_08);
    z = ((Unk02096248 *) (&mUnk_2f84))->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_57e0)) + 0x880;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) (&mUnk_2f84))->mUnk_04, q2, z);
    func_020b20b0(buf);
}

void UnkStruct_0208ab34::func_v27() {}

void UnkStruct_0208ab34::func_v26() {}

UnkStruct_0208ab34::~UnkStruct_0208ab34() {}

UnkStruct_0208ab34::UnkStruct_0208ab34(s32 *a) : UnkStruct_0208bf1c(a) {
    func_02070798(data_020f4724, 1);
    func_020707e8((Unk020707e8 *) data_020f4724);
}

void UnkStruct_0208b4d8::func_0208ab90() {
    if (mUnk_59b8 != 0) {
        if (mUnk_59b8 != 0) {
            mUnk_59b8->vfunc_04();
        }
        mUnk_59b8 = 0;
    }
    if (mUnk_59b4 != 0) {
        func_020b20b0(mUnk_59b4);
        mUnk_59b4 = 0;
    }
}

void UnkStruct_0208b4d8::func_0208abc8(s32 a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;

    if (mUnk_59b4 == 0) {
        func_020b5124(&g);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_020eb690);
        mUnk_59b4 = func_020b20e8(func_02089abc_inline2(&f, 1));
        func_020b44a0(&f, mUnk_59b4, 0);
        DC_FlushRange(mUnk_59b4, func_020b4554(&f));
        func_020b5148(&g, mUnk_59b4, func_020b4554(&f));
        p = func_020b4fb0(&g, data_020ead1c);
        mUnk_59b8 = new Unk020295fc(0x1020);
        func_0202a088(mUnk_59b8, (s32) p, 1, 1);
        func_0202a148(mUnk_59b8, 0);
        func_02029ee4(mUnk_59b8, 1);
        func_02029f5c(mUnk_59b8, 0);
        func_02029f10(mUnk_59b8, 188, a * 16 + 40);
        mUnk_59bc = 1;
        if (func_02089abc_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
}
