#include "ov013/code_02102fd0.h"
#include "ov013/code_02100398.h"
#include "ov013/code_020ff848.h"
#include "ov013/code_020ff10c.h"
#include "ov013/code_020fe7e4.h"
#include "ov013/code_020fd4c4.h"
#include "ov013/code_020feab8.h"
#include "ov013/code_020fd164.h"
#include "ov013/code_020fcb10.h"
#include "ov013/code_020fc504.h"
#include "ov013/code_020fbebc.h"
#include "ov013/code_020fb840.h"
#include "ov013/code_020faff0.h"
#include "ov015/code_02108400.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_02097f74.h"
#include "main/code_02074ad4.h"
#include "main/code_0206bfb4.h"
#include "main/code_0208e160.h"
#include "main/code_0208ea0c.h"
#include "main/code_02098a3c.h"
#include "main/code_0201dba4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_0201f150.h"
#include "main/code_020b494c.h"
#include "code_020cc1b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_02088c34.h"
#include "ov013/code_020fa440.h"
#include "main/code_02007bc4.h"
#include "main/code_0208ddd4.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_02085d20.h"
#include "ov013/code_021004f0.h"
#include "ov013/code_021019e4.h"
#include "ov013/code_02101a54.h"

static inline u32 func_ov013_02102fd0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov013_02102fd0(UnkStruct_021033d4 *a, u32 b) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_02108084);
    if (a->mUnk_b404 == 0) {
        a->mUnk_b404 = func_020b20e8(func_ov013_02102fd0_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_b404, 0);
    DC_FlushRange(a->mUnk_b404, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b404, func_020b4554(&f));
    a->mUnk_b534 = (Unk0202ba08B *) func_020b4fb0(&u, data_ov013_0210809c);
    a->mUnk_b534->mUnk_04->mUnk_04 = 0x600;
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_b444, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_b444, a->mUnk_7400);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_b444, 2, 0x4000, 0x40, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_b444, a->mUnk_b534, 2, 0, 0);
    func_ov013_021004f0(a, func_02097f74(data_020f474c, 17, 0x00d50000));
    a->func_ov013_02100398(func_02097f74(data_020f474c, 17, b));
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_021033d4::func_v119() {
    if (mUnk_00ac.func_v0() != 0) {
        if (mUnk_bc34 != 0) {
            func_ov013_02104b64(mUnk_bc34);
        }
        mUnk_b678.func_ov013_0210685c();
        mUnk_b688.func_ov013_02105e58();
        func_ov013_02105664(&mUnk_bc18);
        mUnk_00ac.func_v1();
    }
    if (mUnk_010c.func_v0() != 0) {
        func_0206bfcc(data_ov013_021083e4, 0x7fff);
        mUnk_010c.func_v1();
    }
}

UnkStruct_0201e8d0B *UnkStruct_021033d4::func_v118() {
    UnkStruct_0201e8d0B *r = 0;
    u16 c;
    u16 b;
    func_0206c054(data_ov013_021083e4);
    func_0206c018(data_ov013_021083e4);
    c = data_020f1878->mUnk_1c.mUnk_04;
    b = data_020f1878->mUnk_1c.mUnk_02;
    mUnk_b678.func_ov013_02106878(b, c);
    mUnk_b688.func_ov013_02105e70();
    func_0208ea0c(&mUnk_b540);
    func_ov013_020ff940(this);
    func_ov013_020ff89c(this);
    func_ov013_020ff848(this);
    if (mUnk_bc64 != 0) {
        func_ov015_02109060();
        if (func_ov015_02108c8c() != 0) {
            mUnk_bc64 = 0;
            mUnk_b618->func_ov013_02106eb8(0);
        }
    }
    if (mUnk_bd88 != 0xffff0000) {
        if (mUnk_bd84 != 0xffff0000) {
            func_v85(mUnk_bd8c);
            mUnk_bd84 = 0xffff0000;
        } else if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
            func_v84(mUnk_bd88, 0);
            mUnk_bd84 = mUnk_bd88;
            mUnk_bd88 = 0xffff0000;
        }
    }
    switch (mUnk_bd6c) {
        case 0:
            r = func_ov013_020ff10c(this, b, c);
            break;
        case 1:
            r = func_ov013_020feab8(this, b, c);
            break;
        case 2:
            r = func_ov013_020fe7e4(this, b, c);
            break;
        case 3:
            r = func_ov013_020fe45c(this, b, c);
            break;
        case 4:
            r = func_ov013_020fe158(this, b, c);
            break;
        case 5:
            r = func_ov013_020fdcec(this, b, c);
            break;
        case 6:
            r = func_ov013_020fdb10(this, b, c);
            break;
        case 7:
            r = func_ov013_020fd7b0(this, b, c);
            break;
        case 8:
            r = func_ov013_020fd61c(this, b, c);
            break;
        case 9:
            r = func_ov013_020fd4c4(this, b, c);
            break;
        case 10:
            r = func_ov013_020fd3dc(this, b, c);
            break;
        case 11:
            r = func_ov013_020fd164(this, b, c);
            break;
        case 12:
            r = func_ov013_020fcb10(this, b, c);
            break;
        case 13:
            r = func_ov013_020fc504(this, b, c);
            break;
        case 14:
            r = func_ov013_020fbebc(this, b, c);
            break;
        case 15:
            r = func_ov013_020fb840(this, b, c);
            break;
        case 16:
            r = func_ov013_020fb490(this, b, c);
            break;
        case 17:
            r = func_ov013_020fb2ac(this, b, c);
            break;
        case 18:
            r = func_ov013_020faff0(this, b, c);
            break;
    }
    func_ov013_02105680(&mUnk_bc18);
    return r;
}

