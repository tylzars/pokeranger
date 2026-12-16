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
#include "main/code_020a5d28.h"
#include "main/code_020043d8.h"
#include "code_020c1b28.h"
#include "main/code_02040000.h"

#pragma thumb on

void func_02037e50(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    s32 d;

    switch (a->mUnk_61a) {
        case 0:
            func_0203fe8c(a);
            if (func_020380f4(a)) {
                d = 30;
                if (a->mUnk_682 < d) {
                    a->mUnk_682 = d;
                }
                func_0203fd6c(a, 2);
                break;
            }
            if (a->mUnk_4a4 == 22) {
                func_02041724(a, 13);
            } else {
                func_02041724(a, 12);
            }
            if (a->mUnk_618 == 86) {
                a->mUnk_61c = 1;
            } else if (a->mUnk_678 == 1) {
                a->mUnk_678 = 2;
                a->mUnk_61c = a->mUnk_710;
            } else {
                a->mUnk_61c = func_020412c0(a);
            }
            a->mUnk_61e = 0;
            a->mUnk_6c0 = a->mUnk_6bc;
            a->mUnk_6c4 = func_02042c94(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = func_02038ecc(a, func_02041378(a));
            if (b->y < 0) {
                if (b->y + a->vfunc_76()->y <= 0) {
                    b->y = 0;
                }
            }
            if (b->y > 0) {
                if (b->y + a->vfunc_76()->y > a->mUnk_6c4) {
                    b->y = 0;
                }
            }
            if (a->mUnk_4a0 == 1) {
                func_02041490(a);
                break;
            }
            if (a->mUnk_61c == 0 && a->mUnk_671 == 0) {
                func_0203fd6c(a, 2);
            }
            if (a->mUnk_655 == 0) {
                if (a->mUnk_4a4 != 2 && a->mUnk_4a4 != 18 && a->mUnk_4a4 != 19) {
                    d = 45;
                    if (a->mUnk_61c > d) {
                        a->mUnk_61e = a->mUnk_61e + 1;
                        if (a->mUnk_61e > 20) {
                            if (func_02044ab4(20) == 0) {
                                a->mUnk_61e = 0;
                                a->mUnk_6c0 = func_02044aa0(0x3244);
                            }
                        }
                    }
                    c = a->mUnk_6bc;
                    if (a->mUnk_6c0 != c) {
                        a->mUnk_6bc = func_0204487c(c + func_02044728(c, a->mUnk_6c0, func_02042b68(a)));
                        func_020415bc(a);
                    }
                }
            }
            break;
    }
}

int func_02038028(UnkStruct_020346f0 *a) {
    u32 b;

    if (a->mUnk_4a0 == 2 && func_02042de0(a) == 30 && a->mUnk_67c == 0) {
        b = func_02044ab4(100);
        if (b < func_02042db4(a)) {
            func_02042e3c(a, 0);
            if (a->mUnk_65d) {
                a->mUnk_67c = func_02042d84(a);
                func_0203fd6c(a, 45);
            } else {
                func_0203fd6c(a, 44);
            }
            return 1;
        }
    }
    if (a->mUnk_4a0 == 0 || a->mUnk_4a0 == 2) {
        if (a->mUnk_4a4 == 30) {
            func_0203fd6c(a, 46);
            return 1;
        }
        if (a->mUnk_682 == 0 && func_02042de0(a) == 19) {
            b = func_02044ab4(100);
            if (b < func_02042db4(a)) {
                func_0203fd6c(a, 46);
                return 1;
            }
        }
    }
    return 0;
}

int func_020380f4(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 0) {
        if (func_02040e50(a, (Vec3 *) a->vfunc_76())) {
            return 1;
        }
    } else if (a->mUnk_4a0 == 2) {
        if (func_020043d8(a) == 0) {
            return 1;
        }
    }
    return 0;
}

void func_02038134(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    s32 d;

    switch (a->mUnk_61a) {
        case 0:
            func_0203fe8c(a);
            if (func_02038028(a)) {
                return;
            }
            if (func_020380f4(a)) {
                d = 30;
                if (a->mUnk_682 < d) {
                    a->mUnk_682 = d;
                }
                func_0203fd6c(a, 2);
                return;
            }
            c = a->mUnk_4a4;
            if (c == 9 && a->mUnk_625 == 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 2;
                break;
            }
            if (c == 26) {
                func_02041724(a, 5);
                a->mUnk_61a = 2;
                break;
            }
            if (c == 8) {
                func_0203a5d0(a);
                func_02041724(a, 1);
                a->mUnk_61a = 2;
                break;
            }
            if (a->mUnk_4f4) {
                if (func_02041714(a) == 13 || func_02041714(a) == 12) {
                    func_02041724(a, 14);
                    a->mUnk_61a = 1;
                    break;
                }
            }
            if (a->mUnk_4e0) {
                if (func_02041714(a) == 3) {
                    func_02041724(a, 9);
                    a->mUnk_61a = 1;
                    break;
                }
            }
            if (a->mUnk_4d8) {
                if (func_02041714(a) == 1) {
                    func_02041724(a, 7);
                    if (a->mUnk_625) {
                        func_020421ec(a);
                        a->mUnk_65d = 0;
                        func_020a5d28(data_020f4fb8, 0x205c);
                    }
                    a->mUnk_61a = 1;
                    break;
                }
            }
            func_02041724(a, 0);
            if (a->mUnk_625) {
                func_02042e3c(a, 1);
            }
            a->mUnk_61a = 2;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
                func_02041724(a, 0);
                if (a->mUnk_625) {
                    func_02042e3c(a, 1);
                }
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_618 == 85) {
                a->mUnk_61c = 1;
            } else if (a->mUnk_678 == 1) {
                a->mUnk_678 = 2;
                a->mUnk_61c = a->mUnk_710;
            } else {
                a->mUnk_61c = func_020412c0(a);
            }
            a->mUnk_61a = 3;
        case 3:
            if (a->mUnk_61c == 0) {
                if (a->mUnk_671 == 0) {
                    func_0203fd6c(a, 2);
                }
            } else if (a->mUnk_4a0 == 2) {
                if (func_020401ec(a)) {
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
    if (a->mUnk_4a4 == 8) {
        func_0203a1e0(a, b, 0);
    } else {
        func_0203a99c(a, b);
    }
    if (a->mUnk_4a0 == 1) {
        func_02041490(a);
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

void func_02038394(UnkStruct_020346f0 *a) {
    s32 b;
    s32 c;
    Vec3 d;
    s32 f;
    s32 g;

    if (a->mUnk_4a0 == 2 && func_02042d58(a) == 48) {
        if (func_02040868(a, &d, &b, &c)) {
            f = a->vfunc_76()->x - d.x;
            g = a->vfunc_76()->z - d.z;
            f = func_0204487c(func_020c1b28(f, g));
            Vec3 h = d;
            func_0203a91c_inline(&h, 0xa000, f);
            a->mUnk_688 = h.x;
            a->mUnk_68c = h.y;
            a->mUnk_690 = h.z;
            func_02041458(a);
        }
    }
    if (a->mUnk_4a4 == 36 && a->mUnk_4a0 == 2 && a->mUnk_618 == 11) {
        a->mUnk_63a = 0;
    }
}
