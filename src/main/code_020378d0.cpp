#include "main/code_02041584.h"
#include "main/code_020378d0.h"
#include "main/code_020375f0.h"
#include "main/code_0203041c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0206efd8.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_02041028.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020415d8.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02044ab4.h"
#include "main/code_02044844.h"
#include "main/code_02042e7c.h"
#include "main/code_02042b8c.h"

#pragma thumb on

// non-matching: frame: the call-result Vec3 temps at sp+88 and sp+100 vs sp+40 and sp+64; the Vec3 copies at sp+40,
// sp+76, sp+64, sp+52 vs sp+52, sp+100, sp+88, sp+76; 21 words differ (first +0x248)
void func_020378d0(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 k0;
    Vec3 k1;
    Vec3 k7;
    int c;
    int d;
    int e;
    if (a->mUnk_623 == 0) {
        func_0203a99c(a, b);
    }
    switch (a->mUnk_61a) {
        case 0:
            func_020415bc(a);
            switch (a->vfunc_7()) {
                case 207:
                case 208:
                case 209:
                    a->mUnk_66a = 1;
            }
            if (a->mUnk_670 == 0 || a->mUnk_679 == a->mUnk_4b8->mUnk_28->mUnk_09) {
                func_020426a4(a);
            }
            func_02042acc(a);
            a->mUnk_61e = a->mUnk_4b8->mUnk_28->mUnk_04;
            if (a->mUnk_4b8->mUnk_28->mUnk_05 != 0) {
                a->mUnk_61e = a->mUnk_61e + (s16) func_02044ab4(a->mUnk_4b8->mUnk_28->mUnk_05 + 1);
            }
            if (func_02041714(a) == 1 && a->mUnk_4a4 == 9 && a->mUnk_625 != 0) {
                d = 1;
            } else {
                d = 0;
            }
            if (a->mUnk_4d8 != 0 && d != 0) {
                func_02041724(a, 7);
                a->mUnk_61a = 1;
                break;
            }
            if (func_02041714(a) != 8 && a->mUnk_4dc != 0) {
                func_02041724(a, 8);
                a->mUnk_61a = 1;
                break;
            }
            func_02041724(a, 3);
            a->mUnk_61c = a->mUnk_4b8->mUnk_28->mUnk_02;
            if (a->mUnk_4b8->mUnk_28->mUnk_06 >= 1) {
                func_02042e7c(a);
            }
            if (a->mUnk_4a0 == 0 && a->mUnk_4b8->mUnk_2c->mUnk_1f != 0) {
                a->mUnk_2be = 0;
            }
            a->mUnk_61a = 10;
            break;
        case 1:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) == 0) {
                break;
            }
            switch (func_02041714(a)) {
                case 7:
                    if (a->mUnk_4dc != 0) {
                        func_02041724(a, 8);
                    } else {
                        func_02041724(a, 3);
                    }
                    break;
                case 8:
                    func_02041724(a, 3);
                    break;
            }
            if (func_02041714(a) == 3) {
                a->mUnk_61c = a->mUnk_4b8->mUnk_28->mUnk_02;
                if (a->mUnk_4b8->mUnk_28->mUnk_06 >= 1) {
                    func_02042e7c(a);
                }
                if (a->mUnk_4a0 == 0 && a->mUnk_4b8->mUnk_2c->mUnk_1f != 0) {
                    a->mUnk_2be = 0;
                }
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            if (func_02041714(a) == 3 && a->mUnk_61c == 0) {
                func_020375f0(a, &a->mUnk_564, func_020415d8(a), 0, &k0);
                if (a->mUnk_643 != 0 && a->mUnk_641 == 0 && func_02007818(&a->mUnk_648) != 0) {
                    UnkStruct_020346f0 *p =
                        func_02007818(&a->mUnk_648) ? (UnkStruct_020346f0 *) a->mUnk_648.mUnk_00 : 0;
                    k1 = p->vfunc_39(a->vfunc_17());
                    if (func_0206efd8(&a->mUnk_564) != 0) {
                        c = func_0204119c(a, &k1);
                        Vec3 k2;
                        k2 = k0;
                        if (c >= func_0204119c(a, &k2)) {
                            func_0206ec50(&a->mUnk_564, &k1);
                        } else {
                            func_0206ec50(&a->mUnk_564, &k0);
                        }
                    }
                }
                if (a->mUnk_4b8->mUnk_28->mUnk_08 != 0) {
                    func_020448fc(a->mUnk_4b8->mUnk_28->mUnk_08);
                }
                a->mUnk_61a = 11;
            }
        case 11:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                switch (func_02041714(a)) {
                    case 3:
                        a->mUnk_61e = a->mUnk_61e - 1;
                        if (a->mUnk_61e <= 0) {
                            if (a->mUnk_4e0 != 0) {
                                func_02041724(a, 9);
                            } else {
                                func_02041724(a, 0);
                            }
                            if (a->mUnk_618 != 9 && a->mUnk_618 != 13) {
                                func_02042acc(a);
                            }
                            if (a->mUnk_4a0 == 0) {
                                a->mUnk_2be = 1;
                            }
                        } else {
                            a->mUnk_61c = a->mUnk_4b8->mUnk_28->mUnk_02;
                            if (a->mUnk_4b8->mUnk_28->mUnk_06 == 2) {
                                func_02042e7c(a);
                            }
                            a->mUnk_61a = 10;
                        }
                        if (a->mUnk_4b8->mUnk_28->mUnk_00 == 1) {
                            func_02042acc(a);
                        }
                        break;
                    case 9:
                        func_02041724(a, 0);
                        break;
                }
                if (func_02041714(a) == 0) {
                    if (a->mUnk_643 != 0 && a->mUnk_641 == 0 && func_02007818(&a->mUnk_648) != 0) {
                        c = a->vfunc_17();
                        d = a->vfunc_18();
                        e = a->vfunc_13();
                        func_02007748(&a->mUnk_648, c, d, e);
                    }
                    c = func_02042b8c(a);
                    if (a->mUnk_682 < c) {
                        a->mUnk_682 = c;
                    }
                    c = func_02042b8c(a);
                    if (a->mUnk_684 < c) {
                        a->mUnk_684 = c;
                    }
                    a->mUnk_66a = 0;
                    if (a->mUnk_670 != 0 && a->mUnk_679 != 0) {
                        a->mUnk_679 = a->mUnk_679 - 1;
                        if (a->mUnk_679 != 0) {
                            c = func_02044ab4(2) != 0 ? 0x1922 : -0x1922;
                            a->mUnk_6bc = func_0204487c(c + a->mUnk_6bc);
                            func_020415bc(a);
                            func_0203fd6c(a, 8);
                            break;
                        }
                    }
                    func_0203fd6c(a, 2);
                }
            } else if (a->mUnk_4a0 == 2 && func_02041714(a) == 3 && a->mUnk_4b8->mUnk_28->mUnk_00 == 4) {
                Vec3 k5;
                Vec3 k4;
                Vec3 k3;
                k3 = func_020447c0(func_0204487c(a->mUnk_6ec + 0x3244));
                k4 = *func_020b13b4(&k3, 64);
                k5 = *func_020b1344(&k4, 0x1000);
                func_020b144c(b, &k5);
                if (func_0206efd8(&a->mUnk_564) != 0) {
                    k7 = func_02041028(a, func_020415d8(a));
                    func_0206eb78(&a->mUnk_564, &k7);
                }
            }
            break;
    }
}
