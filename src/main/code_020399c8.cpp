#include "main/code_020399c8.h"
#include "fixed_vector_math.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02042c50.h"
#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

u16 UnkStruct_020346f0::func_020399c8(Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0();
    s32 e;
    s32 f;
    mUnk_6dc = func_020414fc();
    if (func_0203a5a4()) {
        if (mUnk_6d0) {
            mUnk_6da = 0;
            mUnk_6d0 = 0;
            if (mUnk_618 == 22) {
                mUnk_6c4 = 0;
            } else {
                u32 g = func_02044ab4(100);
                if (g < func_02042c50() || mUnk_6c4 == 0) {
                    if (mUnk_4a4 == 24) {
                        mUnk_6c4 = func_02042c94();
                    } else {
                        mUnk_6c4 = mUnk_6c4 > 0 ? 0 : func_02042c94();
                    }
                }
            }
            if (mUnk_618 == 11) {
                func_0203a54c();
            } else if (func_02041714() != 13) {
                if (mUnk_4f8) {
                    func_02041724(15);
                } else {
                    func_02041724(13);
                }
            }
        } else if (mUnk_6d1 == 0) {
            mUnk_6d8 = 60;
        }
        mUnk_6d6 = 60;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        if (mUnk_618 == 11) {
            func_0203a54c();
            mUnk_6da = 0;
        } else if (func_02041714() == 15) {
            func_02041724(13);
        }
    }
    func_0203a4dc();
    e = FX_DivS32(d, c);
    if (e < 1) {
        e = 1;
    }
    mUnk_6c8 = FX_DivS32(mUnk_6c4 - vfunc_76()->y, e);
    s32 h = mUnk_6c8;
    if ((h < 0 ? -h : h) > c) {
        mUnk_6c8 = h > 0 ? c : -c;
    }
    b->y = mUnk_6c8;
    func_0203a91c(b, c, mUnk_6bc);
    if (b->y > 0) {
        if (b->y + vfunc_76()->y > mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + vfunc_76()->y < mUnk_6c4) {
            b->y = 0;
        }
    }
    if (d < c * 2) {
        b->z = 0;
        b->x = b->z;
        if (b->y == 0 || (mUnk_6c4 - vfunc_76()->y < 0 ? -(mUnk_6c4 - vfunc_76()->y) : mUnk_6c4 - vfunc_76()->y) <
                             (b->y < 0 ? -b->y : b->y) * 2) {
            r = mUnk_6c4 > 0 ? 5 : 4;
        }
    }
    if (r == 0) {
        if (vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}
