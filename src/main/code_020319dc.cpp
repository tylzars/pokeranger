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

void UnkStruct_020346f0::func_020319dc(Vec3 *b) {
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
    switch (mUnk_61a) {
        case 0:
            func_02042794();
            if (mUnk_4a0 == 0) {

                s16 *t = data_020df688;
                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            m = func_02041540();
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                            break;
                        case 1:
                            c = func_0204487c(func_02041540() + 0x4b66);
                            break;
                        case 2:
                            c = func_0204487c(func_02041540() + 0x1922);
                            break;
                        case 3:
                            m = func_02041540();
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0x1922));
                            break;
                    }
                    f = *func_02044934();
                    n = (func_02043d84() >> 9) * 2;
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
                    mUnk_688 = f.x;
                    mUnk_68c = f.y;
                    mUnk_690 = f.z;
                    if (func_02040e78(&f) != 0) {
                        continue;
                    }
                    if (mUnk_66b != 0) {
                        break;
                    }
                    g = f;
                    if (func_02041110(&g) != 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    func_0203fd6c(26);
                    return;
                }
            } else {
                if (func_02040868(this, &d, &c, &e) != 0) {
                    mUnk_688 = d.x;
                    mUnk_68c = d.y;
                    mUnk_690 = d.z;
                    m = func_020414fc();
                    c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                    q = (Vec3 *) &mUnk_688;
                    f = *q;
                    n = (func_02043d44() >> 9) * 2 / 8;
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
                    mUnk_688 = f.x;
                    mUnk_68c = f.y;
                    mUnk_690 = f.z;
                } else {
                    func_0203fd6c(2);
                    return;
                }
            }
            func_02041584();
            mUnk_6c0 = func_020414fc();
            mUnk_2b6 = 2;
            mUnk_652 = 1;
            func_0203a5d0();
            if (mUnk_4a4 == 4) {
                mUnk_61a = 10;
            } else {
                mUnk_2b6 = 2;
                mUnk_61a = 1;
            }
            break;
        case 1:
            if (mUnk_674 != 0) {
                func_02041424(mUnk_6c0);
            } else {
                mUnk_6bc = mUnk_6c0;
                func_020415bc();
            }
            m = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mUnk_61c = 60;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_4a0 == 0 && mUnk_66b == 0) {
                h = *vfunc_76();
                if (func_02041110(&h) == 0) {
                    i = 1;
                }
            }
            if (func_0203a618(b, func_02041324()) != 0 || i != 0) {
                mUnk_6c0 = func_0204487c(mUnk_6c0 + 0x3244);
                mUnk_61a = 3;
            } else if (mUnk_61c == 0) {
                if (mUnk_623 != 0 || vfunc_76()->y == 0) {
                    mUnk_6c0 = func_0204487c(mUnk_6c0 + 0x3244);
                    mUnk_61a = 3;
                }
            }
            break;
        case 3:
            if (mUnk_674 != 0) {
                func_02041424(mUnk_6c0);
            } else {
                mUnk_6bc = mUnk_6c0;
                func_020415bc();
            }
            m = func_02044728(mUnk_6bc, mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mUnk_674 = 60;
                func_0203fd6c(2);
            }
            break;
        case 10:
            c = func_0204487c(mUnk_6c0 + 0x3244);
            func_02041424(c);
            m = func_02044728(mUnk_6bc, c, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mUnk_6bc = func_020414fc();
                func_02041724(5);
                mUnk_61a = 11;
            }
            break;
        case 11:
            func_0203a618(b, func_02041324());
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                c = func_0204487c(mUnk_6bc + 0x3244);
                mUnk_6bc = c;
                func_0203fd6c(2);
            }
            break;
    }
    if (mUnk_666 != 0 && (mUnk_620 & 0x1f) == 0 && mUnk_65d == 0) {
        func_020425e0();
    }
}
