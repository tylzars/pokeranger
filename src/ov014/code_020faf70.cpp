#include "ov014/code_020faf70.h"
#include "ov014/code_020fbfe0.h"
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
#include "main/code_020965c8.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208de18.h"
#include "main/code_0208e160.h"
#include "main/code_0208e140.h"
#include "main/code_02001af4.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_020b20b0.h"
#include "code_020c4954.h"
#include "code_020c5034.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "ov014/code_020fc080.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_020147d4.h"
#include "main/code_0208cca4.h"
#include "main/code_02001afc.h"

static inline s32 func_ov014_020fb038_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov014_020fb964_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_ov014_020fb038_inline() {
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020f4fd0 *g;
    Unk020fce18 *e;
    Unk020fce18 *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov014_020fce18;
        for (i = 0; i < 1; i++) {
            h = &data_ov014_020fce18[i];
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
            if (func_ov014_020fb038_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline void func_020fb494_inline(UnkStruct_020fc498 *p, u16 *a, s32 b) {
    Unk020f4fd0 *g;
    u32 *q;
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020fce18 *e;
    Unk020fce18 *h;
    s32 i;
    Unk02096248B *r;
    func_02096610(&p->mUnk_449c, 25, 2, &p->mUnk_9c);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov014_020fce18;
        for (i = 0; i < 1; i++) {
            h = &data_ov014_020fce18[i];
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
            if (((f.mStat & 0x10) != 0 ? 1 : 0) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&p->mUnk_449c, g->mUnk_00);
    if ((b & 1) != 0) {
        func_02096608(&p->mUnk_449c, 1, 4, 3);
    } else {
        func_02096608(&p->mUnk_449c, 1, 4, 2);
    }
    p->mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&p->mUnk_449c, 0, 2);
    func_020965e8(&p->mUnk_449c, 0, 3);
    func_02096524(&p->mUnk_449c);
    func_020965c8(&p->mUnk_449c, a);
    DC_FlushRange(p->mUnk_449c.mUnk_04, p->mUnk_449c.mUnk_08);
    q = p->mUnk_449c.mUnk_04;
    func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &p->mUnk_9b10)) + b * 0x640,
                  p->mUnk_449c.mUnk_08);
}

#pragma thumb on
s32 UnkStruct_020fc498::func_ov014_020faf70(s32 a, s32 b) {
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_9be8, a, b) != 0) {
            return 1;
        }
    } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0 || (func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020fc498::func_ov014_020fafd8(s32 a, s32 b) {
    s32 i;
    s32 r;
    r = -1;
    for (i = 0; i < 5; i++) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            if (func_0208fd3c(mUnk_9bb8[(mUnk_9c90 + i) % 6], a, b) != 0) {
                r = i;
            }
        }
    }
    return r;
}

void UnkStruct_020fc498::func_ov014_020fb038(s32 a, u16 *b) {
    Unk020f4fd0 *g;
    s32 x;
    s32 t;
    func_02096610(&mUnk_449c, 23, 2, &mUnk_221c[a * 0x170]);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    if ((a & 1) != 0) {
        func_02096608(&mUnk_449c, 1, 4, 3);
    } else {
        func_02096608(&mUnk_449c, 1, 4, 2);
    }
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 0, 2);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, b);
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    if (a != 0) {
        t = (a * 46 + 88) * 32;
        x = t + mUnk_9bb8[0]->mUnk_20->mUnk_00->mUnk_00;
    } else {
        x = mUnk_9bb8[0]->mUnk_20->mUnk_00->mUnk_00 + 0x580;
    }
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_449c.mUnk_04, x, mUnk_449c.mUnk_08);
}

void UnkStruct_020fc498::func_ov014_020fb1d8() {
    Unk020f4fd0 *g;
    func_02096610(&mUnk_449c, 4, 2, &mUnk_211c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 2, 3, 0);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 0, 2);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, func_02097f74(data_020f474c, 18, 0xd80002));
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_449c.mUnk_04,
                  mUnk_9be8->mUnk_20->mUnk_00->mUnk_00 + 0x400, mUnk_449c.mUnk_08);
}

