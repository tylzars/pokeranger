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

void UnkStruct_020346f0::func_020378d0(Vec3 *b) {
    Vec3 k0;
    Vec3 k1;
    Vec3 k7;
    int c;
    int d;
    int e;
    if (mUnk_623 == 0) {
        func_0203a99c(b);
    }
    switch (mUnk_61a) {
        case 0:
            func_020415bc();
            switch (vfunc_7()) {
                case 207:
                case 208:
                case 209:
                    mUnk_66a = 1;
            }
            if (mUnk_670 == 0 || mUnk_679 == mUnk_4b8->mUnk_28->mUnk_09) {
                func_020426a4();
            }
            func_02042acc();
            mUnk_61e = mUnk_4b8->mUnk_28->mUnk_04;
            if (mUnk_4b8->mUnk_28->mUnk_05 != 0) {
                mUnk_61e = mUnk_61e + (s16) func_02044ab4(mUnk_4b8->mUnk_28->mUnk_05 + 1);
            }
            if (func_02041714() == 1 && mUnk_4a4 == 9 && mUnk_625 != 0) {
                d = 1;
            } else {
                d = 0;
            }
            if (mUnk_4d8 != 0 && d != 0) {
                func_02041724(7);
                mUnk_61a = 1;
                break;
            }
            if (func_02041714() != 8 && mUnk_4dc != 0) {
                func_02041724(8);
                mUnk_61a = 1;
                break;
            }
            func_02041724(3);
            mUnk_61c = mUnk_4b8->mUnk_28->mUnk_02;
            if (mUnk_4b8->mUnk_28->mUnk_06 >= 1) {
                func_02042e7c();
            }
            if (mUnk_4a0 == 0 && mUnk_4b8->mUnk_2c->mUnk_1f != 0) {
                mUnk_2be = 0;
            }
            mUnk_61a = 10;
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38) == 0) {
                break;
            }
            switch (func_02041714()) {
                case 7:
                    if (mUnk_4dc != 0) {
                        func_02041724(8);
                    } else {
                        func_02041724(3);
                    }
                    break;
                case 8:
                    func_02041724(3);
                    break;
            }
            if (func_02041714() == 3) {
                mUnk_61c = mUnk_4b8->mUnk_28->mUnk_02;
                if (mUnk_4b8->mUnk_28->mUnk_06 >= 1) {
                    func_02042e7c();
                }
                if (mUnk_4a0 == 0 && mUnk_4b8->mUnk_2c->mUnk_1f != 0) {
                    mUnk_2be = 0;
                }
                mUnk_61a = 10;
            }
            break;
        case 10:
            if (func_02041714() == 3 && mUnk_61c == 0) {
                func_020375f0(&mUnk_564, func_020415d8(), 0, &k0);
                if (mUnk_643 != 0 && mUnk_641 == 0 && func_02007818(&mUnk_648) != 0) {
                    UnkStruct_020346f0 *p = func_02007818(&mUnk_648) ? (UnkStruct_020346f0 *) mUnk_648.mUnk_00 : 0;
                    const Vec3 &r = p->vfunc_39(vfunc_17());
                    k1 = r;
                    if (func_0206efd8(&mUnk_564) != 0) {
                        c = func_0204119c(&k1);
                        Vec3 k2;
                        k2 = k0;
                        if (c >= func_0204119c(&k2)) {
                            func_0206ec50(&mUnk_564, &k1);
                        } else {
                            func_0206ec50(&mUnk_564, &k0);
                        }
                    }
                }
                if (mUnk_4b8->mUnk_28->mUnk_08 != 0) {
                    func_020448fc(mUnk_4b8->mUnk_28->mUnk_08);
                }
                mUnk_61a = 11;
            }
        case 11:
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                switch (func_02041714()) {
                    case 3:
                        mUnk_61e = mUnk_61e - 1;
                        if (mUnk_61e <= 0) {
                            if (mUnk_4e0 != 0) {
                                func_02041724(9);
                            } else {
                                func_02041724(0);
                            }
                            if (mUnk_618 != 9 && mUnk_618 != 13) {
                                func_02042acc();
                            }
                            if (mUnk_4a0 == 0) {
                                mUnk_2be = 1;
                            }
                        } else {
                            mUnk_61c = mUnk_4b8->mUnk_28->mUnk_02;
                            if (mUnk_4b8->mUnk_28->mUnk_06 == 2) {
                                func_02042e7c();
                            }
                            mUnk_61a = 10;
                        }
                        if (mUnk_4b8->mUnk_28->mUnk_00 == 1) {
                            func_02042acc();
                        }
                        break;
                    case 9:
                        func_02041724(0);
                        break;
                }
                if (func_02041714() == 0) {
                    if (mUnk_643 != 0 && mUnk_641 == 0 && func_02007818(&mUnk_648) != 0) {
                        c = vfunc_17();
                        d = vfunc_18();
                        e = vfunc_13();
                        func_02007748(&mUnk_648, c, d, e);
                    }
                    c = func_02042b8c();
                    if (mUnk_682 < c) {
                        mUnk_682 = c;
                    }
                    c = func_02042b8c();
                    if (mUnk_684 < c) {
                        mUnk_684 = c;
                    }
                    mUnk_66a = 0;
                    if (mUnk_670 != 0 && mUnk_679 != 0) {
                        mUnk_679 = mUnk_679 - 1;
                        if (mUnk_679 != 0) {
                            c = func_02044ab4(2) != 0 ? 0x1922 : -0x1922;
                            mUnk_6bc = func_0204487c(c + mUnk_6bc);
                            func_020415bc();
                            func_0203fd6c(8);
                            break;
                        }
                    }
                    func_0203fd6c(2);
                }
            } else if (mUnk_4a0 == 2 && func_02041714() == 3 && mUnk_4b8->mUnk_28->mUnk_00 == 4) {
                const Vec3 &r2 = func_020447c0(func_0204487c(mUnk_6ec + 0x3244));
                Vec3 k5;
                Vec3 k4;
                Vec3 k3;
                k3 = r2;
                k4 = *func_020b13b4(&k3, 64);
                k5 = *func_020b1344(&k4, 0x1000);
                func_020b144c(b, &k5);
                if (func_0206efd8(&mUnk_564) != 0) {
                    k7 = func_02041028(func_020415d8());
                    func_0206eb78(&mUnk_564, &k7);
                }
            }
            break;
    }
}
