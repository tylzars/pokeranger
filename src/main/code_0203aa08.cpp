#include "main/code_0203aa08.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_02041210.h"
#include "main/code_020414fc.h"
#include "main/code_02041000.h"
#include "main/code_020413cc.h"
#include "main/code_020043d8.h"
#include "main/code_02041624.h"
#include "main/code_020319dc.h"
#include "main/code_020426a4.h"
#include "main/code_02042000.h"
#include "main/code_02042d84.h"
#include "main/code_02043d44.h"
#include "main/code_02044844.h"
#include "main/code_02044934.h"
#include "main/code_0203e000.h"
#include "main/code_0203f000.h"
#include "main/code_02043000.h"
#include "main/code_02044000.h"

#pragma thumb on

int UnkStruct_020346f0::func_0203aa08() {
    s32 b;

    switch (func_02042d58()) {
        case 32:
        case 33:
        case 36:
        case 39:
        case 41:
        case 44:
        case 45:
        case 46:
        case 47:
        case 49:
            if (func_02044920() > 300) {
                break;
            }
            if (mUnk_618 == 0) {
                break;
            }
        case 4:
        case 5:
            mUnk_671 = 1;
            break;
        default:
            b = func_0203fcf4();
            if (b == 5 || vfunc_76()->y == 0) {
                func_0203fd6c((u16) b);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203aabc() {
    switch (func_02042d58()) {
        case 46:
            if (mUnk_618 != 22) {
                mUnk_669 = 0;
                mUnk_710 = 0;
                func_0203fd6c(22);
                return 1;
            }
            break;
        case 47:
            if (mUnk_618 != 22) {
                mUnk_669 = 1;
                mUnk_710 = 0;
                func_0203fd6c(22);
                return 1;
            }
            break;
        case 41:
            if (mUnk_618 != 23) {
                func_0203fd6c(23);
                return 1;
            }
            break;
        case 49:
            if (mUnk_618 != 24) {
                func_0203fd6c(24);
                return 1;
            }
            break;
        case 32:
            if (mUnk_618 != 8) {
                func_0203fd6c(8);
                return 1;
            }
            break;
        case 36:
            if (mUnk_618 != 12) {
                func_0203fd6c(12);
                return 1;
            }
            break;
        case 35:
            if (mUnk_618 != 51) {
                func_0203fd6c(51);
                return 1;
            }
            break;
        case 39:
            if (mUnk_618 != 76) {
                func_0203fd6c(76);
                return 1;
            }
            break;
        case 38:
            if (mUnk_618 != 77) {
                func_0203fd6c(77);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203abd4() {
    if (func_02042d58() == 50 && mUnk_618 != 28) {
        func_0203fd6c(28);
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203abfc() {
    Vec3 *b;

    switch (func_02042d58()) {
        case 44:
            if (mUnk_618 != 25) {
                mUnk_666 = 1;
                func_0203fd6c(25);
                return 1;
            }
            break;
        case 45:
            if (mUnk_618 != 25) {
                mUnk_666 = 0;
                func_0203fd6c(25);
                return 1;
            }
            break;
        case 33:
            if (vfunc_76()->y == 0) {
                if (mUnk_618 != 25 && mUnk_618 != 29) {
                    if (mUnk_682 == 0) {
                        func_0203fd6c(29);
                    } else {
                        func_0203fd6c(25);
                    }
                    return 1;
                }
            }
            break;
        case 51:
            if (mUnk_618 != 17) {
                b = func_02044934();
                mUnk_688 = b->x;
                mUnk_68c = b->y;
                mUnk_690 = b->z;
                func_0203fd6c(17);
                return 1;
            }
            break;
        case 55:
            if (mUnk_618 != 27) {
                func_0203fd6c(27);
                return 1;
            }
            break;
        case 59:
            if (mUnk_618 != 54) {
                func_0203fd6c(54);
                return 1;
            }
            break;
        case 60:
            if (mUnk_618 != 43) {
                func_0203fd6c(43);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203ad30() {
    int b;

    if (func_02042d58() == 37 && mUnk_682 == 0) {
        b = func_0203f9d0();
        if (b != 0) {
            func_0203fd6c(b);
            return 1;
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_0203ad64(int b) {
    s32 c;
    s32 d;
    s32 e;
    Vec3 f;
    Vec3 g;
    Vec3 *p;

    mUnk_671 = 0;
    c = func_02040258(this);
    if (c != 0 && func_0203ad30()) {
        return 1;
    }
    if (c != 0 && func_020413f0(func_02041540()) != 0) {
        c = func_02041210();
        d = 1;
        if (mUnk_66b == 0) {
            p = vfunc_76();
            f.x = p->x;
            f.y = p->y;
            f.z = p->z;
            if (func_02041110(&f) == 0) {
                d = 0;
            }
            p = func_02044934();
            g.x = p->x;
            g.y = p->y;
            g.z = p->z;
            if (func_02041110(&g) == 0) {
                d = 0;
            }
        }
        if (d != 0 && c < func_02043d44()) {
            if (b != 0) {
                func_02041490();
            }
            if (func_02042de0() == 8 && mUnk_680 == 1) {
                e = 1;
            } else {
                e = 0;
            }
            if (mUnk_65d == 0 && mUnk_655 == 0 && e == 0) {
                mUnk_655 = 1;
                func_02042794();
            }
            d = func_02043d84();
            if (c < d) {
                if (func_0203abfc()) {
                    return 1;
                }
            }
            if (mUnk_682 == 0) {
                if (func_0203abd4()) {
                    return 1;
                }
                if (c < d) {
                    if (func_0203aabc()) {
                        return 1;
                    }
                }
                if (func_0203aa08()) {
                    return 1;
                }
            }
        } else {
            mUnk_655 = 0;
        }
    } else {
        mUnk_655 = 0;
    }
    return 0;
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

int UnkStruct_020346f0::func_0203aec8(int b, Vec3 *c, int d) {
    Vec3 f;
    Vec3 *p;
    s32 e;
    s32 g;

    switch (func_02042d58()) {
        case 32:
            e = func_0203fc18();
            if (e != 0) {
                if (func_02040288(this) != 0) {
                    mUnk_670 = 1;
                    mUnk_6bc = d;
                    func_02041624(func_02044854(d));
                    func_0203fd6c(e);
                    return 1;
                }
            }
            break;
        case 36:
            if (mUnk_618 != 12) {
                if (func_02040288(this) != 0) {
                    func_02041624(func_02044854(d));
                    func_0203fd6c(12);
                    return 1;
                }
            }
            break;
        case 54:
            if (mUnk_618 != 13) {
                if (func_02040288(this) != 0) {
                    func_02041624(func_02044854(d));
                    func_0203fd6c(13);
                    return 1;
                }
            }
            break;
        case 46:
            if (mUnk_618 != 22) {
                mUnk_688 = c->x;
                mUnk_68c = c->y;
                mUnk_690 = c->z;
                mUnk_669 = 0;
                mUnk_710 = 0;
                func_0203fd6c(22);
                return 1;
            }
            break;
        case 47:
            if (mUnk_618 != 22) {
                if (mUnk_626 == 0 || mUnk_65d == 0) {
                    mUnk_688 = c->x;
                    mUnk_68c = c->y;
                    mUnk_690 = c->z;
                    mUnk_669 = 1;
                    mUnk_710 = func_02042d28();
                    func_0203fd6c(22);
                    return 1;
                }
            }
            break;
        case 49:
            if (mUnk_618 != 24) {
                if (mUnk_626 == 0 || mUnk_65d == 0) {
                    mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
                    mUnk_6bc = d;
                    func_02041624(func_02044854(d));
                    func_020426a4();
                    mUnk_688 = c->x;
                    mUnk_68c = c->y;
                    mUnk_690 = c->z;
                    func_0203fd6c(24);
                    return 1;
                }
            }
            break;
        case 41:
            if (mUnk_618 != 23) {
                mUnk_688 = c->x;
                mUnk_68c = c->y;
                mUnk_690 = c->z;
                func_0203fd6c(23);
                return 1;
            }
            break;
        case 35:
            if (mUnk_618 != 51) {
                mUnk_688 = c->x;
                mUnk_68c = c->y;
                mUnk_690 = c->z;
                func_0203fd6c(51);
                return 1;
            }
            break;
        case 42:
            mUnk_666 = 1;
            mUnk_667 = 1;
            mUnk_710 = func_02042d28();
            func_0203fd6c(84);
            return 1;
        case 43:
            mUnk_666 = 0;
            mUnk_667 = 1;
            mUnk_710 = func_02042d28();
            func_0203fd6c(84);
            return 1;
        case 56:
            if (mUnk_632 == 0) {
                if (mUnk_618 != 52) {
                    if (func_02040288(this) != 0) {
                        func_0203fd6c(52);
                        return 1;
                    }
                }
            }
            break;
        case 63:
            if (mUnk_618 != 14) {
                if (func_02040288(this) != 0) {
                    mUnk_6bc = d;
                    func_02041624(func_02044854(d));
                    g = func_02042d84() << 9;
                    if (b > g) {
                        g = b;
                    }
                    p = vfunc_76();
                    f.x = p->x;
                    f.y = p->y;
                    f.z = p->z;
                    func_0203a91c_inline(&f, g, d);
                    mUnk_688 = f.x;
                    mUnk_68c = f.y;
                    mUnk_690 = f.z;
                    func_0203fd6c(14);
                    return 1;
                }
            }
            break;
        case 57:
            if (mUnk_618 != 32) {
                if (func_02040288(this) != 0) {
                    func_0203fd6c(32);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b294(Vec3 *b) {
    int c;

    switch (func_02042d58()) {
        case 44:
            if (mUnk_618 != 25) {
                mUnk_666 = 1;
                func_0203fd6c(25);
                return 1;
            }
            break;
        case 45:
            if (mUnk_618 != 25) {
                mUnk_666 = 0;
                func_0203fd6c(25);
                return 1;
            }
            break;
        case 51:
            if (mUnk_618 != 17) {
                mUnk_688 = b->x;
                mUnk_68c = b->y;
                mUnk_690 = b->z;
                func_0203fd6c(17);
                return 1;
            }
            break;
        case 40:
            c = func_0203f6b0();
            if (c != 0) {
                func_0203fd6c(c);
                return 1;
            }
            break;
        case 55:
            if (mUnk_618 != 27) {
                func_0203fd6c(27);
                return 1;
            }
            break;
        case 59:
            if (mUnk_618 != 54) {
                func_0203fd6c(54);
                return 1;
            }
            break;
        case 60:
            if (mUnk_618 != 43) {
                func_0203fd6c(43);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b3a0(int b) {
    if (func_02042d58() == 34 && b < (mUnk_4b8->mUnk_04 << 9)) {
        func_0203fd6c(20);
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_0203b3d4() {
    UnkStruct_020346f0 *b;
    Vec3 c;
    Vec3 *p;

    if (mUnk_63a != 0) {
        mUnk_63a = 0;
        for (b = mUnk_48c->mUnk_00; b != 0; b = b->mUnk_490) {
            if (b != this && (b->mUnk_418 & 0x10) != 0) {
                p = vfunc_76();
                c.x = p->x;
                c.y = p->y;
                c.z = p->z;
                b->func_02043a78(&c);
            }
        }
    }
}

int UnkStruct_020346f0::func_0203b440(Vec3 *b) {
    switch (func_02042d08()) {
        case 51:
            if (mUnk_618 != 17) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_688 = b->x;
                    mUnk_68c = b->y;
                    mUnk_690 = b->z;
                    mUnk_63a = 0;
                    func_0203fd6c(17);
                    return 1;
                }
            }
            break;
        case 65:
            if (mUnk_618 != 56) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    func_0203fd6c(56);
                    return 1;
                }
            }
            break;
        case 66:
            if (mUnk_618 != 49) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    func_0203fd6c(49);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b500() {
    int b;

    if (func_02042d58() == 62 && mUnk_618 != 55) {
        b = func_0203e81c();
        if (b != 0) {
            func_0203fd6c(b);
            return 1;
        }
    }
    return 0;
}
