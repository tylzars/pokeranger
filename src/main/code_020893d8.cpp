#include "main/code_020893d8.h"
#include "main/code_02018fcc.h"
#include "main/code_0201950c.h"
#include "main/code_020878ac.h"
#include "sound_archive_load.h"
#include "file_archive_access_7.h"
#include "main/code_0202b680.h"
#include "main/code_020b6714.h"
#include "main/code_020147d4.h"
#include "main/code_0207208c.h"
#include "main/code_02089a2c.h"
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_02090068.h"
#include "main/code_020901d4.h"
#include "main/code_02090248.h"
#include "main/code_0209026c.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_02003260.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"

#pragma thumb on

static inline s32 func_020893d8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020893d8(MenuPlayerSub *a) {
    u16 *r6 = (u16 *) func_020b20e8(200);
    u32 d = data_020f18ac->mUnk_0010;
    u32 q = d / 10000;
    u32 m = d % 10000;
    u32 r4;
    u32 q2;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    FSFile f;
    u32 n;
    u32 l;
    s32 s;
    const char *u;
    u16 *t;
    u32 k;
    u32 z;
    u32 *p;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 24, 2, a->mUnk_0044);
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
            if (func_020893d8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468((Unk02096248 *) &a->mUnk_1e04, g->mUnk_00);
    func_02096608((Unk02096248 *) &a->mUnk_1e04, 1, 3, 2);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &a->mUnk_1e04, 30, 0);
    func_020965e8((Unk02096248 *) &a->mUnk_1e04, 0, 3);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd4001d);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020901d4(func_02090248(func_020901d4(0, r6, q, 4, 1, 0), r6, 0xd4001e, 0), r6, m, 4, 1, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x1600;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    u32 *p1 = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p1 + 0x180);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_020965f8((Unk02096248 *) &a->mUnk_1e04, 8, 0);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40023);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_0209026c(0, r6, (u16 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 1, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x1c00;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x2b0);
    a->mUnk_1e04.mUnk_00 &= ~2;
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd4001f);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    a->mUnk_1e04.mUnk_0b = 100;
    if (func_02018fcc((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0)) ==
        0x1000) {
        t = func_02097f74(data_020f474c, 22, 0xd40020);
        func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40021);
        func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    }
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x20c0;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x3e0);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40024);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020900d4(0, r6, *(u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c6), 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2580;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    k = func_02019754((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0));
    r4 = ((Unk020893d8B *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0))->mUnk_9d4;
    l = func_0201979c((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0));
    if (l != 0) {
        if (r4 >= k) {
            r4 -= k;
        } else {
            r4 = 0;
        }
        if (l >= k) {
            l -= k;
        } else {
            l = 0;
        }
        if (r4 > 99999999) {
            r4 = 99999999;
        }
        if (l > 99999) {
            l = 99999;
        }
    } else {
        r4 = 0;
    }
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x510);
    if ((s32) * (u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60c6) < 20) {
        func_020901d4(func_02090248(func_020901d4(0, r6, r4, 8, 0, 0), r6, 0xd40025, 0), r6, l, 5, 0, 1);
        t = r6;
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40001);
    }
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    a->mUnk_1e04.mUnk_0b = 60;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2a40;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    p = a->mUnk_0044;
    func_02096610((Unk02096248 *) &a->mUnk_1e04, 19, 2, p + 0x640);
    func_02096524((Unk02096248 *) &a->mUnk_1e04);
    t = func_02097f74(data_020f474c, 22, 0xd40026);
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, t);
    func_020901d4(0, r6, *(u16 *) (((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0) + 0x60d2), 3, 0, 1);
    a->mUnk_1e04.mUnk_0b = 100;
    func_020965c8((Unk02096248 *) &a->mUnk_1e04, r6);
    DC_FlushRange(a->mUnk_1e04.mUnk_04, a->mUnk_1e04.mUnk_08);
    z = a->mUnk_1e04.mUnk_08;
    q2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_3630)) + 0x2f00;
    func_020b6674(data_020f5008, 0x70, (s32) a->mUnk_1e04.mUnk_04, q2, z);
    func_020b20b0(r6);
}
