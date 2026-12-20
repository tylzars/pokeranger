#include "main/code_020384c8.h"
#include "main/code_0203041c.h"
#include "main/code_02038000.h"
#include "main/code_0203d000.h"
#include "main/code_02041000.h"
#include "main/code_02042000.h"
#include "main/code_020415d8.h"
#include "main/code_0204fe90.h"
#include "main/code_02042acc.h"
#include "main/code_020426a4.h"
#include "main/code_02041714.h"
#include "main/code_02041584.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203a618.h"
#include "main/code_02042e7c.h"
#include "main/code_02042b8c.h"

#pragma thumb on

// non-matching: frame, regs, order: loop counter is r6 and the func_0204487c result r4 vs counter r4 and result r6,
// spill slots sp+4/sp+8 swapped; the mUnk_694 stores load x, y, z one by one vs y and z loaded first
void func_020384c8(UnkStruct_020346f0 *a, Vec3 *b) {
    int c;
    int d;
    s32 e;
    s32 f;
    s32 g;
    int i;
    Vec3 q;
    Vec3 w;
    func_02038394(a);
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_6bc = func_02044844(func_020415d8(a));
            a->mUnk_654 = 0;
            if (a->mUnk_618 != 101) {
                if (a->mUnk_4a0 == 1) {
                    if (data_020f18c8->vfunc_66()) {
                        Unk0204fe90 *m = (Unk0204fe90 *) a->mUnk_2f8;
                        if (func_0204fe90(m, a->vfunc_76(), -32, -32)) {
                            func_0203fd6c(a, 4);
                            return;
                        }
                    }
                }
                if (a->mUnk_653 == 0 && a->mUnk_4a0 != 1) {
                    func_02040518(a);
                }
            }
            if (a->mUnk_618 == 11) {
                func_020426a4(a);
                func_02042e7c(a);
                func_02042acc(a);
            }
            a->mUnk_653 = 0;
            a->mUnk_61a = func_02042b5c(a) ? 2 : 10;
            if (a->mUnk_654 != 0) {
                a->mUnk_61a = 20;
            }
            if (a->mUnk_4a4 == 9) {
                if (a->mUnk_625 != 0) {
                    if (a->mUnk_4d4 != 0) {
                        if (func_02041714(a) == 0) {
                            func_02041724(a, 6);
                            a->mUnk_61a = 1;
                        }
                    }
                    func_02042e3c(a, 0);
                    func_020421ec(a);
                    func_020a5d28(data_020f4fb8, 0x205c);
                }
            } else if (a->mUnk_623 != 0) {
                if (a->mUnk_4f8 != 0 && func_02041714(a) != 13) {
                    func_02041724(a, 15);
                    a->mUnk_61a = 1;
                } else {
                    func_02041724(a, 13);
                }
            } else {
                if (a->mUnk_4d4 != 0 && func_02041714(a) != 1) {
                    func_02041724(a, 6);
                    a->mUnk_61a = 1;
                } else {
                    func_02041724(a, 1);
                }
            }
            func_0203a5d0(a);
            break;
        case 1:
            if (a->mUnk_625 == 0) {
                func_02041458(a);
            }
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38)) {
                if (func_02041714(a) == 15) {
                    func_02041724(a, 13);
                } else if (func_02041714(a) == 10) {
                    func_02041724(a, 5);
                } else if (func_02041714(a) != 5) {
                    func_02041724(a, 1);
                }
                if (a->mUnk_625 != 0) {
                    a->mUnk_65d = 1;
                    if (func_02042b5c(a)) {
                        a->mUnk_6bc = func_020414fc(a);
                        func_020415bc(a);
                    }
                    a->mUnk_61a = 10;
                } else {
                    a->mUnk_61a = func_02042b5c(a) ? 2 : 10;
                }
                if (a->mUnk_654 != 0) {
                    a->mUnk_61a = 20;
                }
            }
            break;
        case 2:
            a->mUnk_6c0 = func_020414fc(a);
            func_02041424(a, a->mUnk_6c0);
            d = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d < 0x648) {
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            if (a->mUnk_4a0 == 0 && a->mUnk_623 == 0) {
                int l;
                int m;
                int h;
                int k;
                s32 j;
                m = a->mUnk_6bc;
                q = *a->vfunc_76();
                j = -6434;
                k = 0;
                l = 0;
                for (; k < 5; k++) {
                    h = func_0204487c(m + j);
                    j += 0xc91;
                    if (h >= 0) {
                        e = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        e = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f = q.x + (-e << 1);
                    if (h < 0) {
                        h = -h;
                    }
                    g = data_020df688[((((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
                    func_020b1468(&w, f, q.y, q.z + (-g << 1));
                    if (func_02040e78(a, &w)) {
                        l = 1;
                        break;
                    }
                }
                if (l != 0) {
                    a->mUnk_6c0 = func_020414fc(a);
                    d = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
                    if (d < 0) {
                        d = -d;
                    }
                    if (d > 0) {
                        func_02041424(a, a->mUnk_6c0);
                        break;
                    }
                }
            }
            a->mUnk_61a = 11;
        case 11:
            if (a->mUnk_4a0 == 1) {
                a->mUnk_688 = a->mUnk_694.x;
                a->mUnk_68c = a->mUnk_694.y;
                a->mUnk_690 = a->mUnk_694.z;
            }
            if (a->mUnk_618 == 101) {
                i = a->mUnk_6f8;
            } else if (a->mUnk_652 != 0) {
                i = func_02041324(a);
            } else {
                i = func_02041378(a);
            }
            if (i > 0) {
                c = func_0203a618(a, b, i);
                if (c == 0) {
                    break;
                }
                if (a->mUnk_4a0 == 0 || a->mUnk_4a0 == 2) {
                    func_0203d5c4(a);
                }
                switch (a->mUnk_618) {
                    case 50:
                        switch (c) {
                            case 4:
                            case 5:
                                c = 2;
                                break;
                        }
                        break;
                    case 11:
                        d = func_02042b8c(a);
                        if (a->mUnk_682 < d) {
                            a->mUnk_682 = d;
                        }
                        break;
                    case 101:
                        c = 2;
                        break;
                }
                if (a->mUnk_663 != 0) {
                    a->mUnk_664 = 1;
                }
                func_0203fd6c(a, c);
            } else {
                if (a->mUnk_663 != 0) {
                    a->mUnk_664 = 1;
                }
                func_0203fd6c(a, 2);
            }
            break;
        case 20:
            a->mUnk_6c0 = func_020414fc(a);
            func_02041424(a, a->mUnk_6c0);
            d = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d == 0) {
                func_0203fd6c(a, (u16) func_0203fcf4(a));
            }
            break;
    }
    if (a->mUnk_666 != 0) {
        if ((a->mUnk_620 & 0x1f) == 0) {
            func_020425e0(a);
        }
    }
    if (a->mUnk_623 == 0) {
        if (a->mUnk_4a4 != 6 && a->mUnk_4a4 != 7 && a->mUnk_4a4 != 8) {
            func_0203a99c(a, b);
        }
    }
}
#pragma thumb off
