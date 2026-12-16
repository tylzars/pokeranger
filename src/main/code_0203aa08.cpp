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

int func_0203aa08(UnkStruct_020346f0 *a) {
    s32 b;

    switch (func_02042d58(a)) {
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
            if (a->mUnk_618 == 0) {
                break;
            }
        case 4:
        case 5:
            a->mUnk_671 = 1;
            break;
        default:
            b = func_0203fcf4(a);
            if (b == 5 || a->vfunc_76()->y == 0) {
                func_0203fd6c(a, (u16) b);
                return 1;
            }
            break;
    }
    return 0;
}

int func_0203aabc(UnkStruct_020346f0 *a) {
    switch (func_02042d58(a)) {
        case 46:
            if (a->mUnk_618 != 22) {
                a->mUnk_669 = 0;
                a->mUnk_710 = 0;
                func_0203fd6c(a, 22);
                return 1;
            }
            break;
        case 47:
            if (a->mUnk_618 != 22) {
                a->mUnk_669 = 1;
                a->mUnk_710 = 0;
                func_0203fd6c(a, 22);
                return 1;
            }
            break;
        case 41:
            if (a->mUnk_618 != 23) {
                func_0203fd6c(a, 23);
                return 1;
            }
            break;
        case 49:
            if (a->mUnk_618 != 24) {
                func_0203fd6c(a, 24);
                return 1;
            }
            break;
        case 32:
            if (a->mUnk_618 != 8) {
                func_0203fd6c(a, 8);
                return 1;
            }
            break;
        case 36:
            if (a->mUnk_618 != 12) {
                func_0203fd6c(a, 12);
                return 1;
            }
            break;
        case 35:
            if (a->mUnk_618 != 51) {
                func_0203fd6c(a, 51);
                return 1;
            }
            break;
        case 39:
            if (a->mUnk_618 != 76) {
                func_0203fd6c(a, 76);
                return 1;
            }
            break;
        case 38:
            if (a->mUnk_618 != 77) {
                func_0203fd6c(a, 77);
                return 1;
            }
            break;
    }
    return 0;
}

int func_0203abd4(UnkStruct_020346f0 *a) {
    if (func_02042d58(a) == 50 && a->mUnk_618 != 28) {
        func_0203fd6c(a, 28);
        return 1;
    }
    return 0;
}

int func_0203abfc(UnkStruct_020346f0 *a) {
    Vec3 *b;

    switch (func_02042d58(a)) {
        case 44:
            if (a->mUnk_618 != 25) {
                a->mUnk_666 = 1;
                func_0203fd6c(a, 25);
                return 1;
            }
            break;
        case 45:
            if (a->mUnk_618 != 25) {
                a->mUnk_666 = 0;
                func_0203fd6c(a, 25);
                return 1;
            }
            break;
        case 33:
            if (a->vfunc_76()->y == 0) {
                if (a->mUnk_618 != 25 && a->mUnk_618 != 29) {
                    if (a->mUnk_682 == 0) {
                        func_0203fd6c(a, 29);
                    } else {
                        func_0203fd6c(a, 25);
                    }
                    return 1;
                }
            }
            break;
        case 51:
            if (a->mUnk_618 != 17) {
                b = func_02044934();
                a->mUnk_688 = b->x;
                a->mUnk_68c = b->y;
                a->mUnk_690 = b->z;
                func_0203fd6c(a, 17);
                return 1;
            }
            break;
        case 55:
            if (a->mUnk_618 != 27) {
                func_0203fd6c(a, 27);
                return 1;
            }
            break;
        case 59:
            if (a->mUnk_618 != 54) {
                func_0203fd6c(a, 54);
                return 1;
            }
            break;
        case 60:
            if (a->mUnk_618 != 43) {
                func_0203fd6c(a, 43);
                return 1;
            }
            break;
    }
    return 0;
}

int func_0203ad30(UnkStruct_020346f0 *a) {
    int b;

    if (func_02042d58(a) == 37 && a->mUnk_682 == 0) {
        b = func_0203f9d0(a);
        if (b != 0) {
            func_0203fd6c(a, b);
            return 1;
        }
    }
    return 0;
}

