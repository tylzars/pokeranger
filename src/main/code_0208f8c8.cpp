#include "main/code_0208f8c8.h"
#include "main/code_0208fbf8.h"
#include "main/code_0208fbcc.h"
#include "main/code_02073eb8.h"
#include "main/code_02029ee4.h"
#include "main/code_0208fb60.h"
#include "main/code_02029d60.h"
#include "main/code_0208f674.h"
#include "main/code_0208f830.h"
#include "main/code_02029ab4.h"
#include "main/code_02029640.h"
#include "main/code_0202a088.h"
#include "main/code_020878ac.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

UnkStruct_0208fbf8::~UnkStruct_0208fbf8() {
    if (mUnk_0c90 != 0) {
        if (mUnk_0c90 != 0) {
            mUnk_0c90->vfunc_04();
        }
    }
    if (mUnk_0c94 != 0) {
        if (mUnk_0c94 != 0) {
            mUnk_0c94->vfunc_04();
        }
    }
}
#pragma thumb off

#pragma thumb on

void func_0208fbcc(UnkStruct_0208802cD *p, s32 q, s32 r) {
    func_02029f10(&p->mUnk_0c24, q, r);
    if (p->mUnk_c90 != 0) {
        func_02029f10(p->mUnk_c90, q, r);
    }
}
#pragma thumb off

#pragma thumb on

void UnkStruct_0208fbf8::func_0208fb60() {
    if (mUnk_0c94 != 0) {
        if (mUnk_0c94 != 0) {
            mUnk_0c94->vfunc_04();
        }
        mUnk_0c94 = 0;
    }
    func_02029de4(&mUnk_0c24);
    func_02029d60(&mUnk_0c24);
    if (mUnk_0c90 != 0) {
        func_02029de4(mUnk_0c90);
        func_02029d60(mUnk_0c90);
        if (mUnk_0c90 != 0) {
            mUnk_0c90->vfunc_04();
        }
        mUnk_0c90 = 0;
    }
    mUnk_0cc1 = 0;
}
#pragma thumb off

#pragma thumb on

static inline s32 func_0208f8c8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UnkStruct_0208fbf8::func_0208f8c8(s32 a, s32 b, s32 c, u8 d, u8 e) {
    u8 k;
    Unk020b4f84 g;
    FSFile f;
    s32 i;
    func_020b5124(&g);
    func_020cbe2c(&f);
    func_020b45b8(&f, *OFFSET_PTR(const char *, &data_020ea990, a * 24));
    func_020b44a0(&f, &mUnk_0004, 0);
    DC_FlushRange(&mUnk_0004, func_020b4554(&f));
    func_020b5148(&g, &mUnk_0004, func_020b4554(&f));
    mUnk_0000 = (Unk0208fbf8B *) func_020b4fb0(&g, data_020ead1c);
    func_0202a088(&mUnk_0c24, (s32) mUnk_0000, 1, 0);
    if ((mUnk_0cc4 & 0x20) != 0) {
        func_02029b74((Unk02029ab4 *) &mUnk_0c24, mUnk_0000->mUnk_08->mUnk_00, mUnk_0000->mUnk_08->mUnk_04);
    } else {
        func_02029be8((Unk02029ab4 *) &mUnk_0c24, mUnk_0000->mUnk_08->mUnk_00, mUnk_0000->mUnk_08->mUnk_04);
    }
    func_0202a148(&mUnk_0c24, 0);
    func_02029640(&mUnk_0c24);
    func_02029eb4(&mUnk_0c24);
    func_02029f3c(&mUnk_0c24, 0);
    k = e;
    func_02029ee4(&mUnk_0c24, k);
    func_02029f1c(&mUnk_0c24, 1);
    MIi_CpuCopy16(mUnk_0000->mUnk_0c->mUnk_00, &mUnk_0c04, 0x20);
    for (i = 0; i < 16; i++) {
        u16 w = mUnk_0c04[i];
        mUnk_0c04[i] = (((w & 0x7c00) >> 11) << 10) | (((w & 0x1f) >> 1) | (((w & 0x3e0) >> 6) << 5));
    }
    {
        Unk0208f8c8E v;
        mUnk_0cc0 = data_020ea9a5[a * 24];
        if (mUnk_0c90 == 0) {
            mUnk_0c90 = new Obj(mUnk_0c24);
        }
        func_02029640(mUnk_0c90);
        func_02029eb4(mUnk_0c90);
        func_02029ee4(mUnk_0c90, k);
        if (mUnk_0cc0 == 1) {
            func_02029f3c(mUnk_0c90, 0);
            func_0202a148(mUnk_0c90, 1);
        } else {
            func_0202a148(mUnk_0c90, 0);
            func_02029f3c(mUnk_0c90, 1);
            func_0208f848((Unk0208f830 *) this, 1);
        }
        if (c != 0) {
            if (mUnk_0c94 == 0) {
                mUnk_0c94 = new TouchShadowObj(mUnk_0c24);
            }
            func_0202a148(mUnk_0c94, data_020ea9a4[a * 24]);
            func_02029640(mUnk_0c94);
            func_02029eb4(mUnk_0c94);
            func_02029ee4(mUnk_0c94, k);
            if (data_020ea9a4[a * 24] == 0) {
                mUnk_0c94->mUnk_2d = b - mUnk_0c94->mUnk_24->mUnk_04->mUnk_00->mUnk_00_5;
            }
        }
        mUnk_0cc1 = 1;
        func_0208f674((Unk0208f674 *) this, d);
    }
    if (func_0208f8c8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
