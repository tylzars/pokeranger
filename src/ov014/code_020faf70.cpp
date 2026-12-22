#include "ov014/code_020faf70.h"
#include "ov014/code_020fbfe0.h"
#include "main/code_02073eb8.h"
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
    const char *u;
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
        r = (Unk02096248B *) ::operator new(12);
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
            func_020b45b8(&f, (const char *) s);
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

#pragma thumb on
s32 ModeDictionary::func_ov014_020faf70(s32 a, s32 b) {
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_9be8, a, b) != 0) {
            return 1;
        }
    } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0 || (func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
        return 1;
    }
    return 0;
}

s32 ModeDictionary::func_ov014_020fafd8(s32 a, s32 b) {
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

void ModeDictionary::func_ov014_020fb038(s32 a, u16 *b) {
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

void ModeDictionary::func_ov014_020fb1d8() {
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

void ModeDictionary::func_ov014_020fb344(u16 *a) {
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

void ModeDictionary::func_ov014_020fb494(u16 *a) {
    u16 *v1;
    s32 v2;
    s32 v3;
    s32 n;
    FSFile f;
    FSFile f2;
    Unk020fce18 *e;
    Unk020fce18 *e2;
    Unk020fce18 *h;
    Unk020fce18 *h2;
    s32 m;
    s32 m2;
    s32 s;
    s32 s2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    u32 n1;
    u32 n2;
    const char *u;
    const char *u2;
    Unk02096248B *r;
    Unk02096248B *r2;
    u32 *q;
    u32 *q2;
    v1 = (u16 *) func_020b20e8(40);
    v3 = 0;
    n = 0;
    v2 = 0;
    while (a[v3] != 0 && v2 < 9) {
        v1[n++] = a[v3++];
        if (n == 19 || a[v3] == 10 || a[v3] == 0) {
            v1[n] = 0;
            func_02096610(&mUnk_449c, 25, 2, &mUnk_9c);
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_ov014_020fce18;
                for (m = 0; m < 1; m++) {
                    h = &data_ov014_020fce18[m];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                r = (Unk02096248B *) ::operator new(12);
                if (r != 0) {
                    u8 d = e->mUnk_0d;
                    s = e->mUnk_08;
                    u = e->mUnk_04;
                    r->mUnk_08 = e->mUnk_0c;
                    r->mUnk_09 = d;
                    func_020b46d8(&f, u);
                    n1 = func_020b4554(&f);
                    r->mUnk_00 = (u8 *) func_020b20e8(n1);
                    func_020b44a0(&f, r->mUnk_00, 0);
                    DC_FlushRange(r->mUnk_00, n1);
                    func_020b45b8(&f, (const char *) s);
                    n1 = func_020b4554(&f);
                    r->mUnk_04 = (u8 *) func_020b20e8(n1);
                    func_020b44a0(&f, r->mUnk_04, 0);
                    DC_FlushRange(r->mUnk_04, n1);
                    if (((f.mStat & 0x10) != 0 ? 1 : 0) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = r;
            }
            func_02096468(&mUnk_449c, g->mUnk_00);
            if ((v2 & 1) != 0) {
                func_02096608(&mUnk_449c, 1, 4, 3);
            } else {
                func_02096608(&mUnk_449c, 1, 4, 2);
            }
            mUnk_449c.mUnk_00 &= ~2;
            func_020965f8(&mUnk_449c, 0, 2);
            func_020965e8(&mUnk_449c, 0, 3);
            func_02096524(&mUnk_449c);
            func_020965c8(&mUnk_449c, v1);
            DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
            q = mUnk_449c.mUnk_04;
            func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b10)) + v2 * 0x640,
                          mUnk_449c.mUnk_08);
            n = 0;
            v2++;
            if (a[v3] == 10) {
                v3++;
            }
        }
    }
    v1[0] = 0;
    for (; v2 < 9; v2++) {
        func_02096610(&mUnk_449c, 25, 2, &mUnk_9c);
        g2 = data_020f4fd0;
        if (g2->mUnk_00 == 0) {
            e2 = data_ov014_020fce18;
            for (m2 = 0; m2 < 1; m2++) {
                h2 = &data_ov014_020fce18[m2];
                if (h2->mUnk_00 == 0) {
                    e2 = h2;
                    break;
                }
            }
            r2 = (Unk02096248B *) ::operator new(12);
            if (r2 != 0) {
                u8 d2 = e2->mUnk_0d;
                s2 = e2->mUnk_08;
                u2 = e2->mUnk_04;
                r2->mUnk_08 = e2->mUnk_0c;
                r2->mUnk_09 = d2;
                func_020b46d8(&f2, u2);
                n2 = func_020b4554(&f2);
                r2->mUnk_00 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_00, 0);
                DC_FlushRange(r2->mUnk_00, n2);
                func_020b45b8(&f2, (const char *) s2);
                n2 = func_020b4554(&f2);
                r2->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_04, 0);
                DC_FlushRange(r2->mUnk_04, n2);
                if (((f2.mStat & 0x10) != 0 ? 1 : 0) != 0) {
                    FS_CloseFile(&f2);
                }
            }
            g2->mUnk_00 = r2;
        }
        func_02096468(&mUnk_449c, g2->mUnk_00);
        if ((v2 & 1) != 0) {
            func_02096608(&mUnk_449c, 1, 4, 3);
        } else {
            func_02096608(&mUnk_449c, 1, 4, 2);
        }
        mUnk_449c.mUnk_00 &= ~2;
        func_020965f8(&mUnk_449c, 0, 2);
        func_020965e8(&mUnk_449c, 0, 3);
        func_02096524(&mUnk_449c);
        func_020965c8(&mUnk_449c, v1);
        DC_FlushRange(mUnk_449c.mUnk_04, mUnk_449c.mUnk_08);
        q2 = mUnk_449c.mUnk_04;
        func_020c4a8c(q2, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_9b10)) + v2 * 0x640,
                      mUnk_449c.mUnk_08);
    }
    func_020b20b0(v1);
}

void ModeDictionary::func_ov014_020fb7fc() {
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

void ModeDictionary::func_ov014_020fb964() {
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
        mUnk_9bec = new Obj(32);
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
        mUnk_9bf0 = new Obj(96);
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

void ModeDictionary::func_ov014_020fbb28() {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 a;
    s32 b;
    CursorObjBase *p;
    Obj *q;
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
        p = (CursorObjBase *) ::operator new(0xa4);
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
            p = (CursorObjBase *) ::operator new(0xa4);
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
        mUnk_9bd0[0] = new Obj(0);
        func_0202a088(mUnk_9bd0[0], (s32) mUnk_9ba8, 1, 1);
        func_02029f10(mUnk_9bd0[0], b, 49);
        func_0202a148(mUnk_9bd0[0], 0);
        func_02029ee4(mUnk_9bd0[0], 2);
        func_02029f5c(mUnk_9bd0[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (mUnk_9bd0[i] == 0) {
            mUnk_9bd0[i] = new Obj(*mUnk_9bd0[0]);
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
        p = (CursorObjBase *) ::operator new(0xa4);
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
    mUnk_9bf4.func_v0();
    if (func_ov014_020fb038_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
