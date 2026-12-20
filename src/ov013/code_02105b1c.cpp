#include "ov013/code_02105b1c.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02006fb8.h"
#include "main/code_020b7ac8.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "ov013/code_021059c8.h"
#include "ov013/code_020fa3a0_ov013.h"

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

UnkStruct_0210570c::UnkStruct_0210570c(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2b8(0) {
    mUnk_2cc = 0;
    mUnk_2d0 = 0;
    mUnk_2d4 = 0x1000;
    mUnk_2d8 = 0x1000;
    mUnk_2dc = 0x1000;
    mUnk_2e0 = 0x1000;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2ec = 0;
    mUnk_2f0 = 0;
    mUnk_2f4 = 0;
    mUnk_2f8 = 0;
    mUnk_2fc = 0;
    mUnk_300 = 0;
    mUnk_302 = 0;
    mUnk_304 = a;
    mUnk_305 = 0;
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
}

void UnkStruct_0210570c::func_ov013_02105b1c() {
    func_ov013_02105858();
    func_01ff8b04(this);
    if (mUnk_305 != 0) {
        Vec3 v = *(Vec3 *) vfunc_08();
        if (v.y != mUnk_2cc) {
            if (v.y > mUnk_2cc) {
                v.y -= mUnk_2d0;
                if (v.y <= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            } else if (v.y < mUnk_2cc) {
                v.y += mUnk_2d0;
                if (v.y >= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            }
        }
        func_0200702c(this, &v);
    }
    if (mUnk_2e4 != 0) {
        s32 q = (mUnk_2e0 - mUnk_2d8) / mUnk_2e4;
        mUnk_2d4 += (mUnk_2dc - mUnk_2d4) / mUnk_2e4;
        mUnk_2d8 += q;
        mUnk_2e4--;
        s32 t = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = t;
        mUnk_78 = 0x1000;
    }
    if (mUnk_2f0 != 0) {
        mUnk_2e8 += (mUnk_2ec - mUnk_2e8) / mUnk_2f0;
        mUnk_2f0--;
    }
    if (mUnk_2fc != 0) {
        mUnk_2f4 += (mUnk_2f8 - mUnk_2f4) / mUnk_2fc;
        mUnk_2fc--;
        mUnk_80 = mUnk_2f4;
    }
}
