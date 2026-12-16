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

u16 func_02038b44(UnkStruct_020346f0 *a, Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0) {
            a->mUnk_6da = 0;
            a->mUnk_6d0 = 0;
        }
        switch (a->mUnk_618) {
            case 22:
                a->mUnk_6c4 = 0;
                break;
            case 11:
                a->mUnk_6c4 = func_02042c94(a);
                break;
            case 101:
                break;
            default:
                switch (a->vfunc_4()) {
                    case 8:
                        a->mUnk_6c4 = func_02042c94(a);
                        break;
                    case 6:
                        a->mUnk_6c4 = 0;
                        break;
                    case 219:
                        if (a->mUnk_623) {
                            a->mUnk_6c4 = func_02042c94(a);
                        } else {
                            a->mUnk_6c4 = 0;
                        }
                        break;
                    default:
                        if (d >= 0xa000) {
                            a->mUnk_6c4 = func_02042c94(a);
                        } else {
                            a->mUnk_6c4 = 0;
                        }
                        break;
                }
                break;
        }
        if (a->mUnk_618 == 11) {
            func_0203a54c(a);
        } else {
            if (a->mUnk_6c4 > 0 || a->vfunc_76()->y > 0) {
                if (func_02041714(a) != 13) {
                    if (a->mUnk_4f8) {
                        func_02041724(a, 15);
                    } else {
                        func_02041724(a, 13);
                    }
                }
            } else {
                if (func_02041714(a) == 13) {
                    if (a->mUnk_4f4) {
                        func_02041724(a, 14);
                    } else {
                        func_02041724(a, 1);
                    }
                } else {
                    func_02041724(a, 1);
                }
            }
        }
        s32 e;
        if (a->mUnk_6c4 - a->vfunc_76()->y < 0) {
            e = -(a->mUnk_6c4 - a->vfunc_76()->y);
        } else {
            e = a->mUnk_6c4 - a->vfunc_76()->y;
        }
        e = e / 60;
        if (e < 68) {
            e = 68;
        }
        a->mUnk_6e4[0] = e;
        a->mUnk_6dc = func_020414fc(a);
        a->mUnk_6d6 = 300;
    }
    if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
        a->mUnk_6da = 0;
        if (a->mUnk_618 == 11) {
            func_0203a54c(a);
        } else {
            switch (func_02041714(a)) {
                case 15:
                    func_02041724(a, 13);
                    break;
                case 14:
                    func_02041724(a, 1);
                    break;
            }
        }
    }
    func_0203a4dc(a);
    if (a->vfunc_76()->y < a->mUnk_6c4) {
        b->y = a->mUnk_6e4[0];
    }
    if (a->vfunc_76()->y > a->mUnk_6c4) {
        b->y = -a->mUnk_6e4[0];
    }
    if (b->y > 0) {
        if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
            b->y = a->mUnk_6c4 - a->vfunc_76()->y;
        }
    }
    if (b->y < 0) {
        if (b->y + a->vfunc_76()->y < 0) {
            b->y = -a->vfunc_76()->y;
        }
    }
    if (a->mUnk_6c4 == 0) {
        if (a->vfunc_76()->y == 0) {
            func_02041724(a, 1);
        }
    }
    if (a->mUnk_618 != 101) {
        s32 g = func_02041714(a);
        if (g == 3 || g == 13) {
            c = func_02041324(a);
        }
    }
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (d < c * 2) {
        b->x = b->z = 0;
        if (a->mUnk_6c4 == a->vfunc_76()->y) {
            s32 h = func_02041714(a);
            if (h != 14 && h != 15) {
                r = func_0203fcf4(a);
            }
        }
    } else if (d < c * 60) {
        s32 i = func_02044728(a->mUnk_6bc, a->mUnk_6dc, 0x3243);
        if (i < 0) {
            i = -i;
        }
        if (i >= 0xc91) {
            b->x = b->z = 0;
        }
    }
    if (r == 0 && a->mUnk_627) {
        r = func_0203fcf4(a);
    }
    return r;
}
