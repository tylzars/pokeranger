#include "main/code_0208acc4.h"
#include "main/code_02062700.h"
#include "main/code_020203f8.h"
#include "main/code_02089a2c.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_0202a074.h"
#include "main/code_0202a140.h"
#include "main/code_02029e84.h"
#include "main/code_0202c408.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_02098a3c.h"
#include "main/code_0208cc4c.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e8bc.h"
#include "main/code_02065c30.h"
#include "main/code_02001af4.h"
#include "main/code_0201c21c.h"
#include "main/code_0204fef8.h"
#include "main/code_02007bc4.h"
#include "main/code_020179d8.h"
#include "main/code_02016f20.h"
#include "main/code_020194b0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_020901d4.h"
#include "main/code_02090248.h"
#include "main/code_0208c954.h"
#include "file_archive_access_7.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_020707e8.h"
#include "main/code_020147d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0201dba4.h"
#include "main/code_0207018c.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020756c4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"
#include "main/code_02017b34.h"
#include "main/code_020701e4.h"
#include "main/code_0208eb20.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "code_020cbe2c.h"

#pragma thumb on

static inline s32 func_0208acc4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0208acc4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

s32 UnkStruct_0208b4d8::func_v29(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    s32 i;
    s32 a0;
    s32 a1;
    u16 *buf;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *q;
    const u8 *u;
    s32 v;
    u32 n;
    u32 k;
    u32 z;
    u32 q2;
    s32 j;
    s32 p;
    s32 m;
    FSFile f;

    a0 = mUnk_59a8;
    a1 = mUnk_59ac;
    s = 71;
    t = 0;
    mUnk_59a8 = func_0208cb8c(this);
    mUnk_59ac = func_0208cb18(this);
    if (mUnk_59ac != a1) {
        func_0208abc8(mUnk_59ac - 1);
    }
    if (mUnk_59a8 == a0 && mUnk_59ac == a1 && b == 0) {
        return 0;
    }
    func_0208c9d4(this, 0);
    if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
    } else {
        a1 = 0;
    }
    if (a1 == func_020194f4(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
        func_0208c9d4(this, 1);
    }
    for (i = 0; i < mUnk_59ac; i++) {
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
                if (func_0208acc4_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            }
            g->mUnk_00 = q;
        }
        func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
        ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
        func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
        func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
        if (i < mUnk_59a8) {
            m = mUnk_0040;
            if (m == func_020179d8(data_020f18ac->mUnk_60dc)) {
                func_0208c9d4(this, 1);
            }
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            p = func_0208cc4c(this, data_020f398c->mUnk_00[a1].mUnk_00->mUnk_2c->mUnk_08);
            if (p != ~0) {
                for (j = 0; j < 3; j++) {
                    if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
                    } else {
                        a1 = 0;
                    }
                    if (j < (s32) func_0202c408(data_020f398c, a1)) {
                        func_0202a148(mUnk_5860[j + i * 3], p);
                        func_02029f5c(mUnk_5860[j + i * 3], 0);
                    } else {
                        func_02029f5c(mUnk_5860[j + i * 3], 1);
                    }
                }
            } else {
                for (j = 0; j < 3; j++) {
                    func_02029f5c(mUnk_5860[j + i * 3], 1);
                }
            }
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            w = func_02098000(data_020f474c, data_020f398c->mUnk_00[a1].mUnk_00->mUnk_22, 0);
            func_0208c9d4(this, 1);
        } else {
            for (j = 0; j < 3; j++) {
                func_02029f5c(mUnk_5860[j + i * 3], 1);
            }
            w = data_020e8548;
        }
        if ((i & 1) != 0) {
            func_02096608((Unk02096248 *) &mUnk_2f84, 1, 9, 7);
        } else {
            func_02096608((Unk02096248 *) &mUnk_2f84, 1, 10, 8);
        }
        func_02096524((Unk02096248 *) &mUnk_2f84);
        func_020965c8((Unk02096248 *) &mUnk_2f84, w);
        DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
        z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
        q2 = func_0201cf50((Unk0201cf50 *) func_0202b680(OFFSET_PTR(Unk0202b680, this, 0x5808))) + (s << 5);
        func_020b6674(data_020f5008, 112, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
        s += 30;
        t += 30;
    }
    return r;
}

