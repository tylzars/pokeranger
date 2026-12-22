#include "main/code_02037e50.h"
#include "main/code_020020d4.h"
#include "main/code_02038ecc.h"
#include "main/code_02039f10.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02040018.h"
#include "main/code_02041000.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_02042000.h"
#include "main/code_02042b68.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_020446f0.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_020043d8.h"
#include "code_020c1b28.h"
#include "main/code_02040000.h"

#pragma thumb on

void UnkStruct_020346f0::func_02037e50(Vec3 *b) {
    s32 c;
    s32 d;

    switch (mUnk_61a) {
        case 0:
            func_0203fe8c();
            if (func_020380f4()) {
                d = 30;
                if (mUnk_682 < d) {
                    mUnk_682 = d;
                }
                func_0203fd6c(2);
                break;
            }
            if (mUnk_4a4 == 22) {
                func_02041724(13);
            } else {
                func_02041724(12);
            }
            if (mUnk_618 == 86) {
                mUnk_61c = 1;
            } else if (mUnk_678 == 1) {
                mUnk_678 = 2;
                mUnk_61c = mUnk_710;
            } else {
                mUnk_61c = func_020412c0();
            }
            mUnk_61e = 0;
            mUnk_6c0 = mUnk_6bc;
            mUnk_6c4 = func_02042c94();
            mUnk_61a = 1;
            break;
        case 1:
            b->y = func_02038ecc(func_02041378());
            if (b->y < 0) {
                if (b->y + vfunc_76()->y <= 0) {
                    b->y = 0;
                }
            }
            if (b->y > 0) {
                if (b->y + vfunc_76()->y > mUnk_6c4) {
                    b->y = 0;
                }
            }
            if (mUnk_4a0 == 1) {
                func_02041490();
                break;
            }
            if (mUnk_61c == 0 && mUnk_671 == 0) {
                func_0203fd6c(2);
            }
            if (mUnk_655 == 0) {
                if (mUnk_4a4 != 2 && mUnk_4a4 != 18 && mUnk_4a4 != 19) {
                    d = 45;
                    if (mUnk_61c > d) {
                        mUnk_61e = mUnk_61e + 1;
                        if (mUnk_61e > 20) {
                            if (func_02044ab4(20) == 0) {
                                mUnk_61e = 0;
                                mUnk_6c0 = func_02044aa0(0x3244);
                            }
                        }
                    }
                    c = mUnk_6bc;
                    if (mUnk_6c0 != c) {
                        mUnk_6bc = func_0204487c(c + func_02044728(c, mUnk_6c0, func_02042b68()));
                        func_020415bc();
                    }
                }
            }
            break;
    }
}

int UnkStruct_020346f0::func_02038028() {
    u32 b;

    if (mUnk_4a0 == 2 && func_02042de0() == 30 && mUnk_67c == 0) {
        b = func_02044ab4(100);
        if (b < func_02042db4()) {
            func_02042e3c(0);
            if (mUnk_65d) {
                mUnk_67c = func_02042d84();
                func_0203fd6c(45);
            } else {
                func_0203fd6c(44);
            }
            return 1;
        }
    }
    if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
        if (mUnk_4a4 == 30) {
            func_0203fd6c(46);
            return 1;
        }
        if (mUnk_682 == 0 && func_02042de0() == 19) {
            b = func_02044ab4(100);
            if (b < func_02042db4()) {
                func_0203fd6c(46);
                return 1;
            }
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_020380f4() {
    if (mUnk_4a0 == 0) {
        if (func_02040e50((Vec3 *) vfunc_76())) {
            return 1;
        }
    } else if (mUnk_4a0 == 2) {
        if (func_020043d8() == 0) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_020346f0::func_02038134(Vec3 *b) {
    s32 c;
    s32 d;

    switch (mUnk_61a) {
        case 0:
            func_0203fe8c();
            if (func_02038028()) {
                return;
            }
            if (func_020380f4()) {
                d = 30;
                if (mUnk_682 < d) {
                    mUnk_682 = d;
                }
                func_0203fd6c(2);
                return;
            }
            c = mUnk_4a4;
            if (c == 9 && mUnk_625 == 0) {
                func_02041724(0);
                mUnk_61a = 2;
                break;
            }
            if (c == 26) {
                func_02041724(5);
                mUnk_61a = 2;
                break;
            }
            if (c == 8) {
                func_0203a5d0();
                func_02041724(1);
                mUnk_61a = 2;
                break;
            }
            if (mUnk_4f4) {
                if (func_02041714() == 13 || func_02041714() == 12) {
                    func_02041724(14);
                    mUnk_61a = 1;
                    break;
                }
            }
            if (mUnk_4e0) {
                if (func_02041714() == 3) {
                    func_02041724(9);
                    mUnk_61a = 1;
                    break;
                }
            }
            if (mUnk_4d8) {
                if (func_02041714() == 1) {
                    func_02041724(7);
                    if (mUnk_625) {
                        func_020421ec();
                        mUnk_65d = 0;
                        func_020a5d28(data_020f4fb8, 0x205c);
                    }
                    mUnk_61a = 1;
                    break;
                }
            }
            func_02041724(0);
            if (mUnk_625) {
                func_02042e3c(1);
            }
            mUnk_61a = 2;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                func_02041724(0);
                if (mUnk_625) {
                    func_02042e3c(1);
                }
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_618 == 85) {
                mUnk_61c = 1;
            } else if (mUnk_678 == 1) {
                mUnk_678 = 2;
                mUnk_61c = mUnk_710;
            } else {
                mUnk_61c = func_020412c0();
            }
            mUnk_61a = 3;
        case 3:
            if (mUnk_61c == 0) {
                if (mUnk_671 == 0) {
                    func_0203fd6c(2);
                }
            } else if (mUnk_4a0 == 2) {
                if (func_020401ec(this)) {
                    func_0203fd6c(2);
                }
            }
            break;
    }
    if (mUnk_4a4 == 8) {
        func_0203a1e0(b, 0);
    } else {
        func_0203a99c(b);
    }
    if (mUnk_4a0 == 1) {
        func_02041490();
    }
}

static inline void func_0203a91c_inline(Vec3 *b, int c, int d) {
    s32 e;
    s32 f;

    if (d >= 0) {
        e = data_020df688[((((d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        e = -data_020df688[((((-d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    b->x = b->x + (-(c * e) >> 12);
    if (d < 0) {
        d = -d;
    }
    f = (((d << 16) / 0x6488) & 0xffff) >> 4;
    e = data_020df688[(f << 1) + 1];
    b->z = b->z + (-(c * e) >> 12);
}

void UnkStruct_020346f0::func_02038394() {
    s32 b;
    s32 c;
    Vec3 d;
    s32 f;
    s32 g;

    if (mUnk_4a0 == 2 && func_02042d58() == 48) {
        if (func_02040868(this, &d, &b, &c)) {
            f = vfunc_76()->x - d.x;
            g = vfunc_76()->z - d.z;
            f = func_0204487c(func_020c1b28(f, g));
            Vec3 h = d;
            func_0203a91c_inline(&h, 0xa000, f);
            mUnk_688 = h.x;
            mUnk_68c = h.y;
            mUnk_690 = h.z;
            func_02041458();
        }
    }
    if (mUnk_4a4 == 36 && mUnk_4a0 == 2 && mUnk_618 == 11) {
        mUnk_63a = 0;
    }
}
