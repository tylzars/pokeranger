#include "main/code_02038b44.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041324.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02042c94.h"
#include "main/code_020446f0.h"

#pragma thumb on

u16 UnkStruct_020346f0::func_02038b44(Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0();
    if (func_0203a5a4()) {
        if (mUnk_6d0) {
            mUnk_6da = 0;
            mUnk_6d0 = 0;
        }
        switch (mUnk_618) {
            case 22:
                mUnk_6c4 = 0;
                break;
            case 11:
                mUnk_6c4 = func_02042c94();
                break;
            case 101:
                break;
            default:
                switch (vfunc_4()) {
                    case 8:
                        mUnk_6c4 = func_02042c94();
                        break;
                    case 6:
                        mUnk_6c4 = 0;
                        break;
                    case 219:
                        if (mUnk_623) {
                            mUnk_6c4 = func_02042c94();
                        } else {
                            mUnk_6c4 = 0;
                        }
                        break;
                    default:
                        if (d >= 0xa000) {
                            mUnk_6c4 = func_02042c94();
                        } else {
                            mUnk_6c4 = 0;
                        }
                        break;
                }
                break;
        }
        if (mUnk_618 == 11) {
            func_0203a54c();
        } else {
            if (mUnk_6c4 > 0 || vfunc_76()->y > 0) {
                if (func_02041714() != 13) {
                    if (mUnk_4f8) {
                        func_02041724(15);
                    } else {
                        func_02041724(13);
                    }
                }
            } else {
                if (func_02041714() == 13) {
                    if (mUnk_4f4) {
                        func_02041724(14);
                    } else {
                        func_02041724(1);
                    }
                } else {
                    func_02041724(1);
                }
            }
        }
        s32 e;
        if (mUnk_6c4 - vfunc_76()->y < 0) {
            e = -(mUnk_6c4 - vfunc_76()->y);
        } else {
            e = mUnk_6c4 - vfunc_76()->y;
        }
        e = e / 60;
        if (e < 68) {
            e = 68;
        }
        mUnk_6e4[0] = e;
        mUnk_6dc = func_020414fc();
        mUnk_6d6 = 300;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        mUnk_6da = 0;
        if (mUnk_618 == 11) {
            func_0203a54c();
        } else {
            switch (func_02041714()) {
                case 15:
                    func_02041724(13);
                    break;
                case 14:
                    func_02041724(1);
                    break;
            }
        }
    }
    func_0203a4dc();
    if (vfunc_76()->y < mUnk_6c4) {
        b->y = mUnk_6e4[0];
    }
    if (vfunc_76()->y > mUnk_6c4) {
        b->y = -mUnk_6e4[0];
    }
    if (b->y > 0) {
        if (b->y + vfunc_76()->y > mUnk_6c4) {
            b->y = mUnk_6c4 - vfunc_76()->y;
        }
    }
    if (b->y < 0) {
        if (b->y + vfunc_76()->y < 0) {
            b->y = -vfunc_76()->y;
        }
    }
    if (mUnk_6c4 == 0) {
        if (vfunc_76()->y == 0) {
            func_02041724(1);
        }
    }
    if (mUnk_618 != 101) {
        s32 g = func_02041714();
        if (g == 3 || g == 13) {
            c = func_02041324();
        }
    }
    func_0203a91c(b, c, mUnk_6bc);
    if (d < c * 2) {
        b->x = b->z = 0;
        if (mUnk_6c4 == vfunc_76()->y) {
            s32 h = func_02041714();
            if (h != 14 && h != 15) {
                r = func_0203fcf4();
            }
        }
    } else if (d < c * 60) {
        s32 i = func_02044728(mUnk_6bc, mUnk_6dc, 0x3243);
        if (i < 0) {
            i = -i;
        }
        if (i >= 0xc91) {
            b->x = b->z = 0;
        }
    }
    if (r == 0 && mUnk_627) {
        r = func_0203fcf4();
    }
    return r;
}
