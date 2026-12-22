#include "main/code_02039f10.h"
#include "main/code_02041324.h"
#include "main/code_020411d0.h"
#include "main/code_02041714.h"
#include "main/code_02042b4c.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"

u16 UnkStruct_020346f0::func_0203a1e0(Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0();
    if (func_0203a5a4()) {
        mUnk_6d0 = r;
        func_02041724(1);
        mUnk_6dc = func_020414fc();
        if (vfunc_76()->y <= 0) {
            mUnk_6c8 = func_02042b4c();
            if (mUnk_4a4 == 8) {
                if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
                    if (func_02044ab4(100) < func_02042db4()) {
                        mUnk_6c8 <<= 1;
                    }
                }
            }
        }
    } else if (func_02041714() == 1) {
        mUnk_6c8 += mUnk_604;
        b->y = mUnk_6c8;
        func_0203a91c(b, c, mUnk_6bc);
        if (d < 0x1000) {
            mUnk_6d2 = 1;
        }
        if (mUnk_4a0 == 1 && mUnk_6d2 != 0) {
            if (d > 0x1000) {
                d = 0x1000;
            }
            b->x = b->x * d >> 12;
            b->z = b->z * d >> 12;
        }
        if (b->y + vfunc_76()->y < 0) {
            b->y = -vfunc_76()->y;
            mUnk_6d6 = mUnk_4b8->mUnk_16;
            if (mUnk_6d6 > 1) {
                func_02041724(0);
            } else {
                mUnk_6d6 = 1;
            }
            if (mUnk_6d2 != 0) {
                r = func_0203fcf4();
            }
            if (r == 0 && mUnk_627 != 0) {
                r = func_0203fcf4();
            }
        }
    }
    return r;
}

u16 UnkStruct_020346f0::func_0203a0b8(Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0();
    s32 e;
    if (func_0203a5a4()) {
        mUnk_6d0 = 0;
        mUnk_6e4[0] = func_02041324();
        mUnk_6e4[1] = mUnk_6e4[0] / 30;
        mUnk_6dc = func_020414fc();
        if (mUnk_618 == 22) {
            func_02041724(1);
        }
    } else {
        if (d < c * 2) {
            mUnk_6d2 = 1;
        }
        e = mUnk_6e4[0];
        if (e < c) {
            e = c;
            if (mUnk_6d2 != 0) {
                r = func_0203fcf4();
            } else if (func_02044ab4(10) == 0) {
                mUnk_6d6 = 1;
            }
        } else {
            mUnk_6e4[0] = e - mUnk_6e4[1];
        }
        func_0203a91c(b, e, mUnk_6bc);
        if (mUnk_4a0 == 1 && mUnk_6d2 != 0) {
            if (d > 0x1000) {
                d = 0x1000;
            }
            b->x = b->x * d >> 12;
            b->z = b->z * d >> 12;
        }
    }
    if (r == 0 && mUnk_627 != 0) {
        r = func_0203fcf4();
    }
    return r;
}

u16 UnkStruct_020346f0::func_02039f10(Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0();
    s32 v;
    mUnk_6c8 = 0x200;
    if (func_0203a5a4()) {
        mUnk_6d0 = r;
        if (mUnk_618 != 36 && func_02041714() != 13) {
            if (mUnk_4f8 != 0) {
                func_02041724(15);
            } else {
                func_02041724(13);
            }
        }
        mUnk_6d6 = func_02044ab4(60) + 30;
        mUnk_6dc = func_020414fc();
        v = mUnk_6bc;
        mUnk_6bc = func_0204487c(v + func_02044aa0(2) * 0x1922);
        if (mUnk_618 == 22) {
            mUnk_6c4 = 0;
        } else {
            mUnk_6c4 = func_02042c94();
        }
    }
    if (func_02041714() == 15) {
        if (func_020020d4(&mUnk_2a8, mUnk_38)) {
            func_02041724(13);
        }
    }
    func_0203a91c(b, c, mUnk_6bc);
    if (d < 0x1000) {
        if (d < c * 2) {
            b->z = 0;
            b->x = b->z;
        }
        b->y = -mUnk_6c8;
        if (b->y + vfunc_76()->y <= 0) {
            b->y = -vfunc_76()->y;
            r = 4;
        }
    } else if (vfunc_76()->y < mUnk_6c4) {
        b->y = mUnk_6c8;
    } else if (vfunc_76()->y > mUnk_6c4) {
        b->y = -mUnk_6c8;
    } else {
        b->y = 0;
    }
    if (r == 0 && mUnk_627 != 0) {
        r = func_0203fcf4();
    }
    return r;
}