void UnkStruct_020fc498::func_ov014_020fb344(u16 *a) {
    Unk020f4fd0 *g;
    u32 *q;
    func_02096610(&mUnk_449c, 23, 4, &mUnk_9c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 1, 2, 0);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 2, 3);
    func_020965e8(&mUnk_449c, 0, 3);
    func_02096524(&mUnk_449c);
    func_020965c8(&mUnk_449c, a);
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    q = mUnk_449c.mUnk_04;
    func_020c4af4(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b38)) + 0x40,
                  mUnk_449c.mUnk_08);
}

// non-matching: frame, regs, sched: this in r5 and the local set to 0 at +0x10 in r4 vs r4 and r6; locals at sp+12 and
// sp+8 vs sp+8 and sp+16; the result of the call at +0x94 in r6 vs r5; 78 words differ (first +0x4)
void UnkStruct_020fc498::func_ov014_020fb494(u16 *a) {
    u16 *v1;
    s32 v2;
    s32 v3;
    s32 n;
    v1 = (u16 *) func_020b20e8(40);
    v3 = 0;
    v2 = 0;
    n = 0;
    while (a[v3] != 0 && v2 < 9) {
        v1[n++] = a[v3++];
        if (n == 19 || a[v3] == 10 || a[v3] == 0) {
            v1[n] = 0;
            func_020fb494_inline(this, v1, v2);
            v2++;
            n = 0;
            if (a[v3] == 10) {
                v3++;
            }
        }
    }
    v1[0] = 0;
    for (; v2 < 9; v2++) {
        func_020fb494_inline(this, v1, v2);
    }
    func_020b20b0(v1);
}

void UnkStruct_020fc498::func_ov014_020fb7fc() {
    Unk020f4fd0 *g;
    u32 *q;
    func_02096610(&mUnk_449c, 15, 3, &mUnk_9c);
    g = func_ov014_020fb038_inline();
    func_02096468(&mUnk_449c, g->mUnk_00);
    func_02096608(&mUnk_449c, 1, 3, 2);
    mUnk_449c.mUnk_00 &= ~2;
    func_020965f8(&mUnk_449c, 2, 6);
    func_020965e8(&mUnk_449c, 0, 3);
    func_02096524(&mUnk_449c);
    func_02096594(&mUnk_449c, func_02097f74(data_020f474c, 18, 0xd80001));
    DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
    q = mUnk_449c.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9ae8)) + 0x4c0,
                  mUnk_449c.mUnk_08);
}

