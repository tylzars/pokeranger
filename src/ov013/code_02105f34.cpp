#include "ov013/code_02105f34.h"
#include "ov013/code_02100398.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02006fb8.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "code_020c6fb0.h"
#include "registers.h"
#include "ov013/code_020fa3a0_ov013.h"

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static inline u32 func_ov013_02106090_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

UnkStruct_0210600c::UnkStruct_0210600c(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2bc = 0;
    mUnk_2c0 = 0;
    mUnk_2c4 = 0;
    mUnk_2c5 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, data_ov013_02108130);
        mUnk_2b0 = func_020b20e8(func_ov013_02106090_inline(&f, 1));
        func_020b44a0(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, func_020b4554(&f));
        func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107074[i]);
        }
    } else {
        func_020b45b8(&f, data_ov013_02108148);
        mUnk_2b0 = func_020b20e8(func_ov013_02106090_inline(&f, 1));
        func_020b44a0(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, func_020b4554(&f));
        func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_0210706c[i]);
        }
    }
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
    func_ov013_02105f08(mUnk_2c4);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_0210600c::~UnkStruct_0210600c() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

void UnkStruct_0210600c::func_ov013_02105f6c() {
    if (mUnk_2c5 != 0) {
        Vec3 v = *(Vec3 *) vfunc_08();
        if (v.y != mUnk_2bc) {
            if (mUnk_2c0 != 0xc0) {
                mUnk_2c0 += 16;
                if (mUnk_2c0 > 0xc0) {
                    mUnk_2c0 = 0xc0;
                }
            }
            if (v.y > mUnk_2bc) {
                v.y -= mUnk_2c0;
                if (v.y <= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            } else if (v.y < mUnk_2bc) {
                v.y += mUnk_2c0;
                if (v.y >= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            }
        }
        func_0200702c(this, &v);
    }
    func_01ff8b04(this);
}

void UnkStruct_0210600c::func_ov013_02105f34() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    vfunc_0c();
}
