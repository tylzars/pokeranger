#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020964f8.h"
#include "main/code_020965c8.h"
#include "main/code_020901d4.h"
#include "main/code_0209026c.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "file_archive_access_7.h"
#include "main/code_0207890c.h"
#include "main/code_02079d88.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_02090068.h"
#include "main/code_02090248.h"
#include "main/code_02003260.h"
#include "main/code_020b44a0.h"
#include "code_020c4954.h"

#pragma thumb on

static inline s32 func_0207932c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207932c_inline2() {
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
            if (func_0207932c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

// non-matching: frame: the halfword fields at +4 and +6 of the copy are spilled to +0x10 and +0x14 instead of +0x20 and
// +0x24; the slots of the two inlined loads are at +0x18 to +0x24 instead of +0x10 to +0x1c; 22 words differ, no
// instruction differs
void UnkStruct_0207e554::func_0207932c(s32 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    u16 t = 125;
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    u32 b = v.mUnk_02;
    Unk020f4fd0 *g;
    u16 *p;
    void *w;
    s32 x;
    s32 y;
    if (mUnk_81a5 != 0) {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            x = func_0209026c(
                0, r, b == 0xd5 ? func_02097fc4(data_020f474c, b, mUnk_81ac) : func_02097fc4(data_020f474c, b, 0), 0);
        }
        func_02090248(x, r, 0xd4002d, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40077);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else {
            s32 c = v.mUnk_04;
            y = func_02090248(func_020900d4(0, r, c / 100, 0), r, 0xd40089, 0);
            func_02090248(func_020901d4(y, r, c % 100, 2, 1, 0), r, 0xd4008a, 1);
        }
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40078);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            s32 d = v.mUnk_06;
            y = func_02090248(func_020900d4(0, r, d / 10, 0), r, 0xd4006d, 0);
            x = func_020901d4(y, r, d % 10, 1, 1, 0);
        }
        func_02090248(x, r, 0xd4006f, 1);
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40074);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 40;
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
            func_020965c8(&mUnk_3f90, r);
        } else {
            u8 q = v.mUnk_09;
            u8 o = v.mUnk_08;
            if (o == q) {
                func_02090248(0, r, data_020e94d0[o], 1);
                func_020965c8(&mUnk_3f90, r);
            } else {
                mUnk_3f90.mUnk_00 &= ~2;
                x = func_02090248(0, r, data_020e94d0[o], 0);
                x = func_02090248(x, r, 0xd40072, 0);
                func_02090248(x, r, data_020e94d0[q], 1);
                func_020965c8(&mUnk_3f90, r);
                mUnk_3f90.mUnk_00 &= ~2;
            }
        }
        func_02096608(&mUnk_3f90, 2, 3, 1);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    } else {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        x = func_02090248(0, r, 0xd40073, 0);
        x = func_02090248(x, r, 0xd4007e, 0);
        func_020901d4(x, r, a, 3, 1, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40079);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 75;
        if (func_02079fbc(a) == 0) {
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else {
            p = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_02]);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40075);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else if (data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40056);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40076);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else if (v.mUnk_00 != 0) {
            func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c], 1);
        } else {
            func_0209026c(0, r, data_020e8548, 1);
        }
        mUnk_3f90.mUnk_0b = 75;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    }
    func_02096610(&mUnk_3f90, 10, 2, &mUnk_0050);
    func_02096524(&mUnk_3f90);
    if (func_0207a018(a) != 0 || func_02079fbc(a) != 0) {
        if (b == 0xd5) {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, mUnk_81ac));
        } else {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, 0));
        }
    } else {
        func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, t << 5, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, mUnk_7150.mUnk_10, 3, 0, 1);
    mUnk_3f90.mUnk_0b = 80;
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    if (func_02079fbc(a) == 0) {
        p = func_02097f74(data_020f474c, 22, 0xd40070);
    } else {
        p = func_02097f74(data_020f474c, 20, b);
    }
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}

#pragma thumb off