void UnkStruct_020fc498::func_ov014_020fb964() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_9b9c == 0) {
        func_020b45b8(&f, data_ov014_020fd17c);
        mUnk_9b9c = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b9c, 0);
        DC_FlushRange(mUnk_9b9c, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b9c, func_020b4554(&f));
        mUnk_9bb0 = func_020b4f84(&u, 0);
    }
    if (mUnk_9bec == 0) {
        mUnk_9bec = new Unk020295fc(32);
        func_0202a088(mUnk_9bec, (s32) mUnk_9bb0, 1, 1);
        func_02029f10(mUnk_9bec, 0x80, 0x60);
        func_0202a148(mUnk_9bec, 0);
        func_02029ee4(mUnk_9bec, 0);
        func_02029f5c(mUnk_9bec, 1);
    }
    if (mUnk_9ba0 == 0) {
        func_020b45b8(&f, data_ov014_020fd19c);
        mUnk_9ba0 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9ba0, 0);
        DC_FlushRange(mUnk_9ba0, func_020b4554(&f));
        func_020b5148(&u, mUnk_9ba0, func_020b4554(&f));
        mUnk_9bb4 = func_020b4fb0(&u, data_ov014_020fd1b4);
    }
    if (mUnk_9bf0 == 0) {
        mUnk_9bf0 = new Unk020295fc(96);
        func_0202a088(mUnk_9bf0, (s32) mUnk_9bb4, 1, 1);
        func_02029f10(mUnk_9bf0, 0x80, 0x60);
        func_0202a148(mUnk_9bf0, 0);
        func_02029ee4(mUnk_9bf0, 0);
        func_02029f5c(mUnk_9bf0, 1);
    }
    if (func_ov014_020fb038_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_020fc498::func_ov014_020fbb28() {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 a;
    s32 b;
    Unk0208fc40 *p;
    Unk020295fc *q;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (data_020f18ac->mUnk_0001 == 0) {
        a = 142;
        b = 22;
    } else {
        a = 115;
        b = 22;
    }
    if (mUnk_9b90 == 0) {
        func_020b45b8(&f, data_ov014_020fd1c4);
        mUnk_9b90 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b90, 0);
        DC_FlushRange(mUnk_9b90, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b90, func_020b4554(&f));
        mUnk_9ba4 = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9bb8[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_9bb8[0] = p;
        func_0208e074(mUnk_9bb8[0], (s32) mUnk_9ba4, 0, 0, 2, 1, 0);
        func_0208e140(mUnk_9bb8[0], a, 49);
        func_0208e160(mUnk_9bb8[0], 0);
        func_0208e114(mUnk_9bb8[0], 3, 1);
        func_0208fdb4(mUnk_9bb8[0], 1, -100, -16, 100, 16);
        mUnk_9bb8[0]->mUnk_69 = 1;
    }
    for (i = 1; i < 6; i++) {
        if (mUnk_9bb8[i] == 0) {
            p = (Unk0208fc40 *) func_020b2118(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_9bb8[0]);
                p->mUnk_80 = 0;
            }
            mUnk_9bb8[i] = p;
            func_0208e140(mUnk_9bb8[i], a, i * 30 + 49);
            func_0208e160(mUnk_9bb8[i], i);
            func_0208e114(mUnk_9bb8[i], 3, 1);
            func_0208fdb4(mUnk_9bb8[i], 1, -100, -16, 100, 16);
            mUnk_9bb8[i]->mUnk_69 = 1;
        }
    }
    if (mUnk_9b94 == 0) {
        func_020b45b8(&f, data_ov014_020fd1f4);
        mUnk_9b94 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b94, 0);
        DC_FlushRange(mUnk_9b94, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b94, func_020b4554(&f));
        mUnk_9ba8 = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9bd0[0] == 0) {
        mUnk_9bd0[0] = new Unk020295fc(0);
        func_0202a088(mUnk_9bd0[0], (s32) mUnk_9ba8, 1, 1);
        func_02029f10(mUnk_9bd0[0], b, 49);
        func_0202a148(mUnk_9bd0[0], 0);
        func_02029ee4(mUnk_9bd0[0], 2);
        func_02029f5c(mUnk_9bd0[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (mUnk_9bd0[i] == 0) {
            mUnk_9bd0[i] = new Unk020295fc(*mUnk_9bd0[0]);
            func_02029f10(mUnk_9bd0[i], b, i * 30 + 49);
        }
    }
    if (mUnk_9b98 == 0) {
        func_020b45b8(&f, data_ov014_020fd214);
        mUnk_9b98 = func_020b20e8(func_ov014_020fb964_inline(&f, 1));
        func_020b44a0(&f, mUnk_9b98, 0);
        DC_FlushRange(mUnk_9b98, func_020b4554(&f));
        func_020b5148(&u, mUnk_9b98, func_020b4554(&f));
        mUnk_9bac = func_020b4fb0(&u, data_ov014_020fd1e4);
    }
    if (mUnk_9be8 == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_9be8 = p;
        func_0208e074(mUnk_9be8, (s32) mUnk_9bac, 0, 2, 2, 1, 1);
        func_0208e140(mUnk_9be8, 215, 20);
        func_0208e160(mUnk_9be8, 0);
        func_0208e114(mUnk_9be8, 0, 1);
        func_0208fdb4(mUnk_9be8, 1, -40, -10, 40, 10);
        mUnk_9be8->mUnk_69 = 1;
    }
    func_ov014_020fb1d8();
    OFFSET_PTR(UnkStruct_0208d59c, this, 0x9bf4)->func_v0();
    if (func_ov014_020fb038_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