void UnkStruct_0208b4d8::func_v28() {
    u16 *buf;
    s32 v;
    s32 v2;
    UnkStruct_0208802cC *rec;
    u16 *w;
    u16 *x;
    Unk020f4fd0 *g2;
    Unk020f4fd0 *g;
    u32 z;
    u32 q2;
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
    s32 y;
    FSFile f;
    FSFile f2;

    buf = (u16 *) func_020b20e8(200);
    rec = (UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + *(s32 *) ((u8 *) this + 0x14);
    w = func_02097f74(data_020f474c, 5, rec->mUnk_04);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) &mUnk_2f84, 14, 2, p);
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
            if (func_0208acc4_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = q;
    }
    func_02096468((Unk02096248 *) &mUnk_2f84, g->mUnk_00);
    func_02096608((Unk02096248 *) &mUnk_2f84, 2, 3, 1);
    ((Unk02096248 *) &mUnk_2f84)->mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    func_02096594((Unk02096248 *) &mUnk_2f84, w);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680(&mUnk_57e0)) + 0x180;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    func_02096610((Unk02096248 *) &mUnk_2f84, 14, 2, (u32 *) ((u8 *) ((u32 *) ((u8 *) this + 0x44)) + 0x380));
    func_020965f8((Unk02096248 *) &mUnk_2f84, 0, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    w = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8((Unk02096248 *) &mUnk_2f84, w);
    func_02090248(
        func_020901d4(func_02090248(func_0208cc18(this, 0, buf), buf, 0xd40015, 0), buf, func_0208cb18(this), 1, 0, 0),
        buf, 0xd40016, 1);
    ((Unk02096248 *) &mUnk_2f84)->mUnk_0b = 80;
    func_020965c8((Unk02096248 *) &mUnk_2f84, buf);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680(&mUnk_57e0)) + 0x500;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    p = (u32 *) ((u8 *) this + 0x44);
    func_02096610((Unk02096248 *) &mUnk_2f84, 28, 4, (u32 *) ((u8 *) p + 0x700));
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
            if (func_0208acc4_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = q1;
    }
    func_02096468((Unk02096248 *) &mUnk_2f84, g2->mUnk_00);
    y = *OFFSET_PTR(u16, rec, 6);
    if ((y & 0xffff) == 13 && func_0201c21c(data_020f18b8, 0x100001) == 1) {
        y = 14;
    }
    x = func_02097f74(data_020f474c, 6, y);
    func_020965f8((Unk02096248 *) &mUnk_2f84, 2, 0);
    func_020965e8((Unk02096248 *) &mUnk_2f84, 0, 3);
    func_02096524((Unk02096248 *) &mUnk_2f84);
    func_020965c8((Unk02096248 *) &mUnk_2f84, x);
    DC_FlushRange(((Unk02096248 *) &mUnk_2f84)->mUnk_04, ((Unk02096248 *) &mUnk_2f84)->mUnk_08);
    z = ((Unk02096248 *) &mUnk_2f84)->mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680(&mUnk_57e0)) + 0x880;
    func_020b6674(data_020f5008, 111, (s32) ((Unk02096248 *) &mUnk_2f84)->mUnk_04, q2, z);
    func_020b20b0(buf);
}

void UnkStruct_0208b4d8::func_v26() {
    if (mUnk_59bc != 0) {
        if (func_0202a074(mUnk_59b8) != 0) {
            func_0208ab90();
            mUnk_59bc = 0;
        }
    }
}

UnkStruct_0208b4d8::~UnkStruct_0208b4d8() {
    func_0208ab90();
}

UnkStruct_0208b4d8::UnkStruct_0208b4d8(s32 *a) : UnkStruct_0208bf1c(a), mUnk_59b4(0), mUnk_59b8(0), mUnk_59bc(0) {
    mUnk_59a8 = func_0208cb8c(this);
    mUnk_59ac = func_0208cb18(this);
    func_02070798(data_020f4724, 1);
    func_020707e8((Unk020707e8 *) data_020f4724);
}

void UnkStruct_0208bf1c::func_v10(s32 a) {
    if (a == 29) {
        func_020707c8(data_020f4724);
        func_0208eb20(
            OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c),
            ((UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + *(s32 *) ((u8 *) this + 0x14))
                ->mUnk_1c);
        mUnk_59b0 = 2;
        mUnk_599c = -1;
    } else if (a == 15) {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, 128, 96, 30, 0);
        mUnk_59b0 = 0;
        mUnk_599c = -1;
    } else {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, 128, 96, 0, 0);
        mUnk_59b0 = 0;
        mUnk_599c = -1;
    }
}

s32 func_0208b610(UnkStruct_0208bf1c *a, s32 b, s32 c) {
    if (func_0208e8bc(OFFSET_PTR(UnkStruct_0208eebc, a, 0x592c)) != 0) {
        s32 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = a->func_v9(b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && a->mUnk_5998 == 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                return 14;
            }
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                return 15;
            }
        }
    }
    return 0;
}

