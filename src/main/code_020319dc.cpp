#include "main/code_02041584.h"
#include "main/code_020319dc.h"
#include "main/code_0203041c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02041724.h"
#include "main/code_02043d44.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"

#pragma thumb on

void func_020319dc(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    s32 e;
    Vec3 d;
    Vec3 f;
    Vec3 g;
    Vec3 h;
    int i = 0;
    int m;
    int n;
    int p;
    Vec3 *q;
    switch (a->mUnk_61a) {
        case 0:
            func_02042794(a);
            if (a->mUnk_4a0 == 0) {

                s16 *t = data_020df688;
                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            m = func_02041540(a);
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                            break;
                        case 1:
                            c = func_0204487c(func_02041540(a) + 0x4b66);
                            break;
                        case 2:
                            c = func_0204487c(func_02041540(a) + 0x1922);
                            break;
                        case 3:
                            m = func_02041540(a);
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0x1922));
                            break;
                    }
                    f = *func_02044934();
                    n = (func_02043d84(a) >> 9) * 2;
                    if (c >= 0) {
                        p = t[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        p = -t[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f.x = f.x - ((n * p) >> 3);
                    m = c;
                    if (m < 0) {
                        m = -m;
                    }
                    f.z = f.z - ((n * t[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 3);
                    a->mUnk_688 = f.x;
                    a->mUnk_68c = f.y;
                    a->mUnk_690 = f.z;
                    if (func_02040e78(a, &f) != 0) {
                        continue;
                    }
                    if (a->mUnk_66b != 0) {
                        break;
                    }
                    g = f;
                    if (func_02041110(a, &g) != 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    func_0203fd6c(a, 26);
                    return;
                }
            } else {
                if (func_02040868(a, &d, &c, &e) != 0) {
                    a->mUnk_688 = d.x;
                    a->mUnk_68c = d.y;
                    a->mUnk_690 = d.z;
                    m = func_020414fc(a);
                    c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                    q = (Vec3 *) &a->mUnk_688;
                    f = *q;
                    n = (func_02043d44(a) >> 9) * 2 / 8;
                    if (c >= 0) {
                        p = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        p = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f.x = f.x - n * p;
                    m = c;
                    if (m < 0) {
                        m = -m;
                    }
                    f.z = f.z - n * data_020df688[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    a->mUnk_688 = f.x;
                    a->mUnk_68c = f.y;
                    a->mUnk_690 = f.z;
                } else {
                    func_0203fd6c(a, 2);
                    return;
                }
            }
            func_02041584(a);
            a->mUnk_6c0 = func_020414fc(a);
            a->mUnk_2b6 = 2;
            a->mUnk_652 = 1;
            func_0203a5d0(a);
            if (a->mUnk_4a4 == 4) {
                a->mUnk_61a = 10;
            } else {
                a->mUnk_2b6 = 2;
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            if (a->mUnk_674 != 0) {
                func_02041424(a, a->mUnk_6c0);
            } else {
                a->mUnk_6bc = a->mUnk_6c0;
                func_020415bc(a);
            }
            m = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                a->mUnk_61c = 60;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_4a0 == 0 && a->mUnk_66b == 0) {
                h = *a->vfunc_76();
                if (func_02041110(a, &h) == 0) {
                    i = 1;
                }
            }
            if (func_0203a618(a, b, func_02041324(a)) != 0 || i != 0) {
                a->mUnk_6c0 = func_0204487c(a->mUnk_6c0 + 0x3244);
                a->mUnk_61a = 3;
            } else if (a->mUnk_61c == 0) {
                if (a->mUnk_623 != 0 || a->vfunc_76()->y == 0) {
                    a->mUnk_6c0 = func_0204487c(a->mUnk_6c0 + 0x3244);
                    a->mUnk_61a = 3;
                }
            }
            break;
        case 3:
            if (a->mUnk_674 != 0) {
                func_02041424(a, a->mUnk_6c0);
            } else {
                a->mUnk_6bc = a->mUnk_6c0;
                func_020415bc(a);
            }
            m = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                a->mUnk_674 = 60;
                func_0203fd6c(a, 2);
            }
            break;
        case 10:
            c = func_0204487c(a->mUnk_6c0 + 0x3244);
            func_02041424(a, c);
            m = func_02044728(a->mUnk_6bc, c, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                a->mUnk_6bc = func_020414fc(a);
                func_02041724(a, 5);
                a->mUnk_61a = 11;
            }
            break;
        case 11:
            func_0203a618(a, b, func_02041324(a));
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                c = func_0204487c(a->mUnk_6bc + 0x3244);
                a->mUnk_6bc = c;
                func_0203fd6c(a, 2);
            }
            break;
    }
    if (a->mUnk_666 != 0 && (a->mUnk_620 & 0x1f) == 0 && a->mUnk_65d == 0) {
        func_020425e0(a);
    }
}
