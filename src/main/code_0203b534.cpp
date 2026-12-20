#include "main/code_0203b534.h"
#include "main/code_0203aa08.h"
#include "main/code_02040018.h"
#include "main/code_0203b000.h"
#include "main/code_0203a000.h"
#include "main/code_0203f000.h"
#include "main/code_02043000.h"
#include "main/code_02041000.h"
#include "main/code_02041210.h"
#include "main/code_0204124c.h"
#include "main/code_02042d84.h"
#include "main/code_02043d44.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020310fc.h"
#include "main/code_02044ab4.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on

int func_0203b534(UnkStruct_020346f0 *a) {
    int c;
    int d;
    int e;
    UnkStruct_020346f0 *p;
    if (func_02040288(a) != 0) {
        c = 0;
        d = 0;
        e = 0;
        for (p = a->mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
            if (p != a && (p->mUnk_418 & 0x10) != 0 && p->mUnk_4a0 == 2 && p->mUnk_632 != 0) {
                int f = a->vfunc_7();
                if (f == p->vfunc_7()) {
                    c++;
                    if (p->mUnk_618 != 0x34) {
                        d++;
                        if (func_02040288(p) != 0) {
                            e++;
                        }
                    }
                }
            }
        }
        if (a->mUnk_684 == 0 && d >= 1 && c == e) {
            for (p = a->mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != a && (p->mUnk_418 & 0x10) != 0 && p->mUnk_4a0 == 2 && p->mUnk_632 != 0) {
                    int g = a->vfunc_7();
                    if (g == p->vfunc_7()) {
                        if (p->mUnk_618 != 0x34) {
                            func_02043af4(p);
                        }
                    }
                }
            }
            func_02043af4(a);
            return 1;
        }
        if (c == 0 && a->mUnk_618 != 0x34) {
            func_0203fd6c(a, 0x34);
            return 1;
        }
    }
    return 0;
}