s32 UnkStruct_0208bf1c::func_v9(s32 a, s32 b) {
    u8 r;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, this, 0x592c), a, b);
        if (r != 0) {
            return r;
        }
    }
    if (data_020e50e0 == 1 && mUnk_5998 == 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
            return 32;
        }
    }
    return -1;
}

void func_0208b708(UnkStruct_0208bf1c *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    u32 i;

    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, data_020eb6a4);
    a->mUnk_585c = func_020b20e8(func_0208acc4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_585c, 0);
    DC_FlushRange(a->mUnk_585c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_585c, func_020b4554(&f));
    p = func_020b4f84(&g, 0);
    a->mUnk_58b4[0] = new Unk020295fc(32);
    func_0202a088(a->mUnk_58b4[0], (s32) p, 2, 1);
    func_02029f10(a->mUnk_58b4[0], 62, 88);
    func_0202a148(a->mUnk_58b4[0], 5);
    for (i = 1; i < 30; i++) {
        a->mUnk_58b4[i] = new Unk020295fc(*a->mUnk_58b4[0]);
        func_02029ee4(a->mUnk_58b4[i], 2);
    }
    if (func_0208acc4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0208b800(UnkStruct_0208bf1c *a) {
    Unk020b4f84 g;
    FSFile f;
    u8 *p;
    s32 i;
    s32 j;

    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, data_020eb218);
    a->mUnk_5858 = func_020b20e8(func_0208acc4_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_5858, 0);
    DC_FlushRange(a->mUnk_5858, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_5858, func_020b4554(&f));
    p = func_020b4f84(&g, 0);
    a->mUnk_5860[0] = new Unk020295fc(32);
    func_0202a088(a->mUnk_5860[0], (s32) p, 4, 1);
    func_02029f5c(a->mUnk_5860[0], 1);
    for (i = 1; i < 21; i++) {
        a->mUnk_5860[i] = new Unk020295fc(*a->mUnk_5860[0]);
        func_02029f5c(a->mUnk_5860[i], 1);
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 3; j++) {
            func_02029f10(a->mUnk_5860[i * 3 + j], j * 16 + 192, i * 16 + 32);
        }
    }
    if (func_0208acc4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

// non-matching: size, frame: the argument is kept in r7 where it is stored at sp+0 and reloaded before each use; the
// index of the loop over the 8-byte entries is at sp+0x24 where it is in r6, and r6 holds the member slot address
// where r7 does; 4 bytes larger
void func_0208b920(UnkStruct_0208bf1c *a) {
    struct {
        s32 mUnk_00;
        s16 mUnk_04;
        s16 mUnk_06;
    } t[74];
    Vec3 u;
    Vec3 *v1;
    Unk02040018E *o;
    UnkStruct_020346f0 *l;
    UnkStruct_02007bc4 *c;
    s32 v2;
    s32 v3;
    s32 n;
    s32 i;
    s32 k;
    s32 r;
    s32 e;
    s32 m;
    s32 d;
    s32 x;
    s32 y;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;

    Vec3 v = *func_02017b34(data_020f18ac->mUnk_60dc)->vfunc_130();
    v2 = ((u32) v.x << 7) >> 16;
    v3 = ((u32) v.z << 7) >> 16;
    func_020b66c8(data_020f5008, 129, (u16) ((v2 >> 2) & 255), (u16) ((v3 >> 2) & 255));
    if (a->mUnk_585c != 0) {
        func_0202a148(a->mUnk_58b4[0],
                      ((0x388c - func_02017b34(data_020f18ac->mUnk_60dc)->vfunc_138()) / 0xc91 & 7) + 5);
        func_02029f5c(a->mUnk_58b4[0], func_02003e48((Unk02003260A *) func_02017b34(data_020f18ac->mUnk_60dc)) == 0);
        n = 0;
        o = *(Unk02040018E **) ((u8 *) func_02017b34(data_020f18ac->mUnk_60dc) + 0x2f8);
        m = *OFFSET_PTR(s32, o, 0x364);
        for (i = 1; i < m; i++) {
            if (func_020502bc(o, i) != 0) {
                u = func_0205032c(o, i);
                t[n].mUnk_00 = 3;
                t[n].mUnk_04 = u.x >> 9;
                t[n].mUnk_06 = u.z >> 9;
                n++;
            }
        }
        for (l = o->vfunc_10()->mUnk_00; l != 0; l = l->mUnk_490) {
            r = l->vfunc_54();
            if (r == 3) {
                t[n].mUnk_00 = 2;
            } else if (r == 5) {
                t[n].mUnk_00 = 4;
            } else if (r == 6) {
                t[n].mUnk_00 = 6;
            } else {
                continue;
            }
            v1 = l->vfunc_76();
            t[n].mUnk_04 = v1->x >> 9;
            t[n].mUnk_06 = v1->z >> 9;
            n++;
        }
        for (l = o->mUnk_19a0; l != 0; l = l->mUnk_488) {
            r = l->vfunc_54();
            if (r == 3) {
                t[n].mUnk_00 = 2;
            } else if (r == 5) {
                t[n].mUnk_00 = 4;
            } else if (r == 6) {
                t[n].mUnk_00 = 6;
            } else {
                continue;
            }
            v1 = l->vfunc_76();
            t[n].mUnk_04 = v1->x >> 9;
            t[n].mUnk_06 = v1->z >> 9;
            n++;
        }
        k = 1;
        x0 = v2 - 256;
        x1 = v2 + 256;
        y0 = v3 - 256;
        y1 = v3 + 256;
        for (i = 0; i < n; i++) {
            y = t[i].mUnk_06;
            x = t[i].mUnk_04;
            if (x > x0 && x < x1 && y > y0 && y < y1) {
                func_02029f10(a->mUnk_58b4[k], (s16) (((x - v2) >> 2) + 62), (s16) (((y - v3) >> 2) + 88));
                d = 0;
                switch (t[i].mUnk_00) {
                    case 1:
                        d = 1;
                        break;
                    case 3:
                        d = 2;
                        break;
                    case 4:
                        d = 3;
                        break;
                    case 5:
                        d = 4;
                        break;
                    case 6:
                        d = 1;
                        break;
                }
                if (d != func_0202a140(a->mUnk_58b4[k])) {
                    func_02029e84(a->mUnk_58b4[k]);
                    func_0202a148(a->mUnk_58b4[k], d);
                }
                k++;
            }
        }
        for (; k < 30; k++) {
            func_02029f10(a->mUnk_58b4[k], -32, -32);
        }
    }
}

s32 UnkStruct_0208bf1c::func_v5() {
    return func_02020430(this);
}

void UnkStruct_0208bf1c::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
    func_v27();
}

