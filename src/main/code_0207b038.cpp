#include "main/code_0207b038.h"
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
#include "main/code_020b6714.h"
#include "main/code_0202a140.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "file_archive_access_7.h"
#include "main/code_02029ee4.h"
#include "main/code_02079d88.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_02090248.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0207b038_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207b038_inline2() {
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
            if (func_0207b038_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_0207b038() {
    u16 *r;
    u16 *p;
    u16 h;
    u32 q;
    Unk020f4fd0 *g;
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02096610(&mUnk_3f90, 12, 2, &mUnk_11d0);
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    r = (u16 *) func_020b20e8(200);
    switch (mUnk_8178) {
        case 1:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(0, r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 12:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(func_02090248(0, r, 0xd40060, 0), r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 2:
        case 13:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40033, 0), r, 0xd40071, 0), r,
                          data_020e9338[mUnk_817c - 1], 1);
            break;
        case 3:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40034, 0), r, 0xd40071, 0), r,
                          data_020e94d0[mUnk_817c - 10], 1);
            break;
        case 6:
            func_02090248(0, r, data_020e9560[mUnk_817c - 10], 1);
            break;
        case 7:
        case 15:
            func_02090248(func_02090248(0, r, 0xd40038, 0), r, 0xd40071, 1);
            func_02029f10(mUnk_7100[0], 220, 4);
            func_0202a148(mUnk_7100[0], mUnk_817c - 28);
            break;
        case 8:
        case 16:
            switch (mUnk_817c) {
                case 49:
                    func_02090248(0, r, 0xd40063, 1);
                    break;
                case 50:
                    func_02090248(0, r, 0xd40064, 1);
                    break;
            }
            break;
        case 9:
        case 17:
            switch (mUnk_817c) {
                case 51:
                    func_02090248(0, r, 0xd40066, 1);
                    break;
                case 52:
                    func_02090248(0, r, 0xd40067, 1);
                    break;
            }
            break;
        case 10:
            func_02090248(0, r, 0xd40037, 1);
            break;
    }
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x260;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);
    if ((u32) mUnk_8188 <= 1) {
        p = func_02097f74(data_020f474c, 22, 0xd4007b);
    } else if (mUnk_8188 == 11) {
        p = func_02097f74(data_020f474c, 22, 0xd4007c);
    } else {
        p = func_02097f74(data_020f474c, 22, 0xd4007d);
    }
    func_02096610(&mUnk_3f90, 28, 2, (u32 *) ((u8 *) &mUnk_11d0 + 0x300));
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x560;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);

    func_020b20b0(r);
}

#pragma thumb off