inline UnkStruct_02104588::~UnkStruct_02104588() {}

UnkStruct_021033d4::~UnkStruct_021033d4() {
    Unk0208fc40 *p;
    Unk020295fc *q;
    Unk020519ccH *r;
    s32 i;
    if (func_02098a3c(data_020f4754, mUnk_627c) != 0) {
        delete mUnk_627c;
    }
    func_ov013_02101b18();
    func_ov013_02101adc();
    func_ov013_02101a98();
    func_ov013_02101a54();
    func_ov013_02101a1c();
    func_ov013_021019e4();
    if (mUnk_bd98 != 0) {
        func_020b20cc(mUnk_bd98);
    }
    if (mUnk_bc48 != 0) {
        func_020b20b0(mUnk_bc48);
    }
    if (mUnk_bc44 != 0) {
        func_020b20b0(mUnk_bc44);
    }
    if (mUnk_bc54 != 0) {
        func_020b20b0(mUnk_bc54);
    }
    if (mUnk_bc58 != 0) {
        func_020b20cc(mUnk_bc58);
    }
    if (mUnk_bc5c != 0) {
        func_020b20cc(mUnk_bc5c);
    }
    if (mUnk_bd30 != 0) {
        func_020b20b0(mUnk_bd30);
    }
    if (mUnk_bd58 != 0) {
        func_020b20b0(mUnk_bd58);
    }
    p = mUnk_b600;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            func_020b20cc(p);
        }
    }
    q = mUnk_b61c;
    if (q != 0) {
        if (q != 0) {
            q->vfunc_04();
        }
    }
    q = mUnk_b618;
    if (q != 0) {
        if (q != 0) {
            q->vfunc_04();
        }
    }
    q = mUnk_b620;
    if (q != 0) {
        if (q != 0) {
            q->vfunc_04();
        }
    }
    q = mUnk_b62c;
    if (q != 0) {
        if (q != 0) {
            q->vfunc_04();
        }
    }
    for (i = 0; i < 5; i++) {
        q = mUnk_b604[i];
        if (q != 0) {
            if (q != 0) {
                q->vfunc_04();
            }
        }
    }
    if (mUnk_b5b0 != 0) {
        delete mUnk_b5b0;
    }
    if (mUnk_b538 != 0) {
        func_020b20b0(mUnk_b538);
    }
    if (mUnk_b53c != 0) {
        func_020b20b0(mUnk_b53c);
    }
    if (mUnk_b5cc != 0) {
        func_020b20b0(mUnk_b5cc);
    }
    if (mUnk_b5c8 != 0) {
        func_020b20b0(mUnk_b5c8);
    }
    if (mUnk_b5bc != 0) {
        func_020b20b0(mUnk_b5bc);
    }
    if (mUnk_b5b8 != 0) {
        func_020b20b0(mUnk_b5b8);
    }
    if (mUnk_b5b4 != 0) {
        func_020b20b0(mUnk_b5b4);
    }
    if (mUnk_b400 != 0) {
        func_020b20b0(mUnk_b400);
    }
    if (mUnk_b404 != 0) {
        func_020b20b0(mUnk_b404);
    }
    if (mUnk_b408 != 0) {
        func_020b20b0(mUnk_b408);
    }
    if (mUnk_b40c != 0) {
        func_020b20b0(mUnk_b40c);
    }
    if (mUnk_b410 != 0) {
        func_020b20b0(mUnk_b410);
    }
    if (mUnk_b414 != 0) {
        func_020b20b0(mUnk_b414);
    }
    if (mUnk_b418 != 0) {
        func_020b20b0(mUnk_b418);
    }
    if (mUnk_bc30 != 0) {
        func_020b20cc(mUnk_bc30);
    }
    r = data_ov013_021083e4;
    if (r != 0) {
        delete r;
        data_ov013_021083e4 = 0;
    }
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
    func_020644b8(func_02064494());
    func_020b1074(1, 0);
    data_020f18c8->mUnk_14605 = 1;
    data_020f18c8->mUnk_14604 = 1;
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}