s32 UnkStruct_0208bf1c::func_v2() {
    s32 r;
    func_0208ea0c((UnkStruct_0208eebc *) pad_592c);
    if (mUnk_59b1 != 0) {
        func_v29(1);
        func_v28();
        mUnk_59b1 = 0;
    } else {
        func_0208b920(this);
        if (func_v29(0) != 0) {
            func_v28();
        }
        func_v26();
        switch (mUnk_59b0) {
            case 0:
                r = func_0208b610(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (r) {
                    case 14:
                        mUnk_599c = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938((UnkStruct_0208eebc *) pad_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_599c = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938((UnkStruct_0208eebc *) pad_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                }
                break;
            case 1:
                if (func_0208e8e8((UnkStruct_0208eebc *) pad_592c) == 0) {
                    mUnk_59b0 = 2;
                    func_v10(29);
                    if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
                        UnkStruct_0209a610 *p = mUnk_59a4;
                        if (p != 0) {
                            p->~UnkStruct_0209a610();
                            func_020b20cc(p);
                        }
                    }
                }
                break;
            case 2:
                if (func_v18() != 0) {
                    r = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    if (r != -1) {
                        if (r == 32) {
                            mUnk_599c = 1;
                            OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(30);
                            func_0208e938((UnkStruct_0208eebc *) pad_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mUnk_59a0 = 1;
                            mUnk_59b0 = 5;
                        } else {
                            switch (r) {
                                case 28:
                                    mUnk_59a0 = 2;
                                    break;
                                case 29:
                                    mUnk_59a0 = 3;
                                    break;
                                case 30:
                                    mUnk_59a0 = 4;
                                    break;
                                case 31:
                                    mUnk_59a0 = 5;
                                    break;
                            }
                            OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                            func_0208e938((UnkStruct_0208eebc *) pad_592c, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mUnk_59b0 = 5;
                        }
                    }
                }
                break;
            case 5:
                if (func_0208e8e8((UnkStruct_0208eebc *) pad_592c) == 0) {
                    if (func_02062700(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4)) != 0) {
                        func_020707e8((Unk020707e8 *) data_020f4724);
                    }
                    mUnk_599c = mUnk_59a0;
                    mUnk_59b0 = 0;
                }
                break;
            case 6:
                if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
                    UnkStruct_0209a610 *p = mUnk_59a4;
                    if (p != 0) {
                        p->~UnkStruct_0209a610();
                        func_020b20cc(p);
                    }
                }
                if (func_0208e8e8((UnkStruct_0208eebc *) pad_592c) == 0) {
                    if (func_02062700(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4)) != 0) {
                        func_020707e8((Unk020707e8 *) data_020f4724);
                    }
                }
                break;
        }
    }
    return 2;
}
