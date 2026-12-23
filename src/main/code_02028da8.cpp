#include "main/code_02028da8.h"
#include "main/code_02001afc.h"
#include "main/code_02003260.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02007010.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_020070c8.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_01ff8000.h"
#include "registers.h"
#include "main/code_0200a0d8.h"
#include "main/code_020b44a0.h"
#include "main/code_02047210.h"

#pragma thumb on

static inline s32 func_02028e28_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UnkStruct_0202914c::func_02029268() {
    if (mUnk_00 == 0) {
        mUnk_00 = AllocBillboard(data_020f1888);
    }
}

void UnkStruct_0202914c::func_0202924c() {
    if (mUnk_00 != 0) {
        FreeBillboard(data_020f1888, mUnk_00);
        mUnk_00 = 0;
    }
}

void UnkStruct_0202914c::func_02029228() {
    if (mUnk_00 != 0) {
        reg_G3_POLYGON_ATTR = 0x151e00c0;
        mUnk_00->vfunc_0c();
    }
}

void UnkStruct_0202914c::func_02029214(Vec3 *a) {
    if (mUnk_00 != 0) {
        SetBillboardPosition(mUnk_00, a);
    }
}

void UnkStruct_0202914c::func_02029200(Unk02007048B *a) {
    if (mUnk_00 != 0) {
        SetBillboardDataAndRestart(mUnk_00, a);
    }
}

void UnkStruct_0202914c::func_020291e0(s32 a) {
    if (mUnk_00 != 0) {
        func_020021e8(&mUnk_00->mUnk_2a0, (u32) mUnk_00->mUnk_30, a);
    }
}

s32 UnkStruct_0202914c::func_020291c0() {
    if (mUnk_00 != 0) {
        return func_020020d4(&mUnk_00->mUnk_2a0, mUnk_00->mUnk_30);
    }
    return 1;
}

void UnkStruct_0202914c::func_020291b4(s16 a) {
    if (mUnk_00 != 0) {
        mUnk_00->mUnk_80 = a;
    }
}

void UnkStruct_0202914c::func_020291a4(s32 a, s32 b, s32 c) {
    Billboard *p = mUnk_00;
    if (p != 0) {
        p->mUnk_70 = a;
        p->mUnk_74 = b;
        p->mUnk_78 = c;
    }
}

UnkStruct_0202914c::UnkStruct_0202914c() {
    mUnk_00 = 0;
}

UnkStruct_02028ee4::UnkStruct_02028ee4() {
    mUnk_2c = 0;
}

UnkStruct_02028ee4::~UnkStruct_02028ee4() {}

UnkStruct_0202914c::~UnkStruct_0202914c() {
    func_0202924c();
}

void UnkStruct_02028ee4::func_02029078() {
    if (mUnk_2c != 0) {
        if (mUnk_2a < 3) {
            mUnk_20 -= 0x100;
            mUnk_10.x += mUnk_1c;
            mUnk_10.y += mUnk_20;
            mUnk_10.z += mUnk_24;
            if (mUnk_10.y <= 0) {
                mUnk_10.y = 1;
                mUnk_20 = -(mUnk_20 >> 1);
                mUnk_2a++;
            }
        }
        if (mUnk_28 < 300) {
            Vec3 v = mUnk_10;
            s32 i;
            if (mUnk_2b > 9) {
                v.x += 0x1000;
            }
            for (i = 0; i < 3; i++) {
                mUnk_00[i].func_02029214(&v);
                if (mUnk_00[i].mUnk_00 != 0) {
                    AdvanceBillboardAnim(mUnk_00[i].mUnk_00);
                }
                if (i != 1 || mUnk_2b >= 10) {
                    v.x -= 0x2000;
                }
            }
            mUnk_28++;
        } else {
            func_02028ee4();
        }
    }
}

void UnkStruct_02028ee4::func_0202904c() {
    if (mUnk_2c != 0) {
        mUnk_00[2].func_02029228();
        if (mUnk_2b > 9) {
            mUnk_00[1].func_02029228();
        }
        mUnk_00[0].func_02029228();
    }
}

void UnkStruct_02028ee4::func_0202902c(Unk02007048B *a) {
    s32 i;
    mUnk_0c = a;
    for (i = 0; i < 3; i++) {
        mUnk_00[i].func_02029200(mUnk_0c);
    }
}

void UnkStruct_02028ee4::func_02028f20(Vec3 *a, s32 b) {
    s32 i;
    Unk020b2bfc *p = &data_020f44bc->mUnk_04;
    if (b > 99) {
        b = 99;
    }
    mUnk_28 = 0;
    mUnk_2a = 0;
    mUnk_2b = b;
    mUnk_10.x = a->x;
    mUnk_10.y = a->y;
    mUnk_10.z = a->z;
    mUnk_1c = func_020b2bd4(p, 0);
    mUnk_20 = func_020b2bd4(p, 0) + 0x1000;
    mUnk_24 = func_020b2bd4(p, 0);
    mUnk_00[0].func_020291e0(b % 10);
    mUnk_00[1].func_020291e0(b / 10);
    mUnk_00[2].func_020291e0(12);
    Vec3 v = mUnk_10;
    if (mUnk_2b > 9) {
        v.x += 0x1000;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_00[i].func_020291c0() == 0 && mUnk_00[i].mUnk_00 != 0) {
            AdvanceBillboardAnim(mUnk_00[i].mUnk_00);
        }
        mUnk_00[i].func_020291b4(-0x8000);
        mUnk_00[i].func_020291a4(-0x10000, -0x10000, -0x10000);
        mUnk_00[i].func_02029214(&v);
        if (i != 1 || mUnk_2b >= 10) {
            v.x -= 0x2000;
        }
    }
    mUnk_2c = 1;
}

void UnkStruct_02028ee4::func_02028f04() {
    s32 i;
    for (i = 0; i < 3; i++) {
        mUnk_00[i].func_02029268();
    }
}

void UnkStruct_02028ee4::func_02028ee4() {
    s32 i;
    for (i = 0; i < 3; i++) {
        mUnk_00[i].func_0202924c();
    }
    mUnk_2c = 0;
}

UnkStruct_02028da8::UnkStruct_02028da8() {
    DataFile u;
    CompressibleFile f;
    mUnk_c8 = 0;
    InitFile(&f);
    if (OpenCompressibleFile(&f, "timebonus.dat")) {
        mUnk_c0 = func_020b20e8(((GetFileDataSize(&f) >> 2) + 1) << 2);
        ReadFileData(&f, mUnk_c0, 0);
        DC_FlushRange(mUnk_c0, GetFileDataSize(&f));
        u32 n = GetFileDataSize(&f);
        void *q = mUnk_c0;
        ClearDataFile(&u);
        LoadDataFileData(&u, q, n);
        mUnk_c4 = (Unk02007048B *) GetDataFileEntry(&u, 0);
    }
    if (func_02028e28_inline(&f)) {
        FS_CloseFile(&f);
    }
}

UnkStruct_02028da8::~UnkStruct_02028da8() {
    func_020b20b0(mUnk_c0);
}

void UnkStruct_02028da8::func_02028da8(Vec3 *a, s32 b) {
    mUnk_00[mUnk_c8].func_02028f04();
    mUnk_00[mUnk_c8].func_0202902c(mUnk_c4);
    mUnk_00[mUnk_c8].func_02028f20(a, b);
    mUnk_c8 = mUnk_c8 + 1;
    if (mUnk_c8 >= 4) {
        mUnk_c8 = 0;
    }
}