int func_0203ad64(UnkStruct_020346f0 *a, int b) {
    s32 c;
    s32 d;
    s32 e;
    Vec3 f;
    Vec3 g;
    Vec3 *p;

    a->mUnk_671 = 0;
    c = func_02040258(a);
    if (c != 0 && func_0203ad30(a)) {
        return 1;
    }
    if (c != 0 && func_020413f0(a, func_02041540(a)) != 0) {
        c = func_02041210(a);
        d = 1;
        if (a->mUnk_66b == 0) {
            p = a->vfunc_76();
            f.x = p->x;
            f.y = p->y;
            f.z = p->z;
            if (func_02041110(a, &f) == 0) {
                d = 0;
            }
            p = func_02044934();
            g.x = p->x;
            g.y = p->y;
            g.z = p->z;
            if (func_02041110(a, &g) == 0) {
                d = 0;
            }
        }
        if (d != 0 && c < func_02043d44(a)) {
            if (b != 0) {
                func_02041490(a);
            }
            if (func_02042de0(a) == 8 && a->mUnk_680 == 1) {
                e = 1;
            } else {
                e = 0;
            }
            if (a->mUnk_65d == 0 && a->mUnk_655 == 0 && e == 0) {
                a->mUnk_655 = 1;
                func_02042794(a);
            }
            d = func_02043d84(a);
            if (c < d) {
                if (func_0203abfc(a)) {
                    return 1;
                }
            }
            if (a->mUnk_682 == 0) {
                if (func_0203abd4(a)) {
                    return 1;
                }
                if (c < d) {
                    if (func_0203aabc(a)) {
                        return 1;
                    }
                }
                if (func_0203aa08(a)) {
                    return 1;
                }
            }
        } else {
            a->mUnk_655 = 0;
        }
    } else {
        a->mUnk_655 = 0;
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

int func_0203aec8(UnkStruct_020346f0 *a, int b, Vec3 *c, int d) {
    Vec3 f;
    Vec3 *p;
    s32 e;
    s32 g;

    switch (func_02042d58(a)) {
        case 32:
            e = func_0203fc18(a);
            if (e != 0) {
                if (func_02040288(a) != 0) {
                    a->mUnk_670 = 1;
                    a->mUnk_6bc = d;
                    func_02041624(a, func_02044854(d));
                    func_0203fd6c(a, e);
                    return 1;
                }
            }
            break;
        case 36:
            if (a->mUnk_618 != 12) {
                if (func_02040288(a) != 0) {
                    func_02041624(a, func_02044854(d));
                    func_0203fd6c(a, 12);
                    return 1;
                }
            }
            break;
        case 54:
            if (a->mUnk_618 != 13) {
                if (func_02040288(a) != 0) {
                    func_02041624(a, func_02044854(d));
                    func_0203fd6c(a, 13);
                    return 1;
                }
            }
            break;
        case 46:
            if (a->mUnk_618 != 22) {
                a->mUnk_688 = c->x;
                a->mUnk_68c = c->y;
                a->mUnk_690 = c->z;
                a->mUnk_669 = 0;
                a->mUnk_710 = 0;
                func_0203fd6c(a, 22);
                return 1;
            }
            break;
        case 47:
            if (a->mUnk_618 != 22) {
                if (a->mUnk_626 == 0 || a->mUnk_65d == 0) {
                    a->mUnk_688 = c->x;
                    a->mUnk_68c = c->y;
                    a->mUnk_690 = c->z;
                    a->mUnk_669 = 1;
                    a->mUnk_710 = func_02042d28(a);
                    func_0203fd6c(a, 22);
                    return 1;
                }
            }
            break;
        case 49:
            if (a->mUnk_618 != 24) {
                if (a->mUnk_626 == 0 || a->mUnk_65d == 0) {
                    a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
                    a->mUnk_6bc = d;
                    func_02041624(a, func_02044854(d));
                    func_020426a4(a);
                    a->mUnk_688 = c->x;
                    a->mUnk_68c = c->y;
                    a->mUnk_690 = c->z;
                    func_0203fd6c(a, 24);
                    return 1;
                }
            }
            break;
        case 41:
            if (a->mUnk_618 != 23) {
                a->mUnk_688 = c->x;
                a->mUnk_68c = c->y;
                a->mUnk_690 = c->z;
                func_0203fd6c(a, 23);
                return 1;
            }
            break;
        case 35:
            if (a->mUnk_618 != 51) {
                a->mUnk_688 = c->x;
                a->mUnk_68c = c->y;
                a->mUnk_690 = c->z;
                func_0203fd6c(a, 51);
                return 1;
            }
            break;
        case 42:
            a->mUnk_666 = 1;
            a->mUnk_667 = 1;
            a->mUnk_710 = func_02042d28(a);
            func_0203fd6c(a, 84);
            return 1;
        case 43:
            a->mUnk_666 = 0;
            a->mUnk_667 = 1;
            a->mUnk_710 = func_02042d28(a);
            func_0203fd6c(a, 84);
            return 1;
        case 56:
            if (a->mUnk_632 == 0) {
                if (a->mUnk_618 != 52) {
                    if (func_02040288(a) != 0) {
                        func_0203fd6c(a, 52);
                        return 1;
                    }
                }
            }
            break;
        case 63:
            if (a->mUnk_618 != 14) {
                if (func_02040288(a) != 0) {
                    a->mUnk_6bc = d;
                    func_02041624(a, func_02044854(d));
                    g = func_02042d84(a) << 9;
                    if (b > g) {
                        g = b;
                    }
                    p = a->vfunc_76();
                    f.x = p->x;
                    f.y = p->y;
                    f.z = p->z;
                    func_0203a91c_inline(&f, g, d);
                    a->mUnk_688 = f.x;
                    a->mUnk_68c = f.y;
                    a->mUnk_690 = f.z;
                    func_0203fd6c(a, 14);
                    return 1;
                }
            }
            break;
        case 57:
            if (a->mUnk_618 != 32) {
                if (func_02040288(a) != 0) {
                    func_0203fd6c(a, 32);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

int func_0203b294(UnkStruct_020346f0 *a, Vec3 *b) {
    int c;

    switch (func_02042d58(a)) {
        case 44:
            if (a->mUnk_618 != 25) {
                a->mUnk_666 = 1;
                func_0203fd6c(a, 25);
                return 1;
            }
            break;
        case 45:
            if (a->mUnk_618 != 25) {
                a->mUnk_666 = 0;
                func_0203fd6c(a, 25);
                return 1;
            }
            break;
        case 51:
            if (a->mUnk_618 != 17) {
                a->mUnk_688 = b->x;
                a->mUnk_68c = b->y;
                a->mUnk_690 = b->z;
                func_0203fd6c(a, 17);
                return 1;
            }
            break;
        case 40:
            c = func_0203f6b0(a);
            if (c != 0) {
                func_0203fd6c(a, c);
                return 1;
            }
            break;
        case 55:
            if (a->mUnk_618 != 27) {
                func_0203fd6c(a, 27);
                return 1;
            }
            break;
        case 59:
            if (a->mUnk_618 != 54) {
                func_0203fd6c(a, 54);
                return 1;
            }
            break;
        case 60:
            if (a->mUnk_618 != 43) {
                func_0203fd6c(a, 43);
                return 1;
            }
            break;
    }
    return 0;
}

int func_0203b3a0(UnkStruct_020346f0 *a, int b) {
    if (func_02042d58(a) == 34 && b < (a->mUnk_4b8->mUnk_04 << 9)) {
        func_0203fd6c(a, 20);
        return 1;
    }
    return 0;
}

void func_0203b3d4(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *b;
    Vec3 c;
    Vec3 *p;

    if (a->mUnk_63a != 0) {
        a->mUnk_63a = 0;
        for (b = a->mUnk_48c->mUnk_00; b != 0; b = b->mUnk_490) {
            if (b != a && (b->mUnk_418 & 0x10) != 0) {
                p = a->vfunc_76();
                c.x = p->x;
                c.y = p->y;
                c.z = p->z;
                func_02043a78(b, &c);
            }
        }
    }
}

int func_0203b440(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (func_02042d08(a)) {
        case 51:
            if (a->mUnk_618 != 17) {
                if (a->mUnk_63a > func_02042ce8(a)) {
                    a->mUnk_688 = b->x;
                    a->mUnk_68c = b->y;
                    a->mUnk_690 = b->z;
                    a->mUnk_63a = 0;
                    func_0203fd6c(a, 17);
                    return 1;
                }
            }
            break;
        case 65:
            if (a->mUnk_618 != 56) {
                if (a->mUnk_63a > func_02042ce8(a)) {
                    a->mUnk_63a = 0;
                    func_0203fd6c(a, 56);
                    return 1;
                }
            }
            break;
        case 66:
            if (a->mUnk_618 != 49) {
                if (a->mUnk_63a > func_02042ce8(a)) {
                    a->mUnk_63a = 0;
                    func_0203fd6c(a, 49);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

int func_0203b500(UnkStruct_020346f0 *a) {
    int b;

    if (func_02042d58(a) == 62 && a->mUnk_618 != 55) {
        b = func_0203e81c(a);
        if (b != 0) {
            func_0203fd6c(a, b);
            return 1;
        }
    }
    return 0;
}
