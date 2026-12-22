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
#include "main/code_0201cf50.h"
#include "file_archive_access_7.h"
#include "main/code_0202b680.h"
#include "main/code_0207890c.h"
#include "main/code_02079d88.h"
#include "main/code_02090c28.h"
#include "main/code_020701e4.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_02090248.h"
#include "main/code_02003260.h"
#include "main/code_020b44a0.h"
#include "code_020c4954.h"

#pragma thumb on

static inline s32 func_02078df0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02078df0_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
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
        r = (Unk02096248B *) ::operator new(12);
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
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02078df0_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_02078df0(u16 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    Unk020f4fd0 *g;
    u16 *t;
    void *w;
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1060, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, data_020e8548);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x13e0, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 13, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    t = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[v.mUnk_00].mUnk_04);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1760, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_020901d4(func_02090248(0, r, 0xd4007f, 0), r, mUnk_7150.mUnk_10, 2, 0, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096608(&mUnk_3f90, 2, 4, 1);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[v.mUnk_00].mUnk_1c);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}
