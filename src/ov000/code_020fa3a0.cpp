#include "ov000/code_020fa3a0.h"
#include "main/code_02074ad4.h"
#include "main/code_020201f0.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_020295fc.h"
#include "main/code_0202a088.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_02001af4.h"
#include "main/code_020147d4.h"
#include "main/code_02099c90.h"
#include "main/code_02099cc0.h"
#include "main/code_02099ea4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "code_020c4954.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0209a3a8.h"
#include "ov000/code_020fb98c.h"
#include "main/code_02097160.h"
#include "main/code_02088c34.h"
#include "main/code_020756c4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"

static inline s32 func_020fa5ac_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fa5ac_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_020fa448_inline() {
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
        e = data_ov000_021010f4;
        for (i = 0; i < 1; i++) {
            h = &data_ov000_021010f4[i];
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
            if (func_020fa5ac_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void UnkStruct_020fb9a8::func_v5() {
    func_0202025c(this);
}

void UnkStruct_020fb9a8::func_v4() {
    func_020201f0(this, 10);
}

s32 UnkStruct_020fb9a8::func_v9(s32 a, s32 b) {
    if (func_0208e8bc(&mUnk_1860)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            s32 r = func_0208ea70(&mUnk_1860, a, b);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && mUnk_1860.mUnk_6c == 0) {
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

// non-matching: size, frame: the frame is 12 bytes where it is 20; the product of the second parameter with 12, the sum
// with it and the first of the two values at +0x34/+0x38 are kept in registers (r7, r4) instead of the stack slots at
// sp+12, sp+8 and sp+16; this is in r5 and the second parameter in r6 where they are r4 and r7; 24 bytes smaller
void UnkStruct_020fb9a8::func_ov000_020fac28(s32 a, s32 b) {
    Unk020fa3a0B *p = data_ov000_02101104[mUnk_700a];
    u16 c;
    u16 d;
    u16 e;
    UnkStruct_020fb98c **q;
    UnkStruct_020fb98c *r;
    s8 *t;
    s8 *u;
    s32 n;
    if (mUnk_7010 >= 0x57e40) {
        d = 99;
        e = 59;
    } else {
        c = mUnk_7010 / 60;
        d = c / 60;
        e = c % 60;
    }
    q = &mUnk_184c[a];
    r = *q;
    if (r != 0) {
        n = a * 12;
        t = &p->mUnk_03 + n;
        u = t;
        if (*t == 1) {
            r->mUnk_1c.mUnk_20 = (u32) &mUnk_7018;
            (*q)->mUnk_1c.mUnk_18 = d;
            (*q)->mUnk_1c.mUnk_1c = e;
            (*q)->mUnk_1c.mUnk_00 = 0;
            (*q)->mUnk_1c.mUnk_04 = 2;
            (*q)->mUnk_57 = 1;
            (*q)->mUnk_58 = 1;
        } else {
            r->mUnk_57 = 1;
            r->mUnk_58 = 0;
        }
        func_02099c90(mUnk_184c[a], 5, 0);
        mUnk_184c[a]->func_v0();
        func_02099e20(mUnk_184c[a], data_ov000_02101128[u[0]]);
        func_02098a58(data_020f4754, mUnk_184c[a]->mUnk_4e);
        if (b != 0) {
            func_0209a054(*q, 0);
        }
    }
}

void UnkStruct_020fb9a8::func_ov000_020fab38(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_17e8 == 0) {
        mUnk_17e8 = func_020b20e8(0x1400);
    }
    if (a == 0) {
        func_020b45b8(&f, data_ov000_02101530);
    } else {
        func_020b45b8(&f, data_ov000_0210154c);
    }
    func_020b44a0(&f, mUnk_17e8, 0);
    DC_FlushRange(mUnk_17e8, func_020b4554(&f));
    func_020b5148(&u, mUnk_17e8, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    p->mUnk_04->mUnk_04 = 0x60;
    func_0202b6f4((Unk0202ba08 *) &mUnk_17f0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_17f0, mUnk_07e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_17f0, 5, 0x8000, 0x60, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_17f0, p, 5, 0, 0);
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fb9a8::func_ov000_020faa54() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov000_02101508);
    if (mUnk_17ec == 0) {
        mUnk_17ec = func_020b20e8(func_020fa5ac_inline2(&f, 1));
    }
    func_020b44a0(&f, mUnk_17ec, 0);
    DC_FlushRange(mUnk_17ec, func_020b4554(&f));
    func_020b5148(&u, mUnk_17ec, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov000_02101520);
    func_0202b6f4((Unk0202ba08 *) &mUnk_1818, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1818, mUnk_0fe8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_1818, 7, 0x1000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1818, p, 7, 0, 0);
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fb9a8::func_ov000_020fa5ac() {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 k;
    u8 *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_700a == 3 || mUnk_700a == 1) {
        if (mUnk_700d != 0) {
            if (mUnk_6fb8 == 0) {
                func_020b45b8(&f, data_ov000_0210146c);
                mUnk_6fb8 = func_020b20e8(func_020fa5ac_inline2(&f, 1));
                func_020b44a0(&f, mUnk_6fb8, 0);
                DC_FlushRange(mUnk_6fb8, func_020b4554(&f));
                func_020b5148(&u, mUnk_6fb8, func_020b4554(&f));
                p = func_020b4fb0(&u, data_ov000_02101488);
                mUnk_6fcc[0] = new Unk020295fc(32);
                func_0202a088(mUnk_6fcc[0], (s32) p, 0, 1);
                func_0202a148(mUnk_6fcc[0], 0);
                func_02029ee4(mUnk_6fcc[0], 2);
                func_02029f10(mUnk_6fcc[0], 0x44, 0x2e);
                func_02029f5c(mUnk_6fcc[0], 1);
                for (i = 1; i < mUnk_700d; i++) {
                    mUnk_6fcc[i] = new Unk020295fc(*mUnk_6fcc[0]);
                    func_0202a148(mUnk_6fcc[i], i);
                    func_02029f10(mUnk_6fcc[i], i * 18 + 0x44, 0x2e);
                }
            }
        }
    }
    if (mUnk_700a <= 1) {
        if (mUnk_6fc4 == 0) {
            func_020b45b8(&f, data_ov000_02101498);
            mUnk_6fc4 = func_020b20e8(func_020fa5ac_inline2(&f, 1));
            func_020b44a0(&f, mUnk_6fc4, 0);
            DC_FlushRange(mUnk_6fc4, func_020b4554(&f));
            func_020b5148(&u, mUnk_6fc4, func_020b4554(&f));
            p = func_020b4f84(&u, 0);
            mUnk_6ffc = new Unk020295fc(32);
            func_0202a088(mUnk_6ffc, (s32) p, 1, 1);
            func_0202a148(mUnk_6ffc, 0);
            func_02029ee4(mUnk_6ffc, 2);
            if (mUnk_700a == 0) {
                func_02029f10(mUnk_6ffc, 0xe0, 0x30);
            } else if (mUnk_700a == 1) {
                func_02029f10(mUnk_6ffc, 0xe0, 0x70);
            }
            func_02029f5c(mUnk_6ffc, 1);
        }
        for (i = 0; i < 7; i++) {
            k = i + 0x1039;
            if (func_02015550(data_020f18ac, k) != 0 && func_02015500(data_020f18ac, k) != 0) {
                if (mUnk_6fc8 == 0) {
                    func_020b45b8(&f, data_ov000_021014b4);
                    mUnk_6fc8 = func_020b20e8(func_020fa5ac_inline2(&f, 1));
                    func_020b44a0(&f, mUnk_6fc8, 0);
                    DC_FlushRange(mUnk_6fc8, func_020b4554(&f));
                    func_020b5148(&u, mUnk_6fc8, func_020b4554(&f));
                    p = func_020b4f84(&u, 0);
                    mUnk_7000 = new Unk020295fc(32);
                    func_0202a088(mUnk_7000, (s32) p, 2, 1);
                    func_0202a148(mUnk_7000, 2);
                    func_02029ee4(mUnk_7000, 2);
                    if (mUnk_700a == 0) {
                        func_02029f10(mUnk_7000, 0xc0, 0x30);
                    } else if (mUnk_700a == 1) {
                        func_02029f10(mUnk_7000, 0xc0, 0x70);
                    }
                    func_02029f5c(mUnk_7000, 1);
                }
                break;
            }
        }
    }
    if (mUnk_6fbc == 0) {
        func_020b45b8(&f, data_ov000_021014d0);
        mUnk_6fbc = func_020b20e8(func_020fa5ac_inline2(&f, 1));
        func_020b44a0(&f, mUnk_6fbc, 0);
        DC_FlushRange(mUnk_6fbc, func_020b4554(&f));
        func_020b5148(&u, mUnk_6fbc, func_020b4554(&f));
        p = func_020b4fb0(&u, data_ov000_02101488);
        mUnk_6ff4 = new Unk020295fc(32);
        func_0202a088(mUnk_6ff4, (s32) p, 0, 1);
        func_0202a148(mUnk_6ff4, 0);
        func_02029ee4(mUnk_6ff4, 1);
        func_02029f5c(mUnk_6ff4, 1);
        func_02029f10(mUnk_6ff4, 0x80, 0x57);
    }
    if (mUnk_6fc0 == 0) {
        func_020b45b8(&f, data_ov000_021014e8);
        mUnk_6fc0 = func_020b20e8(func_020fa5ac_inline2(&f, 1));
        func_020b44a0(&f, mUnk_6fc0, 0);
        DC_FlushRange(mUnk_6fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_6fc0, func_020b4554(&f));
        p = func_020b4fb0(&u, data_ov000_02101488);
        mUnk_6ff8 = new Unk020295fc(32);
        func_0202a088(mUnk_6ff8, (s32) p, 0, 1);
        func_0202a148(mUnk_6ff8, 0);
        func_02029ee4(mUnk_6ff8, 1);
        func_02029f5c(mUnk_6ff8, 1);
        func_02029f10(mUnk_6ff8, 0x80, 0x90);
        func_02029eb4(mUnk_6ff8);
    }
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fb9a8::func_ov000_020fa448() {
    Unk020f4fd0 *g;
    u32 *q;
    func_02096610(&mUnk_07c4, 20, 3, &mUnk_0044);
    g = func_020fa448_inline();
    func_02096468(&mUnk_07c4, g->mUnk_00);
    func_02096608(&mUnk_07c4, 1, 2, 3);
    mUnk_07c4.mUnk_00 &= ~2;
    func_020965f8(&mUnk_07c4, 0, 3);
    func_020965e8(&mUnk_07c4, 0, 3);
    func_02096524(&mUnk_07c4);
    func_02096594(&mUnk_07c4, func_02097f74(data_020f474c, 22, 0xd40084));
    DC_FlushRange(mUnk_07c4.mUnk_04, mUnk_07c4.mUnk_08);
    q = mUnk_07c4.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_17f0)) + 0x60,
                  mUnk_07c4.mUnk_08);
}

void UnkStruct_020fb9a8::func_ov000_020fa414(s32 b) {
    s32 i;
    for (i = 0; i < mUnk_700d; i++) {
        if (mUnk_6fcc[i] != 0) {
            func_02029f5c(mUnk_6fcc[i], b);
        }
    }
}

void UnkStruct_020fb9a8::func_ov000_020fa3e4(s32 b) {
    if (mUnk_6ffc != 0) {
        func_02029f5c(mUnk_6ffc, b);
    }
    if (mUnk_7000 != 0) {
        func_02029f5c(mUnk_7000, b);
    }
}

void UnkStruct_020fb9a8::func_ov000_020fa3cc(s32 b) {
    if (mUnk_6ff4 != 0) {
        func_02029f5c(mUnk_6ff4, b);
    }
}

void UnkStruct_020fb9a8::func_ov000_020fa3b4(s32 b) {
    if (mUnk_6ff8 != 0) {
        func_02029f5c(mUnk_6ff8, b);
    }
}

s32 UnkStruct_020fb9a8::func_v7() {
    return mUnk_700b;
}

s32 UnkStruct_020fb9a8::func_v6() {
    return 30;
}

void UnkStruct_020fb9a8::func_v3() {}
