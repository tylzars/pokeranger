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

u16 func_0203a1e0(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    if (func_0203a5a4(a)) {
        a->mUnk_6d0 = r;
        func_02041724(a, 1);
        a->mUnk_6dc = func_020414fc(a);
        if (a->vfunc_76()->y <= 0) {
            a->mUnk_6c8 = func_02042b4c(a);
            if (a->mUnk_4a4 == 8) {
                if (a->mUnk_4a0 == 0 || a->mUnk_4a0 == 2) {
                    if (func_02044ab4(100) < func_02042db4(a)) {
                        a->mUnk_6c8 <<= 1;
                    }
                }
            }
        }
    } else if (func_02041714(a) == 1) {
        a->mUnk_6c8 += a->mUnk_604;
        b->y = a->mUnk_6c8;
        func_0203a91c(a, b, c, a->mUnk_6bc);
        if (d < 0x1000) {
            a->mUnk_6d2 = 1;
        }
        if (a->mUnk_4a0 == 1 && a->mUnk_6d2 != 0) {
            if (d > 0x1000) {
                d = 0x1000;
            }
            b->x = b->x * d >> 12;
            b->z = b->z * d >> 12;
        }
        if (b->y + a->vfunc_76()->y < 0) {
            b->y = -a->vfunc_76()->y;
            a->mUnk_6d6 = a->mUnk_4b8->mUnk_16;
            if (a->mUnk_6d6 > 1) {
                func_02041724(a, 0);
            } else {
                a->mUnk_6d6 = 1;
            }
            if (a->mUnk_6d2 != 0) {
                r = func_0203fcf4(a);
            }
            if (r == 0 && a->mUnk_627 != 0) {
                r = func_0203fcf4(a);
            }
        }
    }
    return r;
}

u16 func_0203a0b8(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    s32 e;
    if (func_0203a5a4(a)) {
        a->mUnk_6d0 = 0;
        a->mUnk_6e4[0] = func_02041324(a);
        a->mUnk_6e4[1] = a->mUnk_6e4[0] / 30;
        a->mUnk_6dc = func_020414fc(a);
        if (a->mUnk_618 == 22) {
            func_02041724(a, 1);
        }
    } else {
        if (d < c * 2) {
            a->mUnk_6d2 = 1;
        }
        e = a->mUnk_6e4[0];
        if (e < c) {
            e = c;
            if (a->mUnk_6d2 != 0) {
                r = func_0203fcf4(a);
            } else if (func_02044ab4(10) == 0) {
                a->mUnk_6d6 = 1;
            }
        } else {
            a->mUnk_6e4[0] = e - a->mUnk_6e4[1];
        }
        func_0203a91c(a, b, e, a->mUnk_6bc);
        if (a->mUnk_4a0 == 1 && a->mUnk_6d2 != 0) {
            if (d > 0x1000) {
                d = 0x1000;
            }
            b->x = b->x * d >> 12;
            b->z = b->z * d >> 12;
        }
    }
    if (r == 0 && a->mUnk_627 != 0) {
        r = func_0203fcf4(a);
    }
    return r;
}

u16 func_02039f10(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    s32 v;
    a->mUnk_6c8 = 0x200;
    if (func_0203a5a4(a)) {
        a->mUnk_6d0 = r;
        if (a->mUnk_618 != 36 && func_02041714(a) != 13) {
            if (a->mUnk_4f8 != 0) {
                func_02041724(a, 15);
            } else {
                func_02041724(a, 13);
            }
        }
        a->mUnk_6d6 = func_02044ab4(60) + 30;
        a->mUnk_6dc = func_020414fc(a);
        v = a->mUnk_6bc;
        a->mUnk_6bc = func_0204487c(v + func_02044aa0(2) * 0x1922);
        if (a->mUnk_618 == 22) {
            a->mUnk_6c4 = 0;
        } else {
            a->mUnk_6c4 = func_02042c94(a);
        }
    }
    if (func_02041714(a) == 15) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
            func_02041724(a, 13);
        }
    }
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (d < 0x1000) {
        if (d < c * 2) {
            b->z = 0;
            b->x = b->z;
        }
        b->y = -a->mUnk_6c8;
        if (b->y + a->vfunc_76()->y <= 0) {
            b->y = -a->vfunc_76()->y;
            r = 4;
        }
    } else if (a->vfunc_76()->y < a->mUnk_6c4) {
        b->y = a->mUnk_6c8;
    } else if (a->vfunc_76()->y > a->mUnk_6c4) {
        b->y = -a->mUnk_6c8;
    } else {
        b->y = 0;
    }
    if (r == 0 && a->mUnk_627 != 0) {
        r = func_0203fcf4(a);
    }
    return r;
}