int func_0203b658(UnkStruct_020346f0 *a) {
    Vec3 v;
    s32 c;
    s32 d;
    if (a->mUnk_2f8->vfunc_42() == 0) {
        return 0;
    }
    if (func_02040258(a) == 0) {
        return 0;
    }
    if (a->vfunc_4() == 0x8e && a->mUnk_632 == 0) {
        if (func_0203b534(a) != 0) {
            return 1;
        }
    }
    if (a->mUnk_682 == 0) {
        if (func_0203b500(a) != 0) {
            return 1;
        }
    }
    if (func_02040868(a, &v, &c, &d) != 0) {
        if (func_0203b440(a, &v) != 0) {
            return 1;
        }
        if (func_0203b3a0(a, d) != 0) {
            return 1;
        }
        if (d < func_02043d44(a)) {
            if (func_020413f0(a, c) != 0) {
                if (func_0203b294(a, &v) != 0) {
                    return 1;
                }
                if (a->mUnk_682 == 0) {
                    if (func_0203aec8(a, d, &v, c) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

int func_0203b740(UnkStruct_020346f0 *a) {
    s32 b;
    s32 c;
    Vec3 *p;
    Vec3 *q;
    if (data_020f18ac->mUnk_7468 != 0 || a->mUnk_464 != 0 || a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        if (a->mUnk_623 != 0 || a->vfunc_76()->y <= 0) {
            if (a->mUnk_618 != 1) {
                func_0203fe8c(a);
                func_0203fd6c(a, 1);
            }
            return 1;
        }
    }
    b = a->mUnk_694.x;
    c = a->mUnk_694.z;
    p = a->vfunc_76();
    q = a->vfunc_76();
    b = func_020446f0(p->x - b, q->z - c);
    if (a->mUnk_661 != 0 && a->mUnk_662 != 0) {
        if (b <= func_02041210(a)) {
            a->mUnk_661 = 0;
        }
    }
    if (a->mUnk_661 == 0 && b > 0x1800) {
        if (b > func_02043d44(a)) {
            a->mUnk_2b6 = 2;
            a->mUnk_652 = 1;
        }
        if (a->mUnk_618 != 3) {
            func_0203fd6c(a, 3);
            return 1;
        }
    } else {
        if (a->mUnk_661 == 0 && a->mUnk_662 == 0) {
            a->mUnk_661 = 1;
        }
        a->mUnk_2b6 = 1;
        a->mUnk_652 = 0;
    }
    return 0;
}

// non-matching: regs, sched: the mask in the ands pair at +0x1c is r3, not r5 (movs r5, #3), and the first operand is
// r4, not r2; no push of r5 and no sub sp, #4; 4 bytes smaller
int func_0203b884(UnkStruct_020346f0 *a, int b) {
    int r = 0;
    switch (a->mUnk_4a0) {
        case 0:
            if ((a->mUnk_4b4 & 3) != (a->mUnk_620 & 3)) {
                return r;
            }
            r = func_0203ad64(a, b);
            break;
        case 1:
            if ((a->mUnk_4b4 & 3) != (a->mUnk_620 & 3)) {
                return r;
            }
            r = func_0203b740(a);
            break;
        case 2:
            if ((a->mUnk_4b4 & 3) != (a->mUnk_620 & 3)) {
                return r;
            }
            r = func_0203b658(a);
            break;
    }
    return r;
}

int func_0203b908(UnkStruct_020346f0 *a) {
    u32 b = func_02042db4(a);
    u32 c;
    if (func_02044ab4(100) < b) {
        switch (func_02042de0(a)) {
            case 26:
                if (a->mUnk_678 == 0) {
                    a->mUnk_678 = 1;
                    a->mUnk_710 = func_02042d84(a);
                    return (u16) func_0203fcf4(a);
                }
                a->mUnk_678 = 0;
                break;
            case 27:
                a->mUnk_652 = 1;
                break;
            case 14:
                return func_0203f704(a);
            case 9:
                if (a->mUnk_680 == 0) {
                    return 35;
                }
                break;
            case 11:
                return 32;
            case 10: {
                s32 d = func_02041210(a);
                if (d < func_02043d44(a)) {
                    if ((s32) a->mUnk_672 > 0) {
                        d = func_0204115c(a);
                        if (d > 0x2000) {
                            if (d < func_02043d44(a)) {
                                return 40;
                            }
                        }
                    }
                }
            } break;
            case 18:
                return 34;
            case 12:
                return 37;
            case 13:
                return 38;
            case 4: {
                s32 d = func_0204115c(a);
                if (d > func_02043d84(a)) {
                    Vec3 *e = &a->mUnk_5f8;
                    a->mUnk_688 = e->x;
                    a->mUnk_68c = e->y;
                    a->mUnk_690 = e->z;
                    a->mUnk_653 = 1;
                    a->mUnk_652 = 1;
                    return 3;
                }
            } break;
            case 5:
                return 19;
            case 1:
                return 8;
            case 7:
                return 12;
            case 6:
                return 51;
            case 15:
                if (a->mUnk_632 == 0) {
                    return 52;
                }
                break;
            case 16:
                return 53;
            case 17:
                return 54;
            case 24:
                return 43;
        }
    }
    c = func_02042bb8(a);
    if (c != 0 && func_02044ab4(100) < c) {
        Vec3 *p = func_02044934();
        Vec3 *q = func_02044934();
        s32 d = func_020446f0(p->x - a->mUnk_5f8.x, q->z - a->mUnk_5f8.z);
        if (d < func_0204124c(a)) {
            int r = func_0203f6b0(a);
            if (r != 0) {
                return r;
            }
        }
    }
    if (a->mUnk_4b8->mUnk_14 != 0) {
        if (func_02044ab4(100) < b) {
            return 41;
        }
    }
    func_020312d8(a);
    return 0;
}

void func_0203bb00(UnkStruct_020346f0 *a) {
    int b;
    if (a->mUnk_682 == 0) {
        b = func_0203b908(a);
        if (b == 0) {
            b = 3;
        }
    } else {
        b = 3;
    }
    if ((a->mUnk_4a4 == 32 || a->mUnk_4a4 == 35) && b == 3) {
        b = 4;
    }
    func_0203fd6c(a, b);
}
