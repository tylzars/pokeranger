#include "main/code_0203bb90.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fcf4.h"

#pragma thumb on

// non-matching: frame, regs, order: the load at +0x2b8 goes to r7 and the shifted value to r6, swapped from r6 / r7;
// the asrs #12 and the add of the stack word come after the first store and the stack words are read after them
u16 func_0203bb90(UnkStruct_020346f0 *a) {
    u32 b = func_02042db4(a);
    u32 c = *(u16 *) a->mUnk_682;
    if (a->mUnk_618 == 0) {
        b = 100;
        c = 0;
    } else if (a->mUnk_2f8->vfunc_42() == 0) {
        b = 0;
    }
    switch (func_02042de0(a)) {
        case 26:
            if (func_02040288(a) != 0) {
                if (func_02044ab4(100) < b) {
                    if (a->mUnk_678 == 0) {
                        a->mUnk_678 = 1;
                        a->mUnk_710 = func_02042d84(a);
                        return func_0203fcf4(a);
                    }
                    a->mUnk_678 = 0;
                }
            }
            break;
        case 27:
            if (func_02040288(a) != 0) {
                if (func_02044ab4(100) < b) {
                    a->mUnk_652 = 1;
                }
            }
            break;
    }
    if (c == 0) {
        if (func_02042de0(a) == 8) {
            if (func_02040288(a) != 0 && func_02044ab4(100) < b) {
                a->mUnk_680 = 1;
            } else {
                a->mUnk_680 = 2;
            }
        }
        if (b > func_02044ab4(100)) {
            if (func_02042de0(a) == 22) {
                return 11;
            }
            if (func_020043d8(a) != 0) {
                switch (func_02042de0(a)) {
                    case 1:
                        if (func_02040288(a) != 0) {
                            a->mUnk_670 = 1;
                            return 8;
                        }
                        break;
                    case 2:
                        if (func_02040288(a) != 0 && func_02040310(a) == 0) {
                            a->mUnk_670 = 1;
                            return 8;
                        }
                        break;
                    case 3:
                        if (func_02040288(a) != 0 && func_02040310(a) == 0) {
                            a->mUnk_670 = 1;
                            return 8;
                        }
                        return 10;
                    case 7:
                        if (func_02040288(a) != 0) {
                            return 12;
                        }
                        break;
                    case 23:
                        if (func_02040288(a) != 0) {
                            return 13;
                        }
                        break;
                    case 11:
                        if (func_02040288(a) != 0) {
                            return 32;
                        }
                        break;
                    case 6:
                        return 51;
                    case 15:
                        if (a->mUnk_632 == 0 && func_02040288(a) != 0) {
                            return 52;
                        }
                        break;
                    case 16:
                        if (func_02040288(a) != 0) {
                            return 53;
                        }
                        break;
                    case 17:
                        if (func_02040288(a) != 0) {
                            return 54;
                        }
                        break;
                    case 14:
                        return func_0203f704(a);
                    case 18:
                        if (func_02040288(a) != 0) {
                            return 34;
                        }
                        break;
                    case 12:
                        if (func_02040288(a) != 0) {
                            return 37;
                        }
                        break;
                    case 13:
                        if (func_02040288(a) != 0) {
                            return 38;
                        }
                        break;
                    case 5:
                        if (func_02040288(a) != 0) {
                            return 19;
                        }
                        break;
                    case 21:
                        if (func_02040288(a) != 0) {
                            return 87;
                        }
                        break;
                    case 9:
                        if (*(u16 *) &a->mUnk_680 == 0 && func_02040288(a) != 0) {
                            return 35;
                        }
                        break;
                    case 20:
                        if (func_02040288(a) != 0) {
                            return 39;
                        }
                        break;
                    case 24:
                        if (func_02040288(a) != 0) {
                            return 43;
                        }
                        break;
                    case 25:
                        if (func_02040288(a) != 0) {
                            s32 d = a->mUnk_6bc;
                            Vec3 *e = a->vfunc_76();
                            s32 h = e->x;
                            s32 i = e->y;
                            s32 j = e->z;
                            s32 f = func_02042d84(a) << 9;
                            s32 g;
                            if (d >= 0) {
                                g = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            } else {
                                g = -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            }
                            h += -(f * g) >> 12;
                            if (d < 0) {
                                d = -d;
                            }
                            f *= data_020df688[((((d << 16) / 0x6488 & 0xffff) >> 4) << 1) + 1];
                            a->mUnk_688 = h;
                            a->mUnk_68c = i;
                            a->mUnk_690 = j + (-f >> 12);
                            return 14;
                        }
                        break;
                    case 28:
                        if (func_02040288(a) != 0) {
                            return 105;
                        }
                        break;
                    case 29:
                        if (a->mUnk_623 == 0 && func_02040288(a) != 0) {
                            return 88;
                        }
                        break;
                }
            }
        }
    }
    return 0;
}
