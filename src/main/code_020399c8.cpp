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

u16 func_020399c8(UnkStruct_020346f0 *a, Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    s32 f;
    a->mUnk_6dc = func_020414fc(a);
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0) {
            a->mUnk_6da = 0;
            a->mUnk_6d0 = 0;
            if (a->mUnk_618 == 22) {
                a->mUnk_6c4 = 0;
            } else {
                u32 g = func_02044ab4(100);
                if (g < func_02042c50(a) || a->mUnk_6c4 == 0) {
                    if (a->mUnk_4a4 == 24) {
                        a->mUnk_6c4 = func_02042c94(a);
                    } else {
                        a->mUnk_6c4 = a->mUnk_6c4 > 0 ? 0 : func_02042c94(a);
                    }
                }
            }
            if (a->mUnk_618 == 11) {
                func_0203a54c(a);
            } else if (func_02041714(a) != 13) {
                if (a->mUnk_4f8) {
                    func_02041724(a, 15);
                } else {
                    func_02041724(a, 13);
                }
            }
        } else if (a->mUnk_6d1 == 0) {
            a->mUnk_6d8 = 60;
        }
        a->mUnk_6d6 = 60;
    }
    if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
        if (a->mUnk_618 == 11) {
            func_0203a54c(a);
            a->mUnk_6da = 0;
        } else if (func_02041714(a) == 15) {
            func_02041724(a, 13);
        }
    }
    func_0203a4dc(a);
    e = FX_DivS32(d, c);
    if (e < 1) {
        e = 1;
    }
    a->mUnk_6c8 = FX_DivS32(a->mUnk_6c4 - a->vfunc_76()->y, e);
    s32 h = a->mUnk_6c8;
    if ((h < 0 ? -h : h) > c) {
        a->mUnk_6c8 = h > 0 ? c : -c;
    }
    b->y = a->mUnk_6c8;
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (b->y > 0) {
        if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (b->y < 0) {
        if (b->y + a->vfunc_76()->y < a->mUnk_6c4) {
            b->y = 0;
        }
    }
    if (d < c * 2) {
        b->z = 0;
        b->x = b->z;
        if (b->y == 0 ||
            (a->mUnk_6c4 - a->vfunc_76()->y < 0 ? -(a->mUnk_6c4 - a->vfunc_76()->y) : a->mUnk_6c4 - a->vfunc_76()->y) <
                (b->y < 0 ? -b->y : b->y) * 2) {
            r = a->mUnk_6c4 > 0 ? 5 : 4;
        }
    }
    if (r == 0) {
        if (a->vfunc_76()->y <= 0) {
            b->y++;
        }
    }
    return r;
}
